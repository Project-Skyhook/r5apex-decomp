// @decomp-flags /fp:precise
// Source Engine: Server weapon, combat, and entity helper routines (< 400 B).
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vec3
{
    float x, y, z;
};

struct ServerEntInfo
{
    void* pEntity;
    int32_t serial;
    uint8_t pad_000c[0x24];
}; // size 0x30

struct EdictTable
{
    uint8_t pad_0000[0x40];
    int16_t flags[1]; // 0x40
};

struct ServerGlobals
{
    uint8_t pad_0000[0x10];
    float curtime;       // 0x10
    uint8_t pad_0014[0x14];
    float curtime28;     // 0x28
    uint8_t pad_002c[0x4c];
    int16_t* edictFlags; // 0x78
};

struct MemAlloc
{
    void** vtbl;
};

struct StringTableEntry
{
    uint8_t pad_0000[0x10];
    const void* pData; // 0x10
}; // size 0x18

struct WeaponModCheck
{
    uint8_t pad_0000[0x11fc];
    uint8_t m_bHasMods;  // 0x11fc
    uint8_t pad_11fd[0xf];
    uint32_t m_modBits;  // 0x120c
    uint8_t pad_1210[0x20];
    uint16_t m_tableIdx; // 0x1230
};

struct Objfac1e0
{
    uint8_t pad_0000[0x38];
    void* m_pThink;      // 0x38
    uint8_t pad_0040[0x18];
    int16_t m_entIdx;    // 0x58
    uint8_t pad_005a[0x2ce];
    uint8_t m_sub328;    // 0x328
    uint8_t pad_0329[0x167];
    uint64_t m_val490;   // 0x490
    uint8_t pad_0498[0x1f69];
    uint8_t m_flag2401;  // 0x2401
};

struct TraceEntZipline
{
    void** vtbl;
    uint8_t pad_0008[0x348];
    uint32_t m_flags350; // 0x350
    uint8_t pad_0354[0x50];
    int32_t m_type3a4;   // 0x3a4
};

struct PlayerPickup
{
    void** vtbl;
    uint8_t pad_0008[0x50];
    uint16_t m_entIdx; // 0x58
};

struct TurretNameArg
{
    uint8_t pad_0000[0x5f08];
    uintptr_t m_nameOff; // 0x5f08
    uint8_t pad_5f10[0x1fd8];
    int32_t m_nameId;    // 0x7ee8
};

struct BlockHdr
{
    uint8_t pad_0000[0x20];
    int32_t m_alignIdx; // 0x20
};

struct BlockWrap
{
    BlockHdr* m_pHdr; // 0x00
};

struct BlockObj
{
    uint8_t* m_pMem;    // 0x00
    BlockWrap* m_pWrap; // 0x08
    uint8_t pad_10[0x8];
    int32_t m_count;    // 0x18
};

struct PilotNpc
{
    void** vtbl;
    uint8_t pad_0008[0x598c];
    int32_t m_state5994; // 0x5994
    uint8_t pad_5998[0x488];
    uint8_t m_sub5e20[0x628];
    int32_t* m_pId6448;  // 0x6448
    uint8_t pad_6450[0x644];
    uint8_t m_b6a94;     // 0x6a94
};

struct ServerWepCooldown
{
    uint8_t pad_0000[0x11f0];
    uint32_t m_hOwner; // 0x11f0
    uint8_t pad_11f4[0x960];
    float m_f1b54;     // 0x1b54
    float m_f1b58;     // 0x1b58
    uint8_t pad_1b5c[0x704];
    float m_f2260;     // 0x2260
    float m_f2264;     // 0x2264
};

struct ServerActiveHandleEnt
{
    void** vtbl;
    uint8_t pad_0008[0xc8c];
    uint32_t m_hC94; // 0xc94
    uint8_t pad_0c98[0x1d0];
    uint32_t m_hE68; // 0xe68
};

struct ObjF979e0
{
    void** vtbl;
    uint8_t pad_0008[0x40];
    uint8_t m_b48; // 0x48
    uint8_t m_b49; // 0x49
    uint8_t m_b4a; // 0x4a
    uint8_t m_b4b; // 0x4b
    uint8_t m_b4c; // 0x4c
    uint8_t pad_004d[0x13];
    float m_f60;   // 0x60
    uint8_t pad_0064[0x10];
    float m_f74;   // 0x74
    float m_f78;   // 0x78
};

