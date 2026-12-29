// @decomp-ltcg
// Source Engine particles: target flag check helper (state 3).
#include "tier0/platform.h"

namespace AgW4mTargetFlagLtcg
{
struct EntInfo_48
{
    void* m_pEntity;
    s32 m_SerialNumber;
    u8 pad0C[0x24];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct Obj_bfd
{
    u8 pad00[0xDC0];
    u8 bDC0;
};

struct Owner_bfd
{
    u8 pad00[0xDC0];
    u8 bDC0;
    u8 padDC1[0x6338 - 0xDC1];
    u32 m_hTarget6338;
    u8 pad633C[0x6914 - 0x633C];
    s32 m_nState6914;
};

extern "C" EntInfo_48 g_EntList_14241F1A8[];
extern "C" u8 sub_140b550f0(void* self);

static FORCEINLINE void* EntGetRaw_bfd(u32 raw)
{
    if (raw == 0xFFFFFFFFu)
        return nullptr;
    EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(raw)];
    if (info->m_SerialNumber == static_cast<s32>(raw >> 16))
        return info->m_pEntity;
    return nullptr;
}
} // namespace AgW4mTargetFlagLtcg

using namespace AgW4mTargetFlagLtcg;

// @decomp va=0x140bfd390 symbol=CheckTargetFlag3_140BFD390 status=cleaned name=sub_140bfd390 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckTargetFlag3_140BFD390(Owner_bfd* self)
{
    if (self->m_nState6914 != 3)
        return false;
    if (sub_140b550f0(self) != 3)
        return false;
    if (static_cast<Obj_bfd*>(EntGetRaw_bfd(self->m_hTarget6338))->bDC0 == 0 && self->bDC0 == 0)
        return false;
    return true;
}
