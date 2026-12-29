// @decomp-flags /fp:precise
// Material system surface and VTF texture post-process helpers
#include "tier0/platform.h"

namespace PhysMatVtfImpl
{
    struct IMaterialFull
    {
        void** vtbl;
        FORCEINLINE s32 GetNumAnimationFrames()
        {
            return reinterpret_cast<s32(*)(IMaterialFull*)>(vtbl[0x38 / 8])(this);
        }
        FORCEINLINE s16 FindVarFast(const char* name, u32* token)
        {
            return reinterpret_cast<s16(*)(IMaterialFull*, const char*, s32, u32*)>(vtbl[0x328 / 8])(this, name, 0, token);
        }
        FORCEINLINE void SetFrame(u16 idx, s32 frame)
        {
            reinterpret_cast<void(*)(IMaterialFull*, u32, s32)>(vtbl[0x3B0 / 8])(this, idx, frame);
        }
    };

    struct MatSystem
    {
        void** vtbl;
        FORCEINLINE IMaterialFull* GetMaterial(s32 id)
        {
            return reinterpret_cast<IMaterialFull*(*)(MatSystem*, s32)>(vtbl[0x38 / 8])(this, id);
        }
    };
    extern MatSystem g_pMatSystem_141f0b080;

    struct CVTFTexture
    {
        void** vtbl;
        u8 pad08[0xFC];
        u32 flags; // +0x104

        FORCEINLINE bool CallBool(u32 off)
        {
            return reinterpret_cast<bool(*)(CVTFTexture*)>(vtbl[off / 8])(this);
        }
        FORCEINLINE void CallVoid(u32 off)
        {
            reinterpret_cast<void(*)(CVTFTexture*)>(vtbl[off / 8])(this);
        }
        FORCEINLINE void CallInt(u32 off, s32 v)
        {
            reinterpret_cast<void(*)(CVTFTexture*, s32)>(vtbl[off / 8])(this, v);
        }
    };
}

using namespace PhysMatVtfImpl;

// @decomp va=0x1405499e0 symbol=CMatSystemSurface_SetMaterialFrame status=cleaned name=CMatSystemSurface::SetMaterialFrame subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetMaterialFrame(
    void* /*self*/, s32 id, s32 frame, u32* token)
{
    IMaterialFull* mat = g_pMatSystem_141f0b080.GetMaterial(id);
    if (!mat)
        return;
    s32 numFrames = mat->GetNumAnimationFrames();
    if (!numFrames)
        return;
    s16 idx = mat->FindVarFast("$frame", token);
    if (idx == -1)
        return;
    mat->SetFrame(static_cast<u16>(idx), frame % numFrames);
}

// @decomp va=0x1405a5810 symbol=CVTFTexture_PostProcess status=cleaned name=CVTFTexture::PostProcess subsys=physics
extern "C" DECOMP_NOINLINE void CVTFTexture_PostProcess(
    CVTFTexture* self, bool b1, s32 n, bool b2, bool b3)
{
    if (self->CallBool(0xF8))
    {
        if (b2)
            self->CallVoid(0x178);
        if (b1)
            self->CallInt(0x168, n);
    }
    self->CallVoid(0x1F0);
    if (!b3)
        self->CallVoid(0x180);
    if (self->flags & 0x1000)
        self->CallVoid(0x188);
    if (self->flags & 0x10000)
        self->CallVoid(0x190);
    self->CallVoid(0x198);
    self->CallVoid(0x1A0);
}
