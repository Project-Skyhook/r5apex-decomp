// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    u8 pad[0x1234];
    s32 state;
    u8 pad1238[0x304];
    float chargeStart;
    float chargeEnd;
    u8 pad1544[13];
    u8 flag1551;
    u8 pad1552[0x752];
    float graceDuration;
    u8 pad1ca8[0x24];
    bool graceEnabled;
};

struct ServerGlobals
{
    byte pad[0x28];
    float curTime;
};

extern "C" ServerGlobals* g_Globals_14D4EC368;
extern "C" void Srv_ResetCharge_14100f060(Weapon*, u8, u8);
extern "C" u8 Srv_GetChargeFlag_14100ef00(Weapon*);

static DECOMP_NOINLINE bool InGraceWindow_140FEAB90(Weapon* self)
{
    float start = self->chargeStart;
    bool active = start > self->chargeEnd && start != 0.0f;
    if (self->graceEnabled)
    {
        float duration = self->graceDuration;
        if ((g_Globals_14D4EC368->curTime - start < duration || !(duration > 0.0f)) && active)
            return true;
    }
    return false;
}
}

// @decomp va=0x14100ef90 symbol=SrvCharge_ResetAuto_14100ef90 status=cleaned name=sub_14100ef90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SrvCharge_ResetAuto_14100ef90(Weapon* self)
{
    if (u32(self->state - 5) <= 1u || InGraceWindow_140FEAB90(self) || self->flag1551) goto reset;
    _ReadBarrier();
    return;
reset:
    u8 flag = Srv_GetChargeFlag_14100ef00(self);
    Srv_ResetCharge_14100f060(self, 0, flag);
}

// @decomp va=0x14100efe0 symbol=SrvCharge_Reset1_14100efe0 status=cleaned name=sub_14100efe0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SrvCharge_Reset1_14100efe0(Weapon* self)
{
    if (u32(self->state - 5) <= 1u || InGraceWindow_140FEAB90(self) || self->flag1551) goto reset;
    _ReadBarrier();
    return;
reset:
    Srv_ResetCharge_14100f060(self, 1, 1);
}
