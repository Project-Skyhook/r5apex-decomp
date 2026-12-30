#include "tier0/platform.h"
#include <cstring>

struct FileLogHandle
{
    u8 pad00[0x08];
    s64 hFile; // +0x08
};

struct FileLogContext
{
    FileLogHandle* file; // +0x00
    u8 pad08[0x15c];
    u32 header;            // +0x164
    u32 dataLen;           // +0x168
    u8 data[1];            // Variable-length payload at +0x16c
};

struct FileLogTag
{
    u32 written;
    u32 reserved;
};

extern "C" FileLogContext* g_FileLog_14B377700; // 0x14b377700
struct AsyncObj1f1660;
extern "C" void AsyncObj_Close(AsyncObj1f1660* ctx); // 0x1401f1660
extern "C" __declspec(dllimport) s32 __stdcall WriteFile(s64 hFile, const void* buf, u32 nBytes, u32* lpWritten, void* lpOverlapped); // 0x141296950

static FORCEINLINE bool FileLog_WriteRaw(FileLogContext* ctx, const void* buf, u64 size, u32& written)
{
    if (size == 0)
        return true;
    FileLogHandle* fh = ctx->file;
    s64 handle;
    if (!fh)
        goto failed;
    handle = fh->hFile;
    if (handle != -1 && buf)
    {
        written = 0;
        if (WriteFile(handle, buf, (u32)size, &written, nullptr) == 1 && written == (u32)size)
            return true;
    }
failed:
    AsyncObj_Close(reinterpret_cast<AsyncObj1f1660*>(ctx));
    return false;
}

// @decomp va=0x1401f16c0 symbol=FileLog_WritePacket status=cleaned name=FileLog_WritePacket subsys=engine_core
extern "C" DECOMP_NOINLINE bool FileLog_WritePacket(FileLogTag packet, const void* data, size_t len)
{
    FileLogContext* ctx = g_FileLog_14B377700;
    void* hdr = &ctx->header;
    ctx->header = 1;
    memcpy(ctx->data, data, len);
    ctx->dataLen = (u32)len;
    if (FileLog_WriteRaw(ctx, hdr, len + 8, packet.written))
        return true;
    return false;
}
