// Source Engine materialsystem: FreeTextureStreamingBuffers implementation.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    void** methods;
};
struct StreamBuffer
{
    void* data;
    u8 reserved[16];
};
struct StreamingFlags
{
    u8 request;
    u8 active;
    u8 pending;
};

extern "C" uintptr_t g_StreamLock_1635C7940;
extern "C" StreamingFlags g_StreamingFlags_1635A7590;
extern "C" void* g_StreamScratch_1635A76A0;
extern "C" void* g_StreamIndex_1635A7830;
extern "C" void* g_StreamOffsets_1635A7838;
extern "C" void* g_StreamMetadata_1635A7840;
extern "C" StreamBuffer g_StreamBuffers_1635A7858[4];
extern "C" int g_StreamFile_1635A7698;
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void ReleaseFile_140439400(int);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(uintptr_t*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(uintptr_t*);

FORCEINLINE void FreeStreamMemory(void* memory)
{
    auto* allocator = g_pMemAlloc_14D40B538;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc();
    reinterpret_cast<void (*)(Allocator*, void*)>(allocator->methods[5])(allocator, memory);
}
}

// @decomp va=0x1403e9720 symbol=FreeTextureStreamingBuffers_1403E9720 status=cleaned name=FreeTextureStreamingBuffers subsys=rendering
extern "C" DECOMP_NOINLINE void FreeTextureStreamingBuffers_1403E9720()
{
    AcquireSRWLockExclusive(&g_StreamLock_1635C7940);
    const bool active = g_StreamingFlags_1635A7590.active != 0;
    g_StreamingFlags_1635A7590.request = 0;
    if (active)
    {
        FreeStreamMemory(g_StreamIndex_1635A7830);
        g_StreamIndex_1635A7830 = nullptr;
        FreeStreamMemory(g_StreamOffsets_1635A7838);
        g_StreamOffsets_1635A7838 = nullptr;
        FreeStreamMemory(g_StreamMetadata_1635A7840);
        g_StreamMetadata_1635A7840 = nullptr;
        FreeStreamMemory(g_StreamScratch_1635A76A0);
        g_StreamScratch_1635A76A0 = nullptr;
        size_t count = 4;
        auto* buffer = g_StreamBuffers_1635A7858;
        do
        {
            FreeStreamMemory(buffer->data);
            buffer->data = nullptr;
            ++buffer;
        } while (--count);
        if (g_StreamFile_1635A7698 != -1)
        {
            ReleaseFile_140439400(g_StreamFile_1635A7698);
            g_StreamFile_1635A7698 = -1;
        }
        g_StreamingFlags_1635A7590.active = 0;
        g_StreamingFlags_1635A7590.pending = 0;
    }
    ReleaseSRWLockExclusive(&g_StreamLock_1635C7940);
}