struct PredictedProxy23
{
    void** vtbl;
    uint8_t pad_0008[0x50];
    int16_t m_edictIndex;   // 0x58
    uint8_t pad_005a[0xe];
    const char* m_pName;    // 0x68
    uint8_t pad_0070[0x2b8];
    uint8_t m_sub328[0x28]; // 0x328
    uint32_t m_flags350;    // 0x350
    uint8_t pad_0354[0x170];
    int32_t m_val4c4;       // 0x4c4
    uint8_t pad_04c8[0xd2c];
    Vec3 m_v11f4;           // 0x11f4
    uint8_t pad_1200[0x18];
    uint8_t m_b1218;        // 0x1218
};

struct ServerWepLaser
{
    void** vtbl;
    uint8_t pad_0008[0x50];
    int16_t m_edictIndex; // 0x58
    uint8_t pad_005a[0x11d6];
    float m_f1230;        // 0x1230
    uint8_t pad_1234[0x334];
    float m_f1568;        // 0x1568
    uint8_t pad_156c[0x7ec];
    float m_f1d58;        // 0x1d58
    uint8_t pad_1d5c[0xb];
    uint8_t m_b1d67;      // 0x1d67
    uint8_t pad_1d68[0x4];
    int32_t m_i1d6c;      // 0x1d6c
    int32_t m_i1d70;      // 0x1d70
    uint8_t pad_1d74[0xc50];
    float m_f29c4;        // 0x29c4
    float m_f29c8;        // 0x29c8
    uint8_t pad_29cc[0x8];
    uint8_t m_b29d4;      // 0x29d4
};

struct ObjF975e0
{
    void** vtbl;
    uint8_t pad_0008[0x3c];
    int32_t m_i44; // 0x44
    uint8_t m_b48; // 0x48
    uint8_t m_b49; // 0x49
    uint8_t m_b4a; // 0x4a
    uint8_t m_b4b; // 0x4b
    uint8_t m_b4c; // 0x4c
    uint8_t m_b4d; // 0x4d
    uint8_t pad_004e[0x2];
    float m_f50;   // 0x50
    float m_f54;   // 0x54
    float m_f58;   // 0x58
    uint8_t pad_005c[0x10];
    uint8_t m_b6c; // 0x6c
    uint8_t pad_006d[0x3];
    float m_f70;   // 0x70
    float m_f74;   // 0x74
    float m_f78;   // 0x78
};
} // namespace

extern "C"
{
    extern ServerEntInfo g_ServerEntList_14241F1A8[1];
    extern StringTableEntry* g_StringTable_142391238;
    extern ServerGlobals* gpGlobals_Server_14D4EC368;
    extern uint8_t g_FuncRef_140C94D20[];
    extern uint8_t g_DatamapRef_167215060[];
    extern MemAlloc* g_PickupMgr_14D4EC388;
    extern uint8_t g_PickupValid_1694FE770[];
    extern MemAlloc* g_TurretPool_14D4EC360;
    extern uint32_t g_StringBase_142385CC8;
    extern uint8_t g_bFlag_14D4E6F1B;
    extern MemAlloc* g_pMemAlloc_14D40B538;
    extern int32_t g_AlignTbl_14131FE48[];
    extern char g_EmptyStr_141324120[1];
    extern Vec3 g_ProxyVec_167215070;

    void Warning_1408DDB70(const char* fmt, ...);
    void Error_1408DDB70(const char* fmt, ...);
    void Msg_1408DDC70(const char*, ...);
    bool ModLookup_140C77910(const char*, const void*, int32_t*);
    void ObjCleanup_140E37010(void*);
    void SetThink_140D01D90(void*, void*);
    void SetNextThink_140B5CEC0(void*, float, int32_t);
    void SetMove_140CFA4A0(void*, int32_t, int32_t);
    void SubClear_140B72690(void*, int32_t);
    void AddFlag_140B59DB0(void*, int32_t);
    bool TraceBase_140C41890(void*, void*, int32_t);
    void DispatchStr_140CFDCC0(const char*);
    void DispatchEnd_140B61AB0(void*, const char*);
    MemAlloc* MemAllocInit_140462930();
    void* CreateEnt_140CF9780(const char*, const Vec3*, const void*, const void*);
    void SetModel_140B61AB0(void*, const char*);
    int32_t SpawnEnt_140E39180(void*);
    void EntRemove_140E37010(void*);
    void Sub_140F0C730(void*);
    int32_t Sub_140ED92E0(void*);
    void Sub_140E9A020(void*);
    void Sub_140EF3480(void*, void*);
    void Sub_140CFA810(void*);
    void Sub_140B61AB0(void*, const char*);
    void Sub_140B72690(void*, int32_t);
    void Sub_140CFA4A0(void*, int32_t, int32_t);
    void Sub_140B59DB0(void*, int32_t);
    void Sub_140B72A90(void*, uint32_t);
    void Sub_140B75090(void*);
    void Sub_140B74D70(void*);
    bool Sub_14100B5B0(void*);
    void Sub_141007750(void*, int32_t);
    int32_t Sub_14101ABA0(void*, int32_t);
    bool Sub_140FF8F00(void*, int32_t);
    void Sub_14100D650(void*);
}

