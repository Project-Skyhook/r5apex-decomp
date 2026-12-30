#include "tier0/platform.h"

namespace
{
struct PipeBuf
{
    u8* base;       // +0x00
    s64 cap;        // +0x08
    s64 grow;       // +0x10
    u8 pad18[0x08];
    s64 writePos;   // +0x20
    u8 pad28;
    u8 flags;       // +0x29
    u8 pad2a[0x0e];
    s64 readPos;    // +0x38
    u8 pad40[0x08];
    void (*Terminate)(void*, s64); // +0x48
};

struct ProcessPipeRead
{
    u8 pad00[0x10];
    void* handle;   // +0x10
    PipeBuf buf;    // +0x18
};

extern "C" {
    __declspec(dllimport) s32 PeekNamedPipe(void* h, void* buf, u32 sz, u32* read, u32* avail, u32* left);
    __declspec(dllimport) s32 ReadFile(void* h, void* buf, u32 toRead, u32* read, void* overlapped);
    void RawBufVec_DetachGrow(PipeBuf* buf, s32 n);
    void EnsureByteCapacity_1401C78E0(PipeBuf* buf, s64 size);
    void Buffer_AddNullTermination_14047F070(PipeBuf* buf, s64 len);
}

}

// @decomp va=0x14059ec90 symbol=CProcessPipeRead_Read status=cleaned name=CProcessPipeRead::Read subsys=physics
extern "C" DECOMP_NOINLINE void CProcessPipeRead_Read(ProcessPipeRead* self)
{
    if (self->handle == (void*)-1)
        return;
    u32 avail = 0;
    if (!PeekNamedPipe(self->handle, nullptr, 0, nullptr, &avail, nullptr))
        return;
    const size_t requested = avail;
    if (requested == 0)
        return;

    PipeBuf* b = &self->buf;
    s64 oldPos = self->buf.writePos;
    s64 newSize = oldPos + requested;
    s64 req = newSize + 1;
    if (b->grow < 0)
    {
        if ((b->flags & 2) && b->cap < req)
            RawBufVec_DetachGrow(b, 0);
        else
            req = newSize;
    }
    EnsureByteCapacity_1401C78E0(b, req);

    s64 received = 0;
    if (self->handle != (void*)-1)
    {
        avail = 0;
        ReadFile(self->handle, (b->writePos - b->readPos) + b->base, static_cast<u32>(requested), &avail, nullptr);
        received = static_cast<s32>(avail);
    }
    s64 total = oldPos + received;
    b->Terminate(b, ~total);
    b->writePos = total;
    Buffer_AddNullTermination_14047F070(b, total);
}
