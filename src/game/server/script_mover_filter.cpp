#include "tier0/platform.h"

struct CScriptMover_Filter
{
    void** vtbl;
    u8 _pad08[0x58C];
    u32 m_iTeamNum;        // 0x594
    u8 _pad598[0x550];
    u64 m_realmsBitMask;   // 0xAE8
    u8 _padAF0[0x8B0];
    s32 m_mode;            // 0x13A0
};

// @decomp va=0x140c0fb40 size=216 symbol=CScriptMover_ShouldCollide status=cleaned name=shared_vfunc_c0fb40 subsys=server_and_world
extern "C" DECOMP_NOINLINE u8 CScriptMover_ShouldCollide(
    CScriptMover_Filter* self,
    const CScriptMover_Filter* other,
    const u8* flags,
    s32 mode)
{
    u32 teamNum = self->m_iTeamNum;
    if (teamNum <= 1)
    {
        if (!flags[0x23FA])
            return 0;
    }
    else if (other->m_iTeamNum == teamNum)
    {
        if (!flags[0x23F8])
            return 0;
    }
    else if (!flags[0x23F9])
    {
        return 0;
    }

    u64 otherMask = static_cast<const volatile CScriptMover_Filter*>(other)->m_realmsBitMask;
    if ((self->m_realmsBitMask & otherMask) == 0)
        return 0;

    typedef u8(__fastcall* CheckFn)(CScriptMover_Filter*);
    if (reinterpret_cast<CheckFn>(self->vtbl[0x6E8 / sizeof(void*)])(self) && !flags[0x23FB])
        return 0;

    s32 curMode = self->m_mode;
    if (curMode == 3)
    {
        if (mode != 3)
            return 0;
    }
    if (curMode == 4)
        return 1;
    if (mode != 4 && curMode != mode)
        return 0;
    return 1;
}
