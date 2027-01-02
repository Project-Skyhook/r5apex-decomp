#include <intrin.h>
#include "tier0/platform.h"
namespace {
struct LOSFilter
{
    void** vtbl;         // 0x00
    uint8_t pad_0008[0x8];
    void* m_pIgnoreA;    // 0x10
    void* m_pOther;      // 0x18
    int32_t m_group;     // 0x20
    uint8_t pad_0024[0x4];
    void* m_pIgnoreB;    // 0x28
};

struct LOSEnt
{
    uint8_t pad_0000[0x3a4];
    int32_t m_type;   // 0x3a4
    uint8_t pad_03a8[0xe4];
    int32_t m_flag48c; // 0x48c
    uint8_t pad_0490[0x11c];
    int32_t m_flag5ac; // 0x5ac
};
struct LOSCastRes
{
    uint8_t pad_0000[0xb18];
    int32_t m_val; // 0xb18
};
}
extern "C" {
    extern uint8_t g_TypeSrc_142895798[];
    extern uint8_t g_TypeDst_14289A410[];
    void* __cdecl DynCast_14119FA5C(void*, int32_t, void*, void*, int32_t);
    bool LOSCheck_140C412D0(void*, void*, void*, int32_t, int32_t);
}
// @decomp va=0x140ffeef0 symbol=CWeaponLOSFilter_ShouldHitEntity_140FFEEF0 status=cleaned name=CWeaponLOSFilter::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CWeaponLOSFilter_ShouldHitEntity_140FFEEF0(LOSFilter* self, LOSEnt* ent, int32_t mask)
{
    if (ent->m_type == 0xd || !ent->m_flag5ac)
        return false;
    if (ent->m_flag48c > 0)
    {
        LOSCastRes* res = static_cast<LOSCastRes*>(DynCast_14119FA5C(ent, 0, g_TypeSrc_142895798, g_TypeDst_14289A410, 0));
        if (res && !res->m_val)
            return false;
    }
    if (!LOSCheck_140C412D0(ent, self->m_pIgnoreB, self->m_pOther, mask, self->m_group))
    {
        _ReadWriteBarrier();
        return false;
    }
    return LOSCheck_140C412D0(ent, self->m_pIgnoreA, self->m_pOther, mask, self->m_group);
}
