#include <intrin.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct LightweightMover
{
    const void* primary;
    void* reserved;
    const void* interfaces[4];
    u8 pad[0x1544 - 0x30];
    bool active;
};
struct Player
{
    u8 pad0[0x98];
    u8 flags;
    u8 pad1[0x3e0 - 0x99];
    s32 health;
    u8 pad2[0x1a18 - 0x3e4];
    float baseValue, overrideValue;
    u8 pad3[0x2604 - 0x1a20];
    u8 alternate;
    u8 pad4[0x2695 - 0x2605];
    u8 evaluated;
    u8 pad5[0x2824 - 0x2696];
    u8 enabled;
    u8 pad6[0x32d1 - 0x2825];
    u8 active, reserved, dirty;
};
}
extern "C" void ConstructMover_14088ECE0(LightweightMover*);
extern "C" const u8 MoverMethods_14144F5D8[];
extern "C" const u8 MoverMethods_141451078[];
extern "C" const u8 MoverMethods_1414594E8[];
extern "C" const u8 MoverMethods_141451D10[];
extern "C" const u8 MoverMethods_14144FF30[];
extern "C" void SetAlternateStance_140869C40(Player*, s32);
extern "C" void SetStance_140869BD0(Player*, s32);
extern "C" bool IsOverrideBlocked_140A5ABB0(Player*);
extern "C" u8 EvaluateState_14086B040(Player*);

// @decomp va=0x1408695e0 symbol=Client_UpdateState_1408695E0 status=cleaned name=sub_1408695e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_UpdateState_1408695E0(Player* self)
{
    self->evaluated = EvaluateState_14086B040(self);
    u8 bNew = (self->enabled || self->alternate) ? 1u : 0u;
    if (self->active != bNew)
    {
        self->active = bNew;
        self->dirty = 1;
    }
}

// @decomp va=0x140869a30 symbol=Client_GetEffectiveParam_140869A30 status=cleaned name=sub_140869a30 subsys=client_entities
extern "C" DECOMP_NOINLINE f32 Client_GetEffectiveParam_140869A30(Player* self)
{
    f32 flVal = self->overrideValue;
    if (flVal >= 0.0f && !IsOverrideBlocked_140A5ABB0(self))
        return flVal;
    return self->baseValue;
}

// @decomp va=0x140869b80 symbol=Client_UpdateStance_140869B80 status=cleaned name=sub_140869b80 subsys=client_entities
extern "C" DECOMP_NOINLINE void Client_UpdateStance_140869B80(Player* self)
{
    s32 nHealth = self->health;
    if (self->alternate != 0)
    {
        if (nHealth <= 0)
            SetAlternateStance_140869C40(self, 2);
        else
            SetAlternateStance_140869C40(self, ((u32)self->flags >> 1) & 1U);
    }
    else
    {
        if (nHealth <= 0)
            SetStance_140869BD0(self, 2);
        else
            SetStance_140869BD0(self, ((u32)self->flags >> 1) & 1U);
    }
}

// @decomp va=0x14088e6e0 symbol=ScriptMoverLightweight_Client_Ctor_14088E6E0 status=cleaned name=sub_14088e6e0 subsys=client_entities
extern "C" DECOMP_NOINLINE LightweightMover* ScriptMoverLightweight_Client_Ctor_14088E6E0(LightweightMover* self)
{
    ConstructMover_14088ECE0(self);
    u64 primary;
    _addcarry_u64(0, reinterpret_cast<u64>(MoverMethods_14144F5D8), 0, &primary);
    _ReadWriteBarrier();
    self->active = true;
    _ReadWriteBarrier();
    self->primary = reinterpret_cast<const void*>(primary);
    self->interfaces[0] = MoverMethods_141451078;
    self->interfaces[1] = MoverMethods_1414594E8;
    self->interfaces[2] = MoverMethods_141451D10;
    self->interfaces[3] = MoverMethods_14144FF30;
    return self;
}
