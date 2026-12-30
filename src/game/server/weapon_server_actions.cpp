// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct EdictTable
{
    byte pad[0x40];
    short flags[0x8000];
};

struct ServerGlobals
{
    byte pad[0x10];
    float curtime;
    byte gap[0x14];
    float curtime28;
    byte gap2[0x78 - 0x2c];
    EdictTable* edictFlags;
};

struct ServerEntity
{
    void** vtbl;
    byte pad[0x38 - 8];
    void (*think)(byte*);
    byte gap[0x58 - 0x40];
    short m_entIdx;
    byte gap2[0x4a8 - 0x5a];
    int m_i4a8;
    byte gap3[0xb10 - 0x4ac];
    byte m_bB10;
    byte gap4[0xb76 - 0xb11];
    byte m_bB76;
    byte gap5[0x1540 - 0xb77];
    float m_chargeEndTime;
    float m_lastChargeFrac;
    byte gap6[0x1ca4 - 0x1548];
    float chargeDuration;
    byte gap7[0x5bfc - 0x1ca8];
    u32 m_flags5bfc;
};

struct RangeData
{
    byte pad[0x10];
    float value;
};

struct RangeEntity
{
    RangeData* data;
    byte pad[0x1c - 8];
    float x;
    float y;
    byte gap[0x48 - 0x24];
    float radiusSquared;
};

extern "C" ServerGlobals* g_pGlobals_14D4EC368;
extern "C" Vector g_VecZero_167215060;
extern "C" byte g_DataDesc_1427CF320[];
extern "C" void Func_140F802D0(byte* entity);
extern "C" void DevWarning_8ddb70(const char*, ...);
extern "C" void EmitWeaponNoise_141010FC0(byte*, float, float, bool);
extern "C" void Sub_141013010(void*, void*, bool, bool);
extern "C" void TrackEntity_140FBB260(void*, void*, void*, void*);
extern "C" void SetNextThink_140B5CEC0(void*, float time, int context);

static FORCEINLINE void MarkEntityDirty(ServerEntity* self)
{
    short index = self->m_entIdx;
    if (index != -1)
        _InterlockedOr16(&g_pGlobals_14D4EC368->edictFlags->flags[index], 0x200);
}
}

// @decomp va=0x1410137a0 size=159 symbol=SetWeaponChargeTime_1410137A0 status=cleaned name=sub_1410137a0 subsys=weapons_and_combat
extern "C" void SetWeaponChargeTime_1410137A0(ServerEntity* self, float charge)
{
    if (self->chargeDuration == 0.0f)
    {
        DevWarning_8ddb70("Weapon does not have a charge fire mode");
        return;
    }
    if (self->m_lastChargeFrac != charge)
    {
        MarkEntityDirty(self);
        self->m_lastChargeFrac = charge;
    }
    ServerGlobals* g = g_pGlobals_14D4EC368;
    float cur = g->curtime28;
    if (self->m_chargeEndTime != cur)
    {
        int16_t idx = self->m_entIdx;
        if (idx != -1)
            _InterlockedOr16(&g->edictFlags->flags[idx], 0x200);
        self->m_chargeEndTime = cur;
    }
}

// @decomp va=0x140f852d0 size=97 symbol=ResetEntityVel_140F852D0 status=cleaned name=sub_140f852d0 subsys=weapons_and_combat
extern "C" void ResetEntityVel_140F852D0(ServerEntity* self)
{
    self->m_flags5bfc |= 0x400;
    if (self->m_i4a8 != 0)
    {
        MarkEntityDirty(self);
        self->m_i4a8 = 0;
    }
    reinterpret_cast<void (*)(void*, void*, int32_t, bool)>(self->vtbl[0x220 / 8])(
        self, &g_VecZero_167215060, 0, true);
}

// @decomp va=0x140f82670 size=93 symbol=ActivateVortexThink_140F82670 status=cleaned name=sub_140f82670 subsys=weapons_and_combat
extern "C" void ActivateVortexThink_140F82670(ServerEntity* self)
{
    if (self->m_bB10 != 1)
    {
        MarkEntityDirty(self);
        self->m_bB10 = 1;
    }
    self->think = Func_140F802D0;
    SetNextThink_140B5CEC0(self, g_pGlobals_14D4EC368->curtime + 0.05f, 0);
}

// @decomp va=0x140f81400 size=55 symbol=ClearFlagB76_140F81400 status=cleaned name=sub_140f81400 subsys=weapons_and_combat
extern "C" void ClearFlagB76_140F81400(ServerEntity* self)
{
    if (self->m_bB76 != 0)
    {
        MarkEntityDirty(self);
        self->m_bB76 = 0;
    }
}

// @decomp va=0x140f85400 size=54 symbol=CheckRange2D_140F85400 status=cleaned name=sub_140f85400 subsys=weapons_and_combat
extern "C" float CheckRange2D_140F85400(RangeEntity* self, const float* pos)
{
    float dx = self->x - pos[0];
    float dy = self->y - pos[1];
    float d2 = dy * dy + dx * dx;
    if (self->radiusSquared > d2)
        return self->data->value;
    return 0.0f;
}

// @decomp va=0x141018750 size=22 symbol=SmartAmmo_TrackEntityA_141018750 status=cleaned name=sub_141018750 subsys=weapons_and_combat
extern "C" void SmartAmmo_TrackEntityA_141018750(void* a, void* ent, void* c, void* d)
{
    if (!ent)
    {
        DevWarning_8ddb70("SmartAmmo_TrackEntity(): no entity given.\n");
        return;
    }
    TrackEntity_140FBB260(a, ent, c, d);
}

// @decomp va=0x141013110 size=12 symbol=Sub_141013110 status=cleaned name=sub_141013110 subsys=weapons_and_combat
extern "C" void Sub_141013110(void* a, void* b)
{
    Sub_141013010(a, b, true, true);
}

// @decomp va=0x1410111e0 size=8 symbol=EmitWeaponNoiseUpdate_1410111E0 status=cleaned name=sub_1410111e0 subsys=weapons_and_combat
extern "C" void EmitWeaponNoiseUpdate_1410111E0(byte* self, float radius, float duration)
{
    EmitWeaponNoise_141010FC0(self, radius, duration, true);
}

// @decomp va=0x140fcea50 size=8 symbol=CZiplineEnd_GetDataMap_140FCEA50 status=cleaned name=CZiplineEnd::vfunc_6 subsys=weapons_and_combat
extern "C" void* CZiplineEnd_GetDataMap_140FCEA50()
{
    return &g_DataDesc_1427CF320;
}
