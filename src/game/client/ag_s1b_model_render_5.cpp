// CModelRenderSystem::vfunc_5 reloads default cubemap texture.
#include "tier0/platform.h"

namespace ModelRender5Impl
{
struct ITextureVtbl
{
    u8 m_pad00[0x70];
    void (*IncrementReferenceCount)(void* self, s32 tag);
    void (*DecrementReferenceCount)(void* self, s32 tag);
    u8 m_pad80[0x70];
    void (*Release)(void* self);
};

struct ITexture
{
    ITextureVtbl* vtbl;
};

struct IMaterialSystemVtbl
{
    u8 m_pad00[0x370];
    ITexture* (*FindTexture)(void* self, const char* name, s32 group, s32 arg3, bool arg4, s32 flags);
};

struct IMaterialSystem
{
    IMaterialSystemVtbl* vtbl;
};

struct CModelRenderSystem
{
    u8 m_pad00[0x88];
    ITexture* m_pCubemap; // +0x88
};

extern "C" IMaterialSystem* g_pMaterialSystem_14D40B378;
} // namespace ModelRender5Impl

using namespace ModelRender5Impl;

// @decomp va=0x140728960 symbol=ModelRenderSystem_Vfunc5_140728960 status=cleaned name=CModelRenderSystem::vfunc_5 subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelRenderSystem_Vfunc5_140728960(CModelRenderSystem* self)
{
    ITexture* oldTex = self->m_pCubemap;
    IMaterialSystem* matSys = g_pMaterialSystem_14D40B378;
    if (oldTex && matSys)
    {
        oldTex->vtbl->DecrementReferenceCount(oldTex, -1);
        self->m_pCubemap->vtbl->Release(self->m_pCubemap);
        matSys = g_pMaterialSystem_14D40B378;
        self->m_pCubemap = nullptr;
    }

    ITexture* newTex = matSys->vtbl->FindTexture(matSys, "engine/defaultcubemap", 12, 0, false, 0x4000000);
    self->m_pCubemap = newTex;
    if (newTex)
        newTex->vtbl->IncrementReferenceCount(newTex, -1);
}
