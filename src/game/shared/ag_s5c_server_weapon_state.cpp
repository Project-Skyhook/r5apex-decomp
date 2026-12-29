// @decomp-flags /fp:precise
// Source Engine: Server weapon state mutators, proxy reset helpers, and network property updates.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ServerGlobals
{
    uint8_t pad_0000[0x10];
    float curtime;       // 0x10
    uint8_t pad_0014[0x14];
    float realTime;      // 0x28
    uint8_t pad_002c[0x4c];
    int16_t* edictFlags; // 0x78
};

struct Vec3
{
    float x, y, z;
};

struct NetVecElem
{
    void** vtbl; // 0x00
    Vec3 m_vecA; // 0x08
    Vec3 m_vecB; // 0x14
}; // size 0x20

struct NetVecContainer
{
    void** vtbl;           // 0x00
    uint8_t pad_0008[0x20];
    NetVecElem m_elems[1]; // 0x28
};

struct ServerDirtyClear
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x46a];
    int32_t m_val4c4;     // 0x4c4
};

struct ServerLifetimeShots
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x11d2];
    int32_t m_shots;      // 0x122c
};

struct ServerTurretSync
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x65f6];
    int32_t m_src;        // 0x6650
    int32_t m_dst;        // 0x6654
};

struct ServerTimestamp
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x11d6];
    float m_time;         // 0x1230
};

struct ServerBurstCount
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x1502];
    int32_t m_burstCount; // 0x155c
    int32_t m_lock;       // 0x1560
};

struct ServerForceRelease
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x11e6];
    uint8_t m_flag1240;   // 0x1240
    uint8_t pad_1241[0x150f];
    int32_t m_type;       // 0x2750
    uint8_t pad_2754[0x290];
    uint8_t m_flag29e4;   // 0x29e4
};

struct ServerDirtyFlag20
{
    uint8_t pad_0000[0x38];
    void* m_pThink;       // 0x38
    uint8_t pad_0040[0x18];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0xd62];
    int32_t m_flags;      // 0xdbc
};

struct ServerProxy294
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0xf9a];
    float m_val;          // 0xff4
};

struct ServerWeaponReset1218
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x11be];
    int32_t m_val1218;    // 0x1218
    uint8_t m_flag121c;   // 0x121c
};

struct ServerWeaponMask1574
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x151a];
    int32_t m_baseMask;   // 0x1574
    int32_t m_activeMask; // 0x1578
    int32_t m_mergedMask; // 0x157c
};

struct ServerWeaponAmmo
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x11ca];
    uint32_t m_ammo;      // 0x1224
    uint8_t pad_1228[0x8cc];
    uint8_t m_bInfinite;  // 0x1af4
};

struct ServerSustainedDischarge
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x150e];
    float m_endTime;      // 0x1568
    uint8_t pad_156c[0x7ec];
    float m_duration;     // 0x1d58
};

struct ServerFlag1238
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x11de];
    uint8_t m_flag;       // 0x1238
    uint8_t pad_1239[0x323];
    int32_t m_count;      // 0x155c
    int32_t m_cur;        // 0x1560
};

struct ServerDroppedModel
{
    uint8_t pad_0000[0x58];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x1e];
    const char* m_pClass; // 0x78
    uint8_t pad_0080[0x1b8];
    const char* m_pName;  // 0x238
    uint8_t pad_0240[0xfd0];
    int32_t m_modelIndex; // 0x1210
};

static FORCEINLINE void ServerNetworkStateChanged(void* ent)
{
    int16_t idx = *reinterpret_cast<int16_t*>(reinterpret_cast<uint8_t*>(ent) + 0x58);
    if (idx != -1)
    {
        extern ServerGlobals* g_Globals_14D4EC368;
        _InterlockedOr16(g_Globals_14D4EC368->edictFlags + idx + 32, 0x200);
    }
}
} // namespace

extern "C" ServerGlobals* g_Globals_14D4EC368;
extern "C" void* g_ModelInfo_14D4EC360;

extern "C" void Error_1408DDB70(const char* fmt, ...);
extern "C" void DevWarning_1408DDC70(const char* fmt, ...);
extern "C" void ServerDirtyClearTail_140C2F740(void* sub);
extern "C" void ServerTurretSyncTail_140EB93D0(void* self);
extern "C" void ServerTimestampTail_14101C950(void* self);
extern "C" void ServerDefaultThink_140CC8F20(void* self);
extern "C" void ServerSetThinkTail_140B5CEC0(void* self, float time, int ctx);
extern "C" void ProxyStepA_140CCCCA0(void* self);
extern "C" void ProxyStepB_140B4E700(void* self);
extern "C" void ProxyTail_140CC8FC0(void* self);
extern "C" void ServerMaskTail_14101B6B0(void* self);
extern "C" void ServerFlag1238Notify_141004970(void* self);
extern "C" void ServerSetDroppedModelTail_140B61AB0(void* self, const char* name);

