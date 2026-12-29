#include "tier0/platform.h"

namespace AsyncFileOpen
{

extern "C" __declspec(dllimport) void* __stdcall CreateFileA(
    const char* name, u32 access, u32 share, void* sec, u32 disp, u32 flags, void* tmpl);
extern "C" __declspec(dllimport) int __stdcall GetFileSizeEx(void* file, s64* outSize);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" u32 RFixedArray_FindSlot_1404363F0(void* arr);

struct AsyncFileEntry
{
    u32 id;
    u32 inUse;
    void* handle;
};

extern "C" u8 g_FileArrayCS_16721D220[40];
extern "C" u8 g_FileArray_16721D200[32];
extern "C" AsyncFileEntry g_FileEntries_167215200[];

// Opens a file for overlapped reads, reserves a slot under CS, optionally queries its size, and stores the handle.
// @decomp va=0x140439300 symbol=FS_OpenAsyncHandle_140439300 status=cleaned name=FS_OpenAsyncHandle subsys=rendering
extern "C" u32 FS_OpenAsyncHandle_140439300(const char* path, int unusedFlags, s64* outSize)
{
    (void)unusedFlags;
    void* handle = CreateFileA(path, 0x80000000u, 5u, nullptr, 3u, 0x40000000u, nullptr);
    if (handle == reinterpret_cast<void*>(-1))
        return 0xFFFFFFFFu;

    EnterCriticalSection(g_FileArrayCS_16721D220);
    u32 slot = RFixedArray_FindSlot_1404363F0(g_FileArray_16721D200);
    LeaveCriticalSection(g_FileArrayCS_16721D220);

    if (outSize)
    {
        s64 sz;
        if (GetFileSizeEx(handle, &sz))
            *outSize = sz;
        else
            *outSize = 0;
    }

    AsyncFileEntry* entry = &g_FileEntries_167215200[slot & 0x3FFu];
    entry->id = slot;
    entry->handle = handle;
    entry->inUse = 1;
    return slot;
}

} // namespace AsyncFileOpen