static inline void* ServerLookupEntity_S5D(uint32_t handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(handle)];
    if (p->serial != static_cast<int32_t>(handle >> 16))
        return nullptr;
    return p->pEntity;
}

// @decomp va=0x140faaf90 symbol=Server_HasMod_140FAAF90 status=cleaned name=sub_140faaf90 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Server_HasMod_140FAAF90(WeaponModCheck* self, const char* modName)
{
    if (!modName || *modName == '\0')
    {
        Warning_1408DDB70("Null string for modname");
        return false;
    }
    if (!self->m_bHasMods)
        return false;
    int32_t bit;
    if (!ModLookup_140C77910(modName, g_StringTable_142391238[self->m_tableIdx].pData, &bit))
        return false;
    return (self->m_modBits & (1u << bit)) != 0;
}

// @decomp va=0x140fac1e0 symbol=Server_ClearThinkAndFlag_140FAC1E0 status=cleaned name=sub_140fac1e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Server_ClearThinkAndFlag_140FAC1E0(Objfac1e0* self)
{
    if (self->m_flag2401)
    {
        ObjCleanup_140E37010(reinterpret_cast<uint8_t*>(self) + 0x40);
        return;
    }
    self->m_val490 = 0;
    self->m_pThink = g_FuncRef_140C94D20;
    SetThink_140D01D90(self, g_DatamapRef_167215060);
    SetNextThink_140B5CEC0(self, gpGlobals_Server_14D4EC368->curtime + 0.15f, 0);
    SetMove_140CFA4A0(self, 0, 0);
    SubClear_140B72690(&self->m_sub328, 0);
    AddFlag_140B59DB0(self, 0x24);
    int16_t* pFlags = &reinterpret_cast<EdictTable*>(gpGlobals_Server_14D4EC368->edictFlags)->flags[self->m_entIdx];
    _InterlockedAnd16(pFlags, static_cast<int16_t>(0xFFEF));
}

// @decomp va=0x140fd4010 symbol=CTraceFilterZipline_ShouldHitEntity_140FD4010 status=cleaned name=CTraceFilterZipline::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CTraceFilterZipline_ShouldHitEntity_140FD4010(void* self, TraceEntZipline* ent, int32_t mask)
{
    if (reinterpret_cast<bool (*)(void*)>(ent->vtbl[0x2e8 / 8])(ent))
        return false;
    if (reinterpret_cast<void* (*)(void*)>(ent->vtbl[0x298 / 8])(ent))
        return false;
    if (reinterpret_cast<bool (*)(void*)>(ent->vtbl[0x2b8 / 8])(ent))
    {
        if (ent->m_type3a4 == 0x15)
            return true;
        if (reinterpret_cast<bool (*)(void*)>(ent->vtbl[0x2c8 / 8])(ent) || (ent->m_flags350 & 0x80000))
            return true;
    }
    return TraceBase_140C41890(self, ent, mask);
}