// @decomp va=0x140f937b0 symbol=Server_ClearVal4C4AndTail_140F937B0 status=cleaned name=sub_140f937b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Server_ClearVal4C4AndTail_140F937B0(ServerDirtyClear* self)
{
    if (self->m_val4c4 != 0)
    {
        ServerNetworkStateChanged(self);
        self->m_val4c4 = 0;
    }
    ServerDirtyClearTail_140C2F740(reinterpret_cast<uint8_t*>(self) + 0xb60);
}

// @decomp va=0x1410131d0 symbol=Weapon_SetLifetimeShots_Server_1410131D0 status=cleaned name=sub_1410131d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetLifetimeShots_Server_1410131D0(ServerLifetimeShots* self, int32_t count)
{
    if (count < 0)
    {
        Error_1408DDB70("Cannot set lifetime shots to a number less than 0.");
        return;
    }
    if (self->m_shots != count)
    {
        ServerNetworkStateChanged(self);
        self->m_shots = count;
    }
}

// @decomp va=0x14103d010 symbol=CNPC_SentryTurret_SyncVal_14103D010 status=cleaned name=CNPC_SentryTurret::vfunc_294 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_SentryTurret_SyncVal_14103D010(ServerTurretSync* self)
{
    if (self->m_dst != self->m_src)
    {
        ServerNetworkStateChanged(self);
        self->m_dst = self->m_src;
    }
    ServerTurretSyncTail_140EB93D0(self);
}

// @decomp va=0x141000ac0 symbol=Weapon_TouchTimestamp_Server_141000AC0 status=cleaned name=sub_141000ac0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_TouchTimestamp_Server_141000AC0(ServerTimestamp* self)
{
    ServerGlobals* g = g_Globals_14D4EC368;
    float now = g->realTime;
    if (self->m_time != now)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(g->edictFlags + idx + 32, 0x200);
        self->m_time = now;
    }
    ServerTimestampTail_14101C950(self);
}

// @decomp va=0x141011660 symbol=Weapon_SetBurstCount_Server_141011660 status=cleaned name=sub_141011660 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetBurstCount_Server_141011660(ServerBurstCount* self, int32_t count)
{
    if (count < 0)
    {
        Error_1408DDB70("Burst count must be >= 0");
        return;
    }
    if (self->m_lock == 0 && self->m_burstCount != count)
    {
        ServerNetworkStateChanged(self);
        self->m_burstCount = count;
    }
}

// @decomp va=0x14101aad0 symbol=Weapon_ForceReleaseFromServer_14101AAD0 status=cleaned name=sub_14101aad0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ForceReleaseFromServer_14101AAD0(ServerForceRelease* self)
{
    if (static_cast<uint32_t>(self->m_type - 1) > 4)
    {
        Error_1408DDB70("Calling ForceReleaseFromServer() only makes sense for offhand weapons right now.");
        return;
    }
    if (self->m_flag1240 != 1)
    {
        ServerNetworkStateChanged(self);
        self->m_flag1240 = 1;
    }
    self->m_flag29e4 = 1;
}

// @decomp va=0x140f933d0 symbol=CPredictedFirstPersonProxy_StartThink_140F933D0 status=cleaned name=CPredictedFirstPersonProxy::vfunc_293 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPredictedFirstPersonProxy_StartThink_140F933D0(ServerDirtyFlag20* self)
{
    int32_t oldFlags = self->m_flags;
    int32_t newFlags = oldFlags | 0x20;
    if (oldFlags != newFlags)
    {
        ServerNetworkStateChanged(self);
        self->m_flags = newFlags;
    }
    self->m_pThink = reinterpret_cast<void*>(&ServerDefaultThink_140CC8F20);
    ServerSetThinkTail_140B5CEC0(self, g_Globals_14D4EC368->curtime, 0);
}

// @decomp va=0x140f936b0 symbol=CPredictedFirstPersonProxy_Reset_140F936B0 status=cleaned name=CPredictedFirstPersonProxy::vfunc_294 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPredictedFirstPersonProxy_Reset_140F936B0(ServerProxy294* self)
{
    if (self->m_val != 0.0f)
    {
        ServerNetworkStateChanged(self);
        self->m_val = 0.0f;
    }
    ProxyStepA_140CCCCA0(self);
    ProxyStepB_140B4E700(self);
    ProxyTail_140CC8FC0(self);
}

