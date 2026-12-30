// @decomp-flags /fp:precise
// Source Engine: Client weapon, combat, and trace helper routines (< 400 B).
#include "tier0/platform.h"
#include <math.h>

struct Vec3
{
    float x, y, z;
};

struct ClientEntInfo
{
    void* pEntity;
    int32_t serial;
    uint8_t pad_000c[0x14];
}; // size 0x20

extern "C"
{
    extern ClientEntInfo g_ClientEntList_141F33F58[1];
    extern int32_t g_ClientState_14171F738;
    extern Vec3 g_VecZero_167215060;

    void Error_1408DDB70(const char* fmt, ...);
    void Warning_1408DDB70(const char*);
    void Sub_140869640(void* obj, Vec3* out);
    void Sub_1408697B0(void* obj, Vec3* out);
    void Sub_14042C150(Vec3* in, Vec3* out);
    void PlayerUpdate_14061F810(void* player);
}

static inline void* ClientLookupEntity_S5D(uint32_t handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    ClientEntInfo* p = &g_ClientEntList_141F33F58[static_cast<uint16_t>(handle)];
    if (p->serial != static_cast<int32_t>(handle >> 16))
        return nullptr;
    return p->pEntity;
}

struct PlayerOriginObj_S5D
{
    uint8_t pad_0000[0x14c];
    Vec3 m_origin;
};

struct C_WeaponX_S5D
{
    uint8_t pad_0000[0x1300];
    uint32_t m_hOwner;
    DECOMP_NOINLINE Vec3 GetOwnerVecA_140A4D3F0();
    DECOMP_NOINLINE Vec3 GetOwnerVecB_140A4D490();
    DECOMP_NOINLINE Vec3 GetPlayerOrigin_140A50080(void* ent);
};

struct C_ClientEntVec_S5D
{
    void** vtbl;
    uint8_t pad_0008[0x3e0];
    int32_t m_i3e8;
    uint8_t pad_03ec[0xf44];
    uint32_t m_hOwner;
    uint8_t pad_1334[0x28];
    Vec3 m_v135c;
    DECOMP_NOINLINE Vec3 GetVec135C_1409C93F0();
};

