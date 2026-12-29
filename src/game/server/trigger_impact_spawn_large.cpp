// Server CTriggerImpact spawn handler.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

extern "C" void Init_140CFA810(u8*);
extern "C" void InitTrigger_140E271F0(u8*);
extern "C" void Touch_140E298C0(u8*, u8*);

struct ImpactTrigger
{
    u8 base[0x490];
    decltype(&Touch_140E298C0) touch;
    u8 reserved[0xb18 - 0x498];
    float wait;
    u8 storage[0xd1c - 0xb1c];
};

static FORCEINLINE float UnitRange(float value)
{
    return value < 0.0f ? 0.0f : (value > 1.0f ? 1.0f : value);
}

// @decomp va=0x140e30d90 symbol=TriggerImpact_Spawn_140E30D90 status=cleaned name=CTriggerImpact::Spawn subsys=server_and_world
extern "C" DECOMP_NOINLINE void TriggerImpact_Spawn_140E30D90(ImpactTrigger* self)
{
    u8* trigger = reinterpret_cast<u8*>(self);
    float& first = *reinterpret_cast<float*>(trigger + 0xd14);
    float& second = *reinterpret_cast<float*>(trigger + 0xd18);
    first = UnitRange(first);
    second = UnitRange(second);
    trigger[0xb90] = 1;
    Init_140CFA810(trigger);
    InitTrigger_140E271F0(trigger);
    self->touch = Touch_140E298C0;
    if (self->wait == 0.0f)
        self->wait = 0.2f;
}