// @decomp va=0x140b711f0 symbol=Script_GrantClientSidePickup_Internal_140B711F0 status=cleaned name=Script_GrantClientSidePickup_Internal subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Script_GrantClientSidePickup_Internal_140B711F0(PlayerPickup* player, int32_t type, int32_t a3, void* a4, int32_t a5, int32_t a6, int32_t a7)
{
    if (!player || !reinterpret_cast<bool (*)(void*)>(player->vtbl[0x2e8 / 8])(player))
    {
        Warning_1408DDB70("Given ent is not a player.");
        return;
    }
    if (static_cast<uint32_t>(type) > 0x1f || !g_PickupValid_1694FE770[type])
    {
        Warning_1408DDB70("Type #%d is not valid or not initialized.\n", type);
        return;
    }
    typedef void (*GrantFn)(void*, int32_t, int32_t, int32_t, void*, int32_t, int32_t, int32_t);
    reinterpret_cast<GrantFn>(g_PickupMgr_14D4EC388->vtbl[0x138 / 8])(g_PickupMgr_14D4EC388, player->m_entIdx, type, a3, a4, a5, a6, a7);
}

// @decomp va=0x140f93440 symbol=Server_DispatchName_140F93440 status=cleaned name=sub_140f93440 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Server_DispatchName_140F93440(void* self, const TurretNameArg* arg)
{
    const char* name = nullptr;
    if (arg->m_nameId > 0)
        name = reinterpret_cast<const char* (*)(void*, int32_t)>(g_TurretPool_14D4EC360->vtbl[0x20 / 8])(g_TurretPool_14D4EC360, arg->m_nameId);
    if (!name || *name == '\0')
        name = *reinterpret_cast<const char* const*>(static_cast<uintptr_t>(g_StringBase_142385CC8) + arg->m_nameOff);
    if (name && *name != '\0')
    {
        uint8_t prev = g_bFlag_14D4E6F1B;
        g_bFlag_14D4E6F1B = 1;
        DispatchStr_140CFDCC0(name);
        g_bFlag_14D4E6F1B = prev;
    }
    DispatchEnd_140B61AB0(self, name);
}

// @decomp va=0x140fb3d80 symbol=Server_BlockFree_140FB3D80 status=cleaned name=sub_140fb3d80 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Server_BlockFree_140FB3D80(BlockObj* __restrict self)
{
    if (self->m_count > 0)
        Msg_1408DDC70("Player settings block being destroyed while script still holds references to it (script must release the references)");
    if (self->m_pMem)
    {
        uint32_t align = static_cast<uint32_t>(g_AlignTbl_14131FE48[static_cast<uint32_t>(self->m_pWrap->m_pHdr->m_alignIdx)]);
        MemAlloc* alloc = g_pMemAlloc_14D40B538;
        if (!alloc)
        {
            alloc = MemAllocInit_140462930();
            g_pMemAlloc_14D40B538 = alloc;
        }
        reinterpret_cast<void (*)(void*, void*)>(alloc->vtbl[0x28 / 8])(alloc, self->m_pMem - align);
        self->m_pMem = nullptr;
    }
}

// @decomp va=0x140fbd430 symbol=Server_SpawnControlPanel_140FBD430 status=cleaned name=sub_140fbd430 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Server_SpawnControlPanel_140FBD430(const Vec3* pos, const void* ang, const void* a3, const char* model)
{
    void* ent = CreateEnt_140CF9780("prop_control_panel", pos, ang, a3);
    if (ent)
    {
        SetModel_140B61AB0(ent, model);
        if (SpawnEnt_140E39180(ent) >= 0)
            return ent;
    }
    Warning_1408DDB70("Failed to create & spawn turret at (%.2f, %.2f, %.2f) with model '%s'.\n", pos->x, pos->y, pos->z, model);
    if (ent)
        EntRemove_140E37010(static_cast<uint8_t*>(ent) + 0x40);
    return nullptr;
}

