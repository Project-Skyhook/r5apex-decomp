// Source Engine networksystem: UnloadCommonMap implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct FileSystem
{
    struct Methods
    {
        void* reserved[83];
        void (*Release)(FileSystem*, void*);
        void* pad[9];
        void (*Unload)(FileSystem*, const char*);
    }* methods;
};

extern "C" void* g_CommonMapHandle;
extern "C" FileSystem* g_FileSystem;
extern "C" float g_MapTransform[12];
extern "C" float g_MapOrigin[4];
extern "C" void* g_MapState;
extern "C" bool g_MapReady;
extern "C" void (*g_ResetMapState)();
extern "C" void FlushMapWork_1403420B0(int);
}

// @decomp va=0x140341650 symbol=UnloadCommonMap_140341650 status=cleaned name=UnloadCommonMap subsys=network
extern "C" DECOMP_NOINLINE void UnloadCommonMap_140341650()
{
    if (!g_CommonMapHandle)
        return;

    g_FileSystem->methods->Release(g_FileSystem, g_CommonMapHandle);
    FlushMapWork_1403420B0(0);
    _mm_storeu_ps(g_MapTransform, _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f));
    _mm_storeu_ps(g_MapTransform + 4, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
    _mm_storeu_ps(g_MapTransform + 8, _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f));
    _mm_storeu_ps(g_MapTransform + 12, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
    _ReadWriteBarrier();
    g_MapState = nullptr;
    g_MapReady = false;
    g_ResetMapState();
    g_FileSystem->methods->Unload(g_FileSystem, "vpk/client_mp_common.bsp");
    FlushMapWork_1403420B0(0);
    g_CommonMapHandle = nullptr;
}
