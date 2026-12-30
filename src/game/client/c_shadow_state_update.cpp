#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ShadowManager
{
    u8 pad00[0x280];
    s32 m_n280;
    u16 m_w284;
    u16 m_w286;
    u8 pad288[0x08];
    u8 m_b290;
};

struct ConVar
{
    u8 pad00[0x6C];
    s32 m_nValue;
};

struct MaterialSystem
{
    void** vtbl;
};

extern "C" void UpdateShadowState_1405CFDC0(void*);
extern "C" u8* g_pGlobals_14171F448;
extern "C" MaterialSystem* g_pMaterialSystem_14D40B320;
extern "C" ConVar* g_Selector_1422B47B8;
extern "C" ConVar* g_BaseA_141F2EC78;
extern "C" ConVar* g_ShiftA_141F259B8;
extern "C" ConVar* g_BaseB_1422B5208;
extern "C" ConVar* g_ShiftB_141F23CE8;
}

// @decomp va=0x1405d09d0 size=185 status=cleaned symbol=CClientShadowMgr_vfunc_22 subsys=client_entities
extern "C" DECOMP_NOINLINE void CClientShadowMgr_vfunc_22(ShadowManager* self)
{
    self->m_n280 = *reinterpret_cast<s32*>(g_pGlobals_14171F448 + 8);
    using GetFn = u8* (__fastcall*)(MaterialSystem*);
    u8* info = reinterpret_cast<GetFn>(g_pMaterialSystem_14D40B320->vtbl[0xE8 / 8])(g_pMaterialSystem_14D40B320);
    u8 flag = (*reinterpret_cast<u32*>(info + 0x14) >> 25) & 1;
    s32 a;
    s32 b;
    if (g_Selector_1422B47B8->m_nValue != 0)
    {
        a = g_BaseA_141F2EC78->m_nValue;
        b = g_ShiftA_141F259B8->m_nValue;
    }
    else
    {
        a = g_BaseB_1422B5208->m_nValue;
        b = g_ShiftB_141F23CE8->m_nValue;
    }
    u32 shiftedInput = static_cast<u32>(a) << b;
    unsigned shiftedBits;
    _addcarry_u32(0, static_cast<unsigned>(shiftedInput), 0, &shiftedBits);
    s32 shifted = static_cast<s32>(shiftedBits);
    if (flag != self->m_b290 || a != self->m_w286 || shifted != self->m_w284)
    {
        self->m_b290 = flag;
        self->m_w286 = static_cast<u16>(a);
        self->m_w284 = static_cast<u16>(shifted);
        UpdateShadowState_1405CFDC0(self);
    }
}