// @decomp va=0x14102d1b0 symbol=CNPC_Pilot_OnEvent43_14102D1B0 status=cleaned name=CNPC_Pilot::vfunc_402 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CNPC_Pilot_OnEvent43_14102D1B0(PilotNpc* self, int32_t* pEvt)
{
    if (*pEvt != 0x43)
    {
        Sub_140EF3480(self, pEvt);
        return;
    }
    if (!reinterpret_cast<void* (*)(void*)>(self->vtbl[0x3f8 / 8])(self))
        goto fallback;
    if (self->m_b6a94 == 1)
    {
        Sub_140F0C730(self->m_sub5e20);
        if (self->m_state5994 != 4)
            self->m_state5994 = 3;
        return;
    }
    if (self->m_b6a94 == 0)
    {
        int32_t id = Sub_140ED92E0(self);
        if (id != 0 && (!self->m_pId6448 || *self->m_pId6448 != id))
        {
            Sub_140E9A020(self);
            return;
        }
    }
fallback:
    Sub_140EF3480(self, pEvt);
}

// @decomp va=0x141019e20 symbol=ServerWep_GetCooldown_141019E20 status=cleaned name=sub_141019e20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ServerWep_GetCooldown_141019E20(ServerWepCooldown* self)
{
    void* owner = ServerLookupEntity_S5D(self->m_hOwner);
    if (owner && reinterpret_cast<bool (*)(void*)>((*reinterpret_cast<void***>(owner))[0x230 / 8])(owner) &&
        self->m_f2260 >= 0.0f)
    {
        return (self->m_f2264 > 0.0f) ? self->m_f2264 : self->m_f2260;
    }
    return (self->m_f1b58 > 0.0f) ? self->m_f1b58 : self->m_f1b54;
}

// @decomp va=0x140fd89f0 symbol=Server_GetActiveHandleEnt_140FD89F0 status=cleaned name=sub_140fd89f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Server_GetActiveHandleEnt_140FD89F0(ServerActiveHandleEnt* self)
{
    if (reinterpret_cast<bool (*)(void*)>(self->vtbl[0x310 / 8])(self))
    {
        uint32_t h = self->m_hE68;
        if (h == 0xFFFFFFFFu)
            return nullptr;
        ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(h)];
        if (p->serial != static_cast<int32_t>(h >> 16))
            return nullptr;
        return p->pEntity;
    }
    if (reinterpret_cast<bool (*)(void*)>(self->vtbl[0x318 / 8])(self))
        return nullptr;
    if (reinterpret_cast<bool (*)(void*)>(self->vtbl[0x320 / 8])(self))
    {
        uint32_t h = self->m_hC94;
        if (h == 0xFFFFFFFFu)
            return nullptr;
        ServerEntInfo* p = &g_ServerEntList_14241F1A8[static_cast<uint16_t>(h)];
        if (p->serial != static_cast<int32_t>(h >> 16))
            return nullptr;
        return p->pEntity;
    }
    return nullptr;
}

// @decomp va=0x140f979e0 symbol=ObjF979E0_Reset_140F979E0 status=cleaned name=sub_140f979e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ObjF979E0_Reset_140F979E0(ObjF979e0* self)
{
    if (self->m_b4b != 1)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b4b);
        self->m_b4b = 1;
    }
    if (self->m_b4c != 1)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b4c);
        self->m_b4c = 1;
    }
    if (self->m_b48 != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b48);
        self->m_b48 = 0;
    }
    if (self->m_b49 != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b49);
        self->m_b49 = 0;
    }
    if (self->m_b4a != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b4a);
        self->m_b4a = 0;
    }
    ServerGlobals* g = gpGlobals_Server_14D4EC368;
    if (self->m_f60 != g->curtime)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f60);
        self->m_f60 = g->curtime;
    }
    if (self->m_f74 != 0.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f74);
        self->m_f74 = 0.0f;
    }
    if (self->m_f78 != -1.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f78);
        self->m_f78 = -1.0f;
    }
}