// @decomp va=0x140fab930 symbol=ServerWeapon_Reset1218_140FAB930 status=cleaned name=sub_140fab930 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_Reset1218_140FAB930(ServerWeaponReset1218* self)
{
    if (self->m_flag121c != 1)
    {
        ServerNetworkStateChanged(self);
        self->m_flag121c = 1;
    }
    if (self->m_val1218 != 0)
    {
        ServerNetworkStateChanged(self);
        self->m_val1218 = 0;
    }
}

// @decomp va=0x14101bab0 symbol=ServerWeapon_SetActiveMask_14101BAB0 status=cleaned name=sub_14101bab0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_SetActiveMask_14101BAB0(ServerWeaponMask1574* self, int32_t mask)
{
    if (self->m_activeMask != mask)
    {
        ServerNetworkStateChanged(self);
        self->m_activeMask = mask;
    }
    int32_t merged = self->m_baseMask | self->m_activeMask;
    if (self->m_mergedMask != merged)
    {
        ServerNetworkStateChanged(self);
        self->m_mergedMask = merged;
    }
    ServerMaskTail_14101B6B0(self);
}

// @decomp va=0x14101cd40 symbol=ServerWeapon_ConsumeAmmo_14101CD40 status=cleaned name=sub_14101cd40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_ConsumeAmmo_14101CD40(ServerWeaponAmmo* self, uint32_t amount)
{
    if (self->m_bInfinite)
        return;
    uint32_t cur = self->m_ammo;
    if (amount > cur)
    {
        if (cur != 0)
        {
            ServerNetworkStateChanged(self);
            self->m_ammo = 0;
        }
        return;
    }
    uint32_t next = cur - amount;
    if (cur != next)
    {
        ServerNetworkStateChanged(self);
        self->m_ammo = next;
    }
}

// @decomp va=0x141007520 symbol=ServerWeapon_StartSustainedDischarge_141007520 status=cleaned name=sub_141007520 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_StartSustainedDischarge_141007520(ServerSustainedDischarge* self, float scale)
{
    float dur = self->m_duration;
    if (!(dur > 0.0f))
    {
        Error_1408DDB70("Weapon does not have a sustained discharge fire mode");
        return;
    }
    ServerGlobals* g = g_Globals_14D4EC368;
    float endTime = dur * scale + g->realTime;
    if (self->m_endTime != endTime)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(g->edictFlags + idx + 32, 0x200);
        self->m_endTime = endTime;
    }
}

// @decomp va=0x1410010a0 symbol=ServerWeapon_SetFlag1238_1410010A0 status=cleaned name=sub_1410010a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_SetFlag1238_1410010A0(ServerFlag1238* self, bool val)
{
    if (!val && self->m_count > 0 && self->m_cur >= 1)
        ServerFlag1238Notify_141004970(self);
    if (self->m_flag != static_cast<uint8_t>(val))
    {
        ServerNetworkStateChanged(self);
        self->m_flag = val;
    }
}

// @decomp va=0x140ffd8b0 symbol=ServerWeapon_SetDroppedModel_140FFD8B0 status=cleaned name=sub_140ffd8b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ServerWeapon_SetDroppedModel_140FFD8B0(ServerDroppedModel* self, const char* modelName)
{
    typedef int32_t (*GetIdxFn)(void*, const char*);
    int32_t idx = reinterpret_cast<GetIdxFn>((*reinterpret_cast<void***>(g_ModelInfo_14D4EC360))[0x10 / 8])(
        g_ModelInfo_14D4EC360, modelName);
    if (idx < 0)
    {
        const char* cls = self->m_pClass ? self->m_pClass : "";
        const char* nm = self->m_pName ? self->m_pName : "";
        int32_t entIdx = (self->m_edictIndex != -1) ? self->m_edictIndex : 0;
        DevWarning_1408DDC70("%i/%s - %s:  SetDroppedModel:  modelname '%s' is not precached\n", entIdx, nm, cls, modelName);
        return;
    }
    if (self->m_modelIndex != idx)
    {
        ServerNetworkStateChanged(self);
        self->m_modelIndex = idx;
    }
    ServerSetDroppedModelTail_140B61AB0(self, modelName);
}

// @decomp va=0x14102b720 symbol=Server_SetNetVecPair_14102B720 status=cleaned name=sub_14102b720 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Server_SetNetVecPair_14102B720(NetVecContainer* self, int32_t idx, const Vec3* vec)
{
    NetVecElem* elem = &self->m_elems[idx];
    typedef void (*NotifyFn)(void*, void*);
    reinterpret_cast<NotifyFn>(self->vtbl[0])(self, elem);
    reinterpret_cast<NotifyFn>(elem->vtbl[0])(elem, &elem->m_vecA);
    elem->m_vecA = *vec;
    reinterpret_cast<NotifyFn>(elem->vtbl[0])(elem, &elem->m_vecB);
    elem->m_vecB = *vec;
}
