#include "tier0/platform.h"

namespace
{
struct ViewRenderPair
{
    u8 m_pad00[0x48];
    u8* m_pInner; // +0x48
};

struct ViewRenderObjVtbl
{
    u8 m_pad00[0x08];
    void (*Func08)(void* self);
    u8 m_pad10[0x08];
    void (*Func18)(void* self, void* arg);
    u8 m_pad20[0x50];
    void (*Func70)(void* self, void* arg);
};

struct ViewRenderObj
{
    ViewRenderObjVtbl* vtbl;
    u8 m_pad08[0x48];
    void* m_pParam; // +0x50
};

struct EngineVtbl
{
    u8 m_pad00[0x6A8];
    void (*Func6A8)(void* self, s32 arg);
    u8 m_pad6B0[0x18];
    void (*Func6C8)(void* self);
};

struct EngineClient
{
    EngineVtbl* vtbl;
};

struct ViewBinding
{
    ViewRenderObj* object;
    ViewRenderPair* parameters;
};

extern "C" ViewRenderObj* pViewObjA_1418843F8;
extern "C" ViewRenderObj* pViewObjB_141884538;
extern "C" ViewRenderObj ViewMgr_141809668;
extern "C" s32 nViewIdx_14D4DCF8C;
extern "C" EngineClient* pEngine_14D415040;
extern "C" void LookupPairs_140925080(ViewBinding* out, const char* key);
}

// @decomp va=0x1405d3ea0 symbol=CViewRender_vfunc2_1405D3EA0 status=cleaned name=CViewRender::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void CViewRender_vfunc2_1405D3EA0(u8* self)
{
    {
        ViewBinding pair[1];
        LookupPairs_140925080(pair, "dvs_scale_min");
        *reinterpret_cast<s32*>(self + 0x1A9300) = -1;
        ViewMgr_141809668.vtbl->Func08(&ViewMgr_141809668);
        ViewRenderObj* obj = pair[nViewIdx_14D4DCF8C].object;
        obj->vtbl->Func18(obj, *reinterpret_cast<void**>(pair[0].parameters->m_pInner + 0x50));
        pViewObjA_1418843F8->vtbl->Func70(pViewObjA_1418843F8, pViewObjA_1418843F8->m_pParam);
        pViewObjB_141884538->vtbl->Func70(pViewObjB_141884538, pViewObjB_141884538->m_pParam);
    }
    pEngine_14D415040->vtbl->Func6A8(pEngine_14D415040, 0);
    pEngine_14D415040->vtbl->Func6C8(pEngine_14D415040);
}
