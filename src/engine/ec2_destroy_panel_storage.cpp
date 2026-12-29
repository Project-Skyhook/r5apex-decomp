// Source Engine engine: DestroyEngineVGui implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct EngineVGui
{
    const void* methods;
    byte reserved[0xc0];
    void* data;
    size_t capacity;
    ptrdiff_t grow;
    int count;
};
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" byte g_EngineVGuiMethods_14133BAB8[];
extern "C" byte g_IEngineVGuiMethods_14133A478[];

static FORCEINLINE void Purge(EngineVGui* engineVGui)
{
    if (engineVGui->grow < 0)
        return;
    if (engineVGui->data)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, engineVGui->data);
        engineVGui->data = nullptr;
    }
    engineVGui->capacity = 0;
}
}

// @decomp va=0x140282200 symbol=DestroyEngineVGui_140282200 status=cleaned name=DestroyEngineVGui subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyEngineVGui_140282200(EngineVGui* engineVGui)
{
    engineVGui->methods = g_EngineVGuiMethods_14133BAB8;
    engineVGui = reinterpret_cast<EngineVGui*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(engineVGui))));
    engineVGui->count = 0;
    Purge(engineVGui);
    Purge(engineVGui);
    engineVGui->methods = g_IEngineVGuiMethods_14133A478;
}