// @decomp va=0x140f932c0 symbol=CPredictedFirstPersonProxy_vfunc_23_140F932C0 status=cleaned name=CPredictedFirstPersonProxy::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CPredictedFirstPersonProxy_vfunc_23_140F932C0(PredictedProxy23* self)
{
    Sub_140CFA810(self);
    reinterpret_cast<void (*)(void*)>(self->vtbl[0xc0 / 8])(self);
    Sub_140B61AB0(self, self->m_pName ? self->m_pName : g_EmptyStr_141324120);
    Sub_140B72690(self->m_sub328, 0);
    Sub_140CFA4A0(self, 0, 0);
    Sub_140B59DB0(self, 0x10);
    self->m_v11f4.x = g_ProxyVec_167215070.x;
    self->m_v11f4.y = g_ProxyVec_167215070.y;
    self->m_v11f4.z = g_ProxyVec_167215070.z;
    int32_t* pVal = &self->m_val4c4;
    if (*pVal != 0)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(gpGlobals_Server_14D4EC368->edictFlags + idx + 32, 0x200);
        *pVal = 0;
    }
    Sub_140B72A90(self->m_sub328, self->m_flags350 | 0x4000u);
    Sub_140B75090(self->m_sub328);
    Sub_140B74D70(self->m_sub328);
    self->m_b1218 = 0;
}

// @decomp va=0x14100b460 symbol=ServerWep_StartLaserTrace_14100B460 status=cleaned name=sub_14100b460 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWep_StartLaserTrace_14100B460(ServerWepLaser* self)
{
    if (self->m_b1d67)
    {
        int32_t n = self->m_i1d6c;
        if (((n * (n - 1)) / 2) * self->m_i1d70 + 1 > 32)
        {
            Error_1408DDB70("Too many sustained laser traces specified. Maximum allowed is %d. Try lowering \"sustained_laser_radial_iterations\" or \"sustained_laser_radial_step\".", 32);
            return false;
        }
    }
    if (!Sub_14100B5B0(self))
        return false;
    Sub_141007750(self, 7);
    int32_t act = Sub_14101ABA0(self, 0x236);
    if (act == 0x236 || !Sub_140FF8F00(self, act))
        Sub_140FF8F00(self, 0x236);
    float now = gpGlobals_Server_14D4EC368->curtime28;
    self->m_f29c4 = now;
    self->m_f29c8 = now;
    self->m_b29d4 = 0;
    Sub_14100D650(self);
    float next = now + self->m_f1d58;
    if (self->m_f1568 != next)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(gpGlobals_Server_14D4EC368->edictFlags + idx + 32, 0x200);
        self->m_f1568 = next;
    }
    if (self->m_f1230 != now)
    {
        int16_t idx = self->m_edictIndex;
        if (idx != -1)
            _InterlockedOr16(gpGlobals_Server_14D4EC368->edictFlags + idx + 32, 0x200);
        self->m_f1230 = now;
    }
    return true;
}

// @decomp va=0x140f975e0 symbol=ObjF975E0_Reset_140F975E0 status=cleaned name=sub_140f975e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ObjF975E0_Reset_140F975E0(ObjF975e0* self)
{
    if (self->m_i44 != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_i44);
        self->m_i44 = 0;
    }
    if (self->m_b48 != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b48);
        self->m_b48 = 0;
    }
    if (self->m_b49 != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b49);
        self->m_b49 = 0;
    }
    if (self->m_b4a != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b4a);
        self->m_b4a = 0;
    }
    if (self->m_b4b != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b4b);
        self->m_b4b = 0;
    }
    if (self->m_b4c != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b4c);
        self->m_b4c = 0;
    }
    if (self->m_b4d != 0)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b4d);
        self->m_b4d = 0;
    }
    if (self->m_f54 != 0.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f54);
        self->m_f54 = 0.0f;
    }
    if (self->m_f58 != 0.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f58);
        self->m_f58 = 0.0f;
    }
    if (self->m_f50 != 0.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f50);
        self->m_f50 = 0.0f;
    }
    if (self->m_b6c != 1)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_b6c);
        self->m_b6c = 1;
    }
    if (self->m_f70 != 0.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f70);
        self->m_f70 = 0.0f;
    }
    if (self->m_f74 != 0.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f74);
        self->m_f74 = 0.0f;
    }
    if (self->m_f78 != -1.0f)
    {
        reinterpret_cast<void (*)(void*, void*)>(self->vtbl[0])(self, &self->m_f78);
        self->m_f78 = -1.0f;
    }
}
