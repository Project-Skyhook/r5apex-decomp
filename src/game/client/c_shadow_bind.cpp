#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct HardwareCaps
{
    byte pad00[0x14];
    u32 flags;
};
struct Renderer
{
    struct Methods
    {
        void* pad00[0xd0 / 8];
        void* (*Query)(Renderer*, const char*, int*);
        void* pad_d8[2];
        HardwareCaps* (*Caps)(Renderer*);
    }* methods;
};
struct Context
{
    struct Methods
    {
        void* pad00;
        void (*Release)(Context*);
        void* pad10[(0x138 - 0x10) / 8];
        void (*Bind)(Context*, void*);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad00[0x3f0 / 8];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};
struct ShadowManager
{
    byte pad00[8];
    u32 slotFlags;
    byte pad0c[0x284];
    bool enabled;
};
struct ShadowSlot
{
    void* value;
    byte pad08[0x8020];
};
extern "C" Renderer* g_Renderer_14D40B320;
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" ShadowSlot g_ShadowSlots_164734D20[];
extern "C" void ClearShadowResources_1405CFB90(ShadowManager*);
extern "C" void UpdateShadowConfig_1405CF730(ShadowManager*, bool, void*);
}

// @decomp va=0x1405cfdc0 symbol=BindShadowHardwareConfig_1405CFDC0 status=cleaned name=BindShadowHardwareConfig subsys=client_entities
extern "C" void BindShadowHardwareConfig_1405CFDC0(ShadowManager* self)
{
    self = PointerOps::ThroughSimd(self);
    ClearShadowResources_1405CFB90(self);
    auto* renderer = g_Renderer_14D40B320;
    auto* config = renderer->methods->Query(renderer, "MaterialSystemHardwareConfig015", nullptr);
    if (self->enabled)
        UpdateShadowConfig_1405CF730(self, false, config);
    auto* system = g_MaterialSystem_14D40B378;
    auto* context = PointerOps::ThroughCarry(system->methods->GetContext(system));
    renderer = g_Renderer_14D40B320;
    const HardwareCaps* caps = renderer->methods->Caps(renderer);
    const u32 flags = _mm_cvtsi128_si32(_mm_cvtsi32_si128(caps->flags >> 25));
    void* value;
    if ((flags & 1) && self->enabled)
    {
        const u32 slot = self->slotFlags & 0xf;
        value = g_ShadowSlots_164734D20[slot].value;
    }
    else
        value = nullptr;
    context->methods->Bind(context, value);
    return context->methods->Release(context);
}
