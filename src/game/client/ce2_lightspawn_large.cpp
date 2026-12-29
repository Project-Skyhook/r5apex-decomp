#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptCreateClientSideDynamicLight.
// ---------------------------------------------------------------------------

namespace DynamicLight
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual byte *Alloc(size_t) = 0;
};

extern "C"
{
    extern Allocator *g_Allocator_14D40B538;
    Allocator *CreateAllocator_140462930();
    void *Clear_14119FFD0(void*, int, size_t);
    void InitBase_1406161B0(byte*);
    bool InitLight_140630710(byte*, const float*, const float*, const float*, float);
    extern int g_CreationDepth_14D4138EC;
    void ScriptError_1408DDB70(const char*, ...);
    extern void *g_Light_1413E5A70[], *g_Renderable_1413EA2E8[], *g_Networkable_1413CC198[];
    extern void *g_Thinkable_1413C9F60[], *g_Other_1413D8D68[];
}

// @decomp va=0x140630a20 symbol=ScriptCreateClientSideDynamicLight status=cleaned name=ScriptCreateClientSideDynamicLight subsys=client_entities
extern "C" byte *ScriptCreateClientSideDynamicLight(const float *origin, const float *angles,
                                                  const float *color, float radius)
{
    ++g_CreationDepth_14D4138EC;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    byte *light = g_Allocator_14D40B538->Alloc(0xA40);
    Clear_14119FFD0(light, 0, 0xA40);
    if (light)
    {
        InitBase_1406161B0(light);
        auto slots = reinterpret_cast<void***>(light);
        slots[0] = g_Light_1413E5A70;
        slots[2] = g_Renderable_1413EA2E8;
        slots[3] = g_Networkable_1413CC198;
        slots[4] = g_Thinkable_1413C9F60;
        slots[5] = g_Other_1413D8D68;
    }
    --g_CreationDepth_14D4138EC;
    if (light && InitLight_140630710(light, origin, angles, color, radius))
        return light;
    ScriptError_1408DDB70("Failed to create DynamicLight");
    return nullptr;
}
}
