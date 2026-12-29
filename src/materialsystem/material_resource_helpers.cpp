// @decomp-flags /d2SSAOptimizer-
// Material resource refcount, hardware config, texture, and token copy helpers
#include "tier0/platform.h"
#include <intrin.h>

// @decomp va=0x140401900 symbol=Resource_AddRef status=cleaned name=Resource_AddRef subsys=rendering
extern "C" DECOMP_NOINLINE void Resource_AddRef(u8* self)
{
    _InterlockedIncrement(reinterpret_cast<volatile long*>(self + 8));
}

// @decomp va=0x140416890 symbol=HardwareConfig_IsModeOne status=cleaned name=HardwareConfigDX11::vfunc_28 subsys=rendering
extern "C" DECOMP_NOINLINE bool HardwareConfig_IsModeOne(void*, int mode)
{
    return mode == 1;
}

// @decomp va=0x1403d55a0 symbol=Texture_GetPrimary status=cleaned name=Texture_GetPrimary subsys=rendering
extern "C" DECOMP_NOINLINE void* Texture_GetPrimary(void* self, int index)
{
    return index == 0 ? self : nullptr;
}

// @decomp va=0x140425e00 symbol=VisQuery_ResetSlot status=cleaned name=VisQuery::CShader::vfunc_11 subsys=rendering
extern "C" DECOMP_NOINLINE void VisQuery_ResetSlot(void*, void*, void** slots)
{
    slots[1] = nullptr;
}

extern "C" void ReleaseTexture_1403E6620(void*);

// @decomp va=0x1403d5610 symbol=HandleTexture_ReleaseIfUnused status=cleaned name=CReferenceToHandleTexture::vfunc_30 subsys=rendering
extern "C" DECOMP_NOINLINE void HandleTexture_ReleaseIfUnused(u8* self)
{
    if (*reinterpret_cast<int*>(self + 0x14) <= 0)
        ReleaseTexture_1403E6620(self);
}

extern u64 g_token_16721D310;

// @decomp va=0x14043a1e0 symbol=Render_CopyToken status=cleaned name=Render_CopyToken subsys=rendering
extern "C" DECOMP_NOINLINE void Render_CopyToken(u64* out)
{
    *out = g_token_16721D310;
}

struct State { struct Ops { void* pad[3]; u32 (*flags)(State*); }* table; };
struct Material { struct Ops { void* pad[138]; State* (*state)(Material*); }* table; };

// @decomp va=0x1403ab380 symbol=Material_TestFlag status=cleaned name=CMaterial::vfunc_45 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_TestFlag(Material* self)
{
    auto state = self->table->state(self);
    return (state->table->flags(state) & 2) != 0;
}