// @decomp va=0x140a4d3f0 symbol=?GetOwnerVecA_140A4D3F0@C_WeaponX_S5D@@QEAA?AUVec3@@XZ status=cleaned name=sub_140a4d3f0 subsys=weapons_and_combat
Vec3 C_WeaponX_S5D::GetOwnerVecA_140A4D3F0()
{
    void* owner = ClientLookupEntity_S5D(m_hOwner);
    if (owner)
    {
        void* player = reinterpret_cast<void* (*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
        if (player)
        {
            Vec3 tmp;
            Sub_140869640(player, &tmp);
            return tmp;
        }
    }
    Error_1408DDB70("This only works on player owned weapons");
    return static_cast<const Vec3&>(g_VecZero_167215060);
}

// @decomp va=0x140a4d490 symbol=?GetOwnerVecB_140A4D490@C_WeaponX_S5D@@QEAA?AUVec3@@XZ status=cleaned name=sub_140a4d490 subsys=weapons_and_combat
Vec3 C_WeaponX_S5D::GetOwnerVecB_140A4D490()
{
    void* owner = ClientLookupEntity_S5D(m_hOwner);
    if (owner)
    {
        void* player = reinterpret_cast<void* (*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
        if (player)
        {
            Vec3 tmp, res;
            Sub_1408697B0(player, &tmp);
            Sub_14042C150(&tmp, &res);
            return res;
        }
    }
    Error_1408DDB70("This only works on player owned weapons");
    return static_cast<const Vec3&>(g_VecZero_167215060);
}

// @decomp va=0x140a50080 symbol=?GetPlayerOrigin_140A50080@C_WeaponX_S5D@@QEAA?AUVec3@@PEAX@Z status=cleaned name=sub_140a50080 subsys=weapons_and_combat
Vec3 C_WeaponX_S5D::GetPlayerOrigin_140A50080(void* ent)
{
    if (ent)
    {
        PlayerOriginObj_S5D* player = static_cast<PlayerOriginObj_S5D*>(
            reinterpret_cast<void* (*)(void*)>((*reinterpret_cast<void***>(ent))[0x550 / 8])(ent));
        if (player)
        {
            PlayerUpdate_14061F810(player);
            return player->m_origin;
        }
    }
    Warning_1408DDB70("No player given");
    return g_VecZero_167215060;
}

// @decomp va=0x1409c93f0 symbol=?GetVec135C_1409C93F0@C_ClientEntVec_S5D@@QEAA?AUVec3@@XZ status=cleaned name=sub_1409c93f0 subsys=weapons_and_combat
Vec3 C_ClientEntVec_S5D::GetVec135C_1409C93F0()
{
    if (static_cast<uint32_t>(g_ClientState_14171F738 - 6) > 1u)
        return g_VecZero_167215060;
    void* owner = ClientLookupEntity_S5D(m_hOwner);
    if (!owner)
        return g_VecZero_167215060;
    uint8_t* player = static_cast<uint8_t*>(
        reinterpret_cast<void* (*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner));
    if (!player || player[0x452] == 0xc || m_i3e8 == 0)
        return g_VecZero_167215060;
    return m_v135c;
}

namespace
{
struct ConVarInt
{
    uint8_t pad_0000[0x6c];
    int32_t m_nValue; // 0x6c
};

struct ConVarFloat
{
    uint8_t pad_0000[0x68];
    float m_fValue; // 0x68
};

struct ClientGlobals
{
    uint8_t pad_0000[0x10];
    union
    {
        float curtime;
        int32_t tickcount;
    };              // 0x10
    uint8_t pad_0014[0x14];
    float curtime28; // 0x28
};

struct EntFlagsTable
{
    uint8_t pad_0000[0x40];
    uint32_t flags[1]; // 0x40
};

struct AudioMgr
{
    void** vtbl;
};

struct StringTableMgr
{
    void** vtbl;
};

struct HandleEntBase
{
    void** vtbl;
};

struct PhysGlobalObj
{
    uint8_t pad_0000[0x10];
    void* m_pKey;
};

struct PhysData
{
    uint8_t pad_0000[0x8];
    void** m_pKeyPtr;
};

struct TraceEntTunnel
{
    uint8_t pad_0000[0x4d8];
    int32_t m_type;
    uint8_t pad_04dc[0x29c];
    PhysData* m_phys;
};

struct TraceFilterTunnel
{
    void** vtbl;
    uint8_t pad_0008[0x8];
    void* m_pIgnore;
    void* m_pOther;
    int32_t m_group;
};

struct Obj2864
{
    uint8_t pad_0000[0x140];
    Vec3 m_origin;      // 0x140
    uint8_t pad_014c[0x2718];
    uint32_t m_hTarget; // 0x2864
    uint8_t pad_2868[0x28];
    uint8_t m_fallback; // 0x2890
};

struct CustomActSubHdrA
{
    uint8_t pad_0000[0xc0];
    int32_t m_count; // 0xc0
};

struct CustomActSubHdrB
{
    uint8_t pad_0000[0x20];
    int32_t m_count; // 0x20
};

struct CustomActData
{
    uint8_t pad_0000[0x8];
    CustomActSubHdrA* m_pA; // 0x08
    CustomActSubHdrB* m_pB; // 0x10
};

struct WeaponCustomAct
{
    uint8_t pad_0000[0x10];
    void** m_pSubVtbl;       // 0x10
    uint8_t pad_0018[0xf1c];
    uint8_t m_bufF34;        // 0xf34
    uint8_t pad_0f35[0x1ab];
    CustomActData* m_pData;  // 0x10e0
    uint8_t pad_10e8[0x26c];
    int32_t m_act1354;       // 0x1354
    int32_t m_seq1358;       // 0x1358
    uint8_t pad_135c[0x64];
    int32_t m_val13c0;       // 0x13c0
    int32_t m_val13c4;       // 0x13c4
};

struct ZiplineClientObj
{
    void** vtbl;
    uint8_t pad_0008[0x50];
    uint32_t m_flags58;  // 0x58
    uint8_t pad_005c[0x390];
    uint32_t m_flags3ec; // 0x3ec
    uint8_t pad_03f0[0xe8];
    int32_t m_entIdx;    // 0x4d8
    uint8_t pad_04dc[0x2d0];
    int32_t m_tick7ac;   // 0x7ac
};

struct PlayerDc7a0
{
    void** vtbl;
    uint8_t pad_0008[0x3e8];
    int32_t m_team3f0;  // 0x3f0
    uint8_t pad_03f4[0x33c];
    uint8_t m_flag730;  // 0x730
    uint8_t pad_0731[0x2b7];
    uint64_t m_mask9e8; // 0x9e8
    uint8_t pad_09f0[0x1044];
    int32_t m_idx1a34;  // 0x1a34
};

struct ClientTableElem
{
    uint8_t pad_0000[0x16fe];
    uint8_t m_flag16fe; // 0x16fe
    uint8_t pad_16ff[0x3c9];
}; // size 0x1ac8

struct WeaponStart92b0
{
    uint8_t pad_0000[0x1310];
    float m_time1310;   // 0x1310
    uint8_t pad_1314[0x60];
    float m_val1374;    // 0x1374
    uint8_t pad_1378[0x50];
    float m_val13c8;    // 0x13c8
    uint8_t pad_13cc[0x4];
    float m_time13d0;   // 0x13d0
    float m_val13d4;    // 0x13d4
    uint8_t pad_13d8[0x29c];
    int32_t m_val1674;  // 0x1674
    uint8_t pad_1678[0x22c];
    int32_t m_mode18a4; // 0x18a4
    uint8_t pad_18a8[0x149];
    uint8_t m_flag19f1; // 0x19f1
    uint8_t pad_19f2[0xdee];
    int32_t m_mode27e0; // 0x27e0
    uint8_t pad_27e4[0x268];
    int32_t m_val2a4c;  // 0x2a4c
};

struct AllocObj
{
    void* pVtbl;
    void* pOwner;
    void* pArg1;
};

struct AllocSlot
{
    uint8_t pad_0000[0x8];
    uint8_t* pBase;
    uint32_t offset;
};

struct WeaponSettingsFloat
{
    uint8_t pad_0000[0x6d2];
    int16_t m_w6d2; // 0x6d2
};

struct ClientWeaponCommon
{
    void** vtbl;
    uint8_t pad_0008[0x12f8];
    uint32_t m_hOwner;            // 0x1300
    uint8_t pad_1304[0x3b4];
    WeaponSettingsFloat* m_pSettings; // 0x16b8
    uint8_t pad_16c0[0x368];
    float m_f1a28;                // 0x1a28
    uint8_t pad_1a2c[0x848];
    int32_t m_i2274;              // 0x2274
};

struct ClientOwnerPlayer
{
    void** vtbl;
    uint8_t pad_0008[0x3a8b];
    uint8_t m_b3a93; // 0x3a93
};

struct ObjA13f70
{
    void** vtbl;
    uint8_t pad_0008[0xa00];
    uint32_t m_hA08; // 0xa08
    uint8_t pad_0a0c[0x340];
    uint32_t m_hD4C; // 0xd4c
    uint8_t pad_0d50[0x94];
    uint32_t m_hDE4; // 0xde4
};

struct ClientWep4b9e0
{
    uint8_t pad_0000[0x24e4];
    int32_t m_mode;      // 0x24e4
    uint8_t pad_24e8[0x4fa];
    uint8_t m_bFlags[4]; // 0x29e2
};

struct TurretClient
{
    void** vtbl;
    uint8_t pad_0008[0x3e4];
    uint32_t m_flags3ec; // 0x3ec
    uint8_t pad_03f0[0xe8];
    int32_t m_entIdx;    // 0x4d8
    uint8_t pad_04dc[0x2d0];
    int32_t m_tick7ac;   // 0x7ac
};

struct ClientPoseObj
{
    void** vtbl;
    void* pad_0008;      // 0x08
    void** vtbl_render;  // 0x10
    uint8_t pad_0018[0x10c8];
    void* m_pStudio;     // 0x10e0
    uint8_t pad_10e8[0x7ac];
    int32_t m_param1894; // 0x1894
    int32_t m_param1898; // 0x1898
    uint8_t pad_189c[0x4];
    float m_out18a0;     // 0x18a0
    float m_out18a4;     // 0x18a4
    float m_angle18a8;   // 0x18a8
    float m_in18ac;      // 0x18ac
    float m_in18b0;      // 0x18b0
};

struct ClientEnt9d77e0
{
    void** vtbl;
    uint8_t pad_0008[0x1a64];
    float m_f1a6c; // 0x1a6c
};
} // namespace

extern "C"
{
    extern PhysGlobalObj* g_PhysKeyObj_1417242E8;
    extern AudioMgr* g_AudioMgr_14D415020;
    extern ConVarInt* cvar_142343098;
    extern uint8_t g_bPredicting_1423312E8;
    extern uint8_t g_bPredFlag_1423312F8;
    extern ClientGlobals* gpGlobals_Client_14171F448;
    extern EntFlagsTable* g_EntFlags_141720698;
    extern ClientTableElem* g_ClientTable_165D0C5C0;
    extern void* g_AllocOwner_14D4E6D50;
    extern AllocSlot* (*g_pfnAlloc_14C1DF318)(void* key, int32_t size, int32_t align);
    extern void (*g_pfnAllocFinish_14C1DF328)(int32_t size);
    extern uint8_t g_AllocKey_1401E9C20[1];
    extern uint8_t g_AllocVtbl_140AA8150[1];
    extern AudioMgr* g_ClientMgr_14D415040;
    extern ConVarInt* g_ConVar_1418095A8;
    extern StringTableMgr* g_StringMgr_14D413E20;
    extern ConVarFloat* cvar_142315318;

    bool TraceTunnelFallback_1408ADFF0(void*, void*, void*, int32_t, int32_t);
    void UpdateAbsOrigin_140620060(void*);
    void FallbackOrigin_140A06F00(void*, Vec3*, float, float, void*);
    void AudioPlay_1409A7570(void*, const char*);
    void WeaponInitData_1407CA870(void*);
    float WeaponActTime_1401D6100(void*, int32_t, void*);
    void AudioAttach_140A00A20(void*, void*, void*, const char*, uint8_t, uint8_t, int32_t, int32_t);
    bool TeamsFriendlyCli_14082D9C0(int32_t, int32_t);
    float WeaponCalc92b0_140A593E0(void*);
    bool WeaponCheck92b0A_140A59370(void*);
    bool WeaponCheck92b0B_140A55B60(void*);
    float Sub_140865D90(void*);
    bool Sub_140A386C0(void*);
    void* ClientOwnerGetSub_140678300(void*, void*);
    void Sub_1407E2F10(void*, int32_t, int32_t);
    void Sub_1407E3280(void*);
    void TeamCheck_Update_140629B70(void*);
    int32_t Sub_140A57DC0(void*, int32_t);
    int32_t Sub_140A582A0(void*, int32_t);
    bool Sub_140A35C70(void*, int32_t);
    void Sub_1407C0BE0(void*, int32_t);
    void Sub_1407C1360(void*, int32_t);
    const char* Sub_1407DBD40(void*);
    void Sub_1407DBE00(void*, int32_t);
    void Sub_1407CA870(void*);
    float Sub_1405FA340(void*, void*, int32_t, float);
    void Sub_1409D7710(Vec3*, void*, void*);
    void Sub_140858710(void*, Vec3*, int32_t);
}

// @decomp va=0x140a9c260 symbol=CTraceFilterPhysicsTunnel_Client_ShouldHitEntity_140A9C260 status=cleaned name=CTraceFilterPhysicsTunnel_Client::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool CTraceFilterPhysicsTunnel_Client_ShouldHitEntity_140A9C260(TraceFilterTunnel* self, HandleEntBase* pEntity, int32_t contentsMask)
{
    TraceEntTunnel* ent = reinterpret_cast<TraceEntTunnel* (*)(void*)>(pEntity->vtbl[0x30 / 8])(pEntity);
    PhysData* phys = ent->m_phys;
    if (!phys)
        return false;
    if (*phys->m_pKeyPtr != g_PhysKeyObj_1417242E8->m_pKey)
        return false;
    if (ent->m_type == 0x13)
        return false;
    return TraceTunnelFallback_1408ADFF0(pEntity, self->m_pIgnore, self->m_pOther, contentsMask, self->m_group);
}

// @decomp va=0x140a073c0 symbol=Client_GetTargetOrigin_140A073C0 status=cleaned name=sub_140a073c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* Client_GetTargetOrigin_140A073C0(Obj2864* self, Vec3* out, float a3, float a4)
{
    if (ClientLookupEntity_S5D(self->m_hTarget))
    {
        UpdateAbsOrigin_140620060(self);
        *out = self->m_origin;
        return out;
    }
    FallbackOrigin_140A06F00(self, out, a3, a4, &self->m_fallback);
    return out;
}

// @decomp va=0x140a4d550 symbol=ClientWeapon_PlaySoundScoped_140A4D550 status=cleaned name=sub_140a4d550 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_PlaySoundScoped_140A4D550(void* self, const char* name)
{
    if (*name == '\0' || cvar_142343098->m_nValue)
        return;
    int32_t saved = reinterpret_cast<int32_t (*)(void*)>(g_AudioMgr_14D415020->vtbl[0x08 / 8])(g_AudioMgr_14D415020);
    if (!g_bPredicting_1423312E8 || g_bPredFlag_1423312F8)
        AudioPlay_1409A7570(self, name);
    reinterpret_cast<void (*)(void*, int32_t)>(g_AudioMgr_14D415020->vtbl[0])(g_AudioMgr_14D415020, saved);
    reinterpret_cast<void (*)(void*, int32_t, int32_t)>(g_AudioMgr_14D415020->vtbl[0x18 / 8])(g_AudioMgr_14D415020, 0, 1);
}

// @decomp va=0x140a3c400 symbol=ClientWeapon_GetCustomActivityTime_140A3C400 status=cleaned name=sub_140a3c400 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float ClientWeapon_GetCustomActivityTime_140A3C400(WeaponCustomAct* self)
{
    if (self->m_act1354 == -1)
    {
        Warning_1408DDB70("Weapon is not in a custom activity");
        return 0.0f;
    }
    int32_t seq = self->m_seq1358;
    if (!self->m_pData)
    {
        if (reinterpret_cast<void* (*)(void*)>(self->m_pSubVtbl[0x58 / 8])(&self->m_pSubVtbl))
            WeaponInitData_1407CA870(self);
    }
    CustomActData* data = self->m_pData;
    if (!data)
        return 0.1f;
    int32_t count = !data->m_pB ? data->m_pA->m_count : data->m_pB->m_count;
    if (seq >= count || seq < 0)
        return 0.1f;
    return WeaponActTime_1401D6100(data, seq, &self->m_bufF34);
}

// @decomp va=0x140a4e420 symbol=ClientWeapon_AttachAudioScoped_140A4E420 status=cleaned name=sub_140a4e420 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_AttachAudioScoped_140A4E420(void* self, void* a2, void* a3, const char* attach, uint8_t a5, uint8_t a6)
{
    int32_t saved = reinterpret_cast<int32_t (*)(void*)>(g_AudioMgr_14D415020->vtbl[0x08 / 8])(g_AudioMgr_14D415020);
    if (!attach || *attach == '\0')
    {
        Warning_1408DDB70("Null string for attachment");
        return;
    }
    AudioAttach_140A00A20(self, a2, a3, attach, a5, a6, -1, 0);
    reinterpret_cast<void (*)(void*, int32_t)>(g_AudioMgr_14D415020->vtbl[0])(g_AudioMgr_14D415020, saved);
    reinterpret_cast<void (*)(void*, int32_t, int32_t)>(g_AudioMgr_14D415020->vtbl[0x18 / 8])(g_AudioMgr_14D415020, 0, 1);
}

// @decomp va=0x140a0ea00 symbol=C_Zipline_vfunc_24_140A0EA00 status=cleaned name=C_Zipline::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Zipline_vfunc_24_140A0EA00(ZiplineClientObj* __restrict self)
{
    self->m_tick7ac = gpGlobals_Client_14171F448->tickcount;
    EntFlagsTable* tbl = g_EntFlags_141720698;
    if (!(tbl->flags[self->m_entIdx] & 0x100u))
    {
        if (self->m_flags3ec != 0x100u)
        {
            self->m_flags3ec = 0x100u;
            reinterpret_cast<void (*)(void*)>(self->vtbl[0x328 / 8])(self);
        }
    }
    self->m_flags58 |= 0x40000u;
    if (self->m_flags3ec != 0x100u)
    {
        self->m_flags3ec = 0x100u;
        reinterpret_cast<void (*)(void*)>(self->vtbl[0x328 / 8])(self);
    }
    reinterpret_cast<void (*)(void*)>(self->vtbl[0x2e0 / 8])(self);
}

// @decomp va=0x1409dc7a0 symbol=Client_CanAttack_1409DC7A0 status=cleaned name=sub_1409dc7a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Client_CanAttack_1409DC7A0(PlayerDc7a0* a, PlayerDc7a0* b)
{
    if (!b)
        return false;
    if (!a || b->m_flag730)
        return false;
    if (!(a->m_mask9e8 & b->m_mask9e8))
        return false;
    int32_t teamA = a->m_team3f0;
    if (teamA < 2)
        return false;
    int32_t teamB = reinterpret_cast<int32_t (*)(void*)>(b->vtbl[0x2c0 / 8])(b);
    if (teamB < 2)
        return false;
    if (TeamsFriendlyCli_14082D9C0(teamB, teamA))
        return false;
    if (reinterpret_cast<bool (*)(void*)>(b->vtbl[0x598 / 8])(b))
    {
        PlayerDc7a0* p = reinterpret_cast<bool (*)(void*)>(b->vtbl[0x598 / 8])(b) ? b : nullptr;
        if (!g_ClientTable_165D0C5C0[p->m_idx1a34].m_flag16fe)
            return false;
    }
    return true;
}

// @decomp va=0x140a592b0 symbol=ClientWeapon_UpdateStart_140A592B0 status=cleaned name=sub_140a592b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_UpdateStart_140A592B0(WeaponStart92b0* __restrict self)
{
    self->m_val1674 = 0;
    if (WeaponCheck92b0A_140A59370(self) && self->m_val13c8 != 0.0f)
    {
        self->m_val13d4 = WeaponCalc92b0_140A593E0(self);
        float t = gpGlobals_Client_14171F448->curtime28;
        if ((self->m_mode18a4 > 0 || (self->m_mode27e0 == 0 && !self->m_flag19f1)) && self->m_val2a4c > 0)
            t = self->m_time1310;
        self->m_time13d0 = t;
        self->m_val13c8 = 0.0f;
    }
    if (WeaponCheck92b0B_140A55B60(self) && self->m_val1374 > 0.0f)
        self->m_val1374 = 0.0f;
}

// @decomp va=0x140aa8990 symbol=Sub_140AA8990_140AA8990 status=cleaned name=sub_140aa8990 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Sub_140AA8990_140AA8990()
{
    void* owner = g_AllocOwner_14D4E6D50;
    AllocSlot* slot = g_pfnAlloc_14C1DF318(g_AllocKey_1401E9C20, 0x18, 7);
    AllocObj* obj = reinterpret_cast<AllocObj*>(slot->pBase + slot->offset);
    obj->pVtbl = g_AllocVtbl_140AA8150;
    obj->pOwner = owner;
    obj->pArg1 = nullptr;
    g_pfnAllocFinish_14C1DF328(0x18);
}

// @decomp va=0x140a5c6f0 symbol=ClientWeapon_CheckFloat1A28_140A5C6F0 status=cleaned name=sub_140a5c6f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_CheckFloat1A28_140A5C6F0(ClientWeaponCommon* self)
{
    if (self->m_i2274 <= 0)
        return false;
    if (self->m_pSettings->m_w6d2 == 0)
        return false;
    void* owner = ClientLookupEntity_S5D(self->m_hOwner);
    if (!owner)
        return false;
    void** vtbl = *reinterpret_cast<void***>(owner);
    void* obj = reinterpret_cast<void* (*)(void*)>(vtbl[0x550 / 8])(owner);
    if (!obj)
        return false;
    return Sub_140865D90(obj) >= self->m_f1a28;
}

// @decomp va=0x140a386c0 symbol=ClientWeapon_CanUseLocalOwner_140A386C0 status=cleaned name=sub_140a386c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWeapon_CanUseLocalOwner_140A386C0(ClientWeaponCommon* self)
{
    ClientOwnerPlayer* owner = static_cast<ClientOwnerPlayer*>(ClientLookupEntity_S5D(self->m_hOwner));
    if (!owner)
        return false;
    if (!reinterpret_cast<bool (*)(void*)>(owner->vtbl[0x4b8 / 8])(owner))
        return false;
    if (!owner->m_b3a93)
        return false;
    if (reinterpret_cast<bool (*)(void*)>(g_ClientMgr_14D415040->vtbl[0x7e8 / 8])(g_ClientMgr_14D415040))
        return false;
    if (!reinterpret_cast<bool (*)(void*)>(g_ClientMgr_14D415040->vtbl[0x808 / 8])(g_ClientMgr_14D415040))
        return false;
    return g_ConVar_1418095A8->m_nValue != 0;
}

// @decomp va=0x140a39620 symbol=ClientWeapon_ResetOwnerSub_140A39620 status=cleaned name=sub_140a39620 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_ResetOwnerSub_140A39620(ClientWeaponCommon* self)
{
    if (!Sub_140A386C0(self))
        return;
    void* owner = ClientLookupEntity_S5D(self->m_hOwner);
    if (!owner)
        return;
    void* player = reinterpret_cast<void* (*)(void*)>((*reinterpret_cast<void***>(owner))[0x550 / 8])(owner);
    if (!player)
        return;
    void* sub = ClientOwnerGetSub_140678300(player, self);
    if (!sub)
        return;
    Sub_1407E2F10(sub, 0, 0);
    Sub_1407E3280(sub);
    TeamCheck_Update_140629B70(sub);
}

// @decomp va=0x140a13f70 symbol=Client_GetActiveHandleEnt_140A13F70 status=cleaned name=sub_140a13f70 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Client_GetActiveHandleEnt_140A13F70(ObjA13f70* self)
{
    uint32_t h;
    if (reinterpret_cast<bool (*)(void*)>(self->vtbl[0x4e0 / 8])(self))
        h = self->m_hD4C;
    else if (reinterpret_cast<bool (*)(void*)>(self->vtbl[0x4e8 / 8])(self))
        h = self->m_hA08;
    else if (reinterpret_cast<bool (*)(void*)>(self->vtbl[0x4f0 / 8])(self))
        h = self->m_hDE4;
    else
        return nullptr;
    return ClientLookupEntity_S5D(h);
}

// @decomp va=0x140a4b9e0 symbol=ClientWep_PlayAnim4B9E0_140A4B9E0 status=cleaned name=sub_140a4b9e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWep_PlayAnim4B9E0_140A4B9E0(ClientWep4b9e0* self, bool a, bool b, int32_t off)
{
    int32_t mode = self->m_mode;
    int32_t base = (static_cast<uint32_t>(mode - 1) <= 2 && self->m_bFlags[mode] != 0)
        ? (0x1d4 + mode)
        : 0x1d4;
    int32_t act = Sub_140A57DC0(self, base);
    if (act == 0x1d4 || !Sub_140A35C70(self, act))
        Sub_140A35C70(self, 0x1d4);
    int32_t base2;
    if (b)
        base2 = a ? 0x205 : 0x1ff;
    else
        base2 = a ? 0x1f9 : 0x1f3;
    int32_t target = base2 + off;
    int32_t act2 = Sub_140A582A0(self, target);
    if (act2 == target || !Sub_140A35C70(self, act2))
        Sub_140A35C70(self, target);
}

// @decomp va=0x1409f9b20 symbol=C_Turret_vfunc_24_1409F9B20 status=cleaned name=C_Turret::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Turret_vfunc_24_1409F9B20(TurretClient* __restrict self)
{
    self->m_tick7ac = gpGlobals_Client_14171F448->tickcount;
    if (!(g_EntFlags_141720698->flags[self->m_entIdx] & 0x100u))
    {
        if (self->m_flags3ec != 0x100u)
        {
            self->m_flags3ec = 0x100u;
            reinterpret_cast<void (*)(void*)>(self->vtbl[0x328 / 8])(self);
        }
    }
    for (int32_t i = 0; i < 9; ++i)
        Sub_1407C0BE0(self, i);
    for (int32_t i = 0; i < 4; ++i)
        Sub_1407C1360(self, i);
    const char* s1 = Sub_1407DBD40(self);
    if (s1 && s1[0] != '\0')
        reinterpret_cast<void (*)(void*, const char*)>(g_StringMgr_14D413E20->vtbl[0x10 / 8])(g_StringMgr_14D413E20, s1);
    int32_t idx = 0;
    const char* s2 = Sub_1407DBD40(self);
    if (s2 && s2[0] != '\0')
    {
        int32_t v = reinterpret_cast<int32_t (*)(void*, const char*)>(g_StringMgr_14D413E20->vtbl[0x10 / 8])(g_StringMgr_14D413E20, s2);
        idx = v < 0 ? 0 : v;
    }
    Sub_1407DBE00(self, idx);
}

// @decomp va=0x1409f9cc0 symbol=Client_UpdatePoseParams_1409F9CC0 status=cleaned name=sub_1409f9cc0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Client_UpdatePoseParams_1409F9CC0(ClientPoseObj* self)
{
    float v1 = self->m_in18ac;
    float zero = 0.0f;
    if (v1 == 3.4028234663852886e+38f)
        v1 = zero;
    int32_t p1 = self->m_param1898;
    if (p1 >= 0)
    {
        if (!self->m_pStudio && reinterpret_cast<void* (*)(void*)>(self->vtbl_render[0x58 / 8])(&self->vtbl_render))
            Sub_1407CA870(self);
        self->m_out18a0 = Sub_1405FA340(self, self->m_pStudio, p1, v1);
    }
    float v2 = (self->m_in18b0 == 3.4028234663852886e+38f) ? 0.0f : self->m_in18b0;
    int32_t p2 = self->m_param1894;
    if (p2 >= 0)
    {
        if (!self->m_pStudio && reinterpret_cast<void* (*)(void*)>(self->vtbl_render[0x58 / 8])(&self->vtbl_render))
            Sub_1407CA870(self);
        self->m_out18a4 = Sub_1405FA340(self, self->m_pStudio, p2, v2);
    }
    float ang = fmodf(self->m_angle18a8, 360.0f);
    if (ang > 180.0f)
        ang += -360.0f;
    else if (ang < -180.0f)
        ang += 360.0f;
    self->m_angle18a8 = ang;
}

// @decomp va=0x1409d77e0 symbol=Client_ComputeOffset_1409D77E0 status=cleaned name=sub_1409d77e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* Client_ComputeOffset_1409D77E0(Vec3* out, ClientEnt9d77e0* a, ClientEnt9d77e0* b, bool flag)
{
    Vec3 p1, p2;
    Sub_1409D7710(&p1, a, b);
    float x, y, z;
    if (flag &&
        reinterpret_cast<bool (*)(void*)>(a->vtbl[0x4b8 / 8])(a) &&
        (!b || (!reinterpret_cast<bool (*)(void*)>(b->vtbl[0x4b8 / 8])(b) &&
                !reinterpret_cast<bool (*)(void*)>(b->vtbl[0x598 / 8])(b) &&
                !reinterpret_cast<bool (*)(void*)>(b->vtbl[0x4e0 / 8])(b))))
    {
        const Vec3* org = reinterpret_cast<const Vec3* (*)(void*)>(a->vtbl[0x40 / 8])(a);
        x = org->x;
        y = org->y;
        z = (a->m_f1a6c + 1.0f) + org->z;
    }
    else if (reinterpret_cast<bool (*)(void*)>(a->vtbl[0x4b8 / 8])(a))
    {
        void* p = reinterpret_cast<void* (*)(void*)>(a->vtbl[0x550 / 8])(a);
        Sub_140858710(p, &p2, 0);
        x = p2.x;
        y = p2.y;
        z = p2.z;
    }
    else
    {
        const Vec3* org = reinterpret_cast<const Vec3* (*)(void*, Vec3*)>(a->vtbl[0x638 / 8])(a, &p2);
        x = org->x;
        y = org->y;
        z = org->z;
    }
    out->x = p1.x - x;
    out->y = p1.y - y;
    out->z = p1.z - z;
    if (flag &&
        (!b || (!reinterpret_cast<bool (*)(void*)>(b->vtbl[0x4b8 / 8])(b) &&
                !reinterpret_cast<bool (*)(void*)>(b->vtbl[0x598 / 8])(b))))
    {
        out->z += cvar_142315318->m_fValue;
    }
    return out;
}
