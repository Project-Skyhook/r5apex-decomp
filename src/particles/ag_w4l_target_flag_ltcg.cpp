// @decomp-ltcg
// Source Engine particles: target flag check helper.
#include "tier0/platform.h"

namespace AgW4lTargetFlagLtcg
{
struct EntInfo_48
{
    void* m_pEntity;
    s32   m_SerialNumber;
    u8    pad0C[0x24];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

struct Obj_bfd
{
    u8 pad00[0xDC0];
    u8 bDC0;
};

struct Owner_bfd
{
    u8 pad00[0x633C];
    u32 m_hTarget633C;
    u8 pad6340[0x5D4];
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
} // namespace AgW4lTargetFlagLtcg

using namespace AgW4lTargetFlagLtcg;

// @decomp va=0x140bfd270 symbol=CheckTargetFlag_140BFD270 status=cleaned name=sub_140bfd270 subsys=particles
extern "C" DECOMP_NOINLINE bool CheckTargetFlag_140BFD270(Owner_bfd* self)
{
    if (self->m_nState6914 != 1)
        return false;
    if (sub_140b550f0(self) != 3)
        return false;
    return static_cast<Obj_bfd*>(EntGetRaw_bfd(self->m_hTarget633C))->bDC0 != 0;
}
