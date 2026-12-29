// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from fr1_close_async_file.cpp ---
namespace src_u0 {
// Source Engine rtech: FS_CloseAsyncFile implementation.

namespace
{
extern "C" u64 g_AsyncFiles_167215200[];
extern "C" byte g_AsyncFilePool_16721D200[];
extern "C" byte g_AsyncFileLock_16721D220[];
extern "C" __declspec(dllimport) int CloseHandle(void*);
extern "C" void (*Acquire_141296960)(void*);
extern "C" void (*Release_141296968)(void*);
extern "C" void FreeRequest_140436450(void*, int);
}

// @decomp va=0x140439400 symbol=ReleaseFile_140439400 status=cleaned name=FS_CloseAsyncFile subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void ReleaseFile_140439400(int handle)
{
    const size_t slot = 2 * static_cast<size_t>(handle & 0x3ff);
    auto& users = reinterpret_cast<volatile long*>(&g_AsyncFiles_167215200[slot])[1];
    if (_InterlockedDecrement(&users) <= 0)
    {
        CloseHandle(reinterpret_cast<void*>(g_AsyncFiles_167215200[slot + 1]));
        g_AsyncFiles_167215200[slot + 1] = ~0ull;
        Acquire_141296960(g_AsyncFileLock_16721D220);
        FreeRequest_140436450(g_AsyncFilePool_16721D200, handle & 0x3ff);
        Release_141296968(g_AsyncFileLock_16721D220);
    }
}
} // namespace src_u0

// --- Merged from fr1_remove_material_callback.cpp ---
namespace src_u1 {
// Source Engine rtech: CMaterialSystem::vfunc_84 (MaterialSystem_RemoveCallback) implementation.

namespace
{
using Callback = void (*)(void*);
struct CallbackEntry
{
    Callback callback;
    void* context;
};

struct MaterialSystem
{
    byte reserved[0x960];
    CallbackEntry* callbacks;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void MoveMemory_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1403bdf70 symbol=MaterialSystem_RemoveCallback_1403BDF70 status=cleaned name=CMaterialSystem::vfunc_84 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool MaterialSystem_RemoveCallback_1403BDF70(MaterialSystem* system, Callback callback, void* context)
{
    int count = system->count;
    int index = 0;
    if (count <= 0)
        return false;
    ptrdiff_t count64 = count;
    ptrdiff_t visited = 0;
    const CallbackEntry* current = system->callbacks;
    do
    {
        if (current->callback == callback && current->context == context)
            goto found;
        ++index;
        ++visited;
        ++current;
    } while (visited < count64);
    return false;

found:
    if (index == -1)
        return false;
    ptrdiff_t remaining = count - index - 1;
    if (remaining > 0)
    {
        MoveMemory_14119E100(system->callbacks + index, system->callbacks + (index + 1),
                            remaining * sizeof(CallbackEntry));
        count = system->count;
    }
    system->count = count - 1;
    return true;
}
} // namespace src_u1
