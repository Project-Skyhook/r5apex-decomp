// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <float.h>
#include <intrin.h>

// --- Merged from sh_combat_ops_fpprecise.cpp ---
namespace ag_u0 {
// Shared animation sequence event query helper.

struct MdlHeaderA42
{
    u8  pad00[0x0c];
    u32 flags;          // +0x0c
    u8  pad10[0x0c];
    s32 eventOffset;    // +0x1c
};

struct SeqTblA42
{
    u8  pad00[0xc0];
    s32 numSeq;         // +0xc0
    s32 localSeqIdx;    // +0xc4
};

struct VirtualGroupA42
{
    u8  pad00[0x08];
    u8* data;           // +0x08
};

struct ModelWrapA42
{
    u8               pad00[0x08];
    SeqTblA42*       pSeqTbl;   // +0x08
    VirtualGroupA42* pVGroup;   // +0x10
};

struct AnimObjA42
{
    u8            pad00[0x10];
    void**        vtbl10;       // +0x10
    u8            pad18[0xb18];
    float         weights[8];   // +0xb30
    s32           layerIdx[8];  // +0xb50
    s32           numLayers;    // +0xb70
    u8            padb74[0x04];
    s32           cachedSeq;    // +0xb78
    u8            padb7c[0x3b0];
    s32           seqIdx;       // +0xf2c
    u8            padf30[0x1b0];
    ModelWrapA42* pModel;       // +0x10e0
};

extern "C" void Anim_LoadModel_1407ca870(AnimObjA42* self);
extern "C" void Anim_InitHeader_1407bf310(MdlHeaderA42* hdr);

// @decomp va=0x140a42a10 symbol=Anim_HasActivity51_140A42A10 status=cleaned name=sub_140a42a10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Anim_HasActivity51_140A42A10(AnimObjA42* self)
{
    s32 seq = self->seqIdx;
    if (seq != self->cachedSeq)
        return false;

    if (!self->pModel)
    {
        if (reinterpret_cast<void* (*)(void*)>(self->vtbl10[0x58 / 8])(&self->vtbl10))
            Anim_LoadModel_1407ca870(self);
    }

    ModelWrapA42* mdl = self->pModel;
    MdlHeaderA42* hdr;
    if (!mdl->pVGroup)
    {
        SeqTblA42* tbl = mdl->pSeqTbl;
        s32 idx = (static_cast<u32>(seq) < static_cast<u32>(tbl->numSeq)) ? seq : 0;
        hdr = reinterpret_cast<MdlHeaderA42*>(reinterpret_cast<u8*>(tbl) + static_cast<s64>(idx) * 0xd0 + tbl->localSeqIdx);
    }
    else
    {
        hdr = *reinterpret_cast<MdlHeaderA42**>(mdl->pVGroup->data + static_cast<s64>(seq) * 0x18 + 8);
    }

    if ((hdr->flags & 0x10000) == 0)
        Anim_InitHeader_1407bf310(hdr);

    u8* events = reinterpret_cast<u8*>(hdr) + hdr->eventOffset;
    s32 count = self->numLayers;
    for (s32 i = 0; i < count; ++i)
    {
        u8* ev = events + static_cast<s64>(self->layerIdx[i]) * 0x110;
        s32 act;
        if (*reinterpret_cast<u32*>(ev + 8) & 0x400)
            act = *reinterpret_cast<u16*>(ev + 4);
        else
            act = *reinterpret_cast<s32*>(ev + 4);
        if (act == 0x51 && self->weights[i] > 0.0f)
            return true;
    }
    return false;
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_fpprecise_10.cpp ---
namespace ag_u1 {
// Source Engine: Weapon remaining action cooldown time (client and server).

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime; // 0x28
};

struct ClientWeaponCooldown
{
    uint8_t pad_0000[0x1308];
    float m_endTimeA;   // 0x1308
    float m_endTimeB;   // 0x130c
    float m_savedTime;  // 0x1310
    uint8_t pad_1314[0x590];
    int32_t m_modeA;    // 0x18a4
    uint8_t pad_18a8[0x149];
    uint8_t m_bFlag;    // 0x19f1
    uint8_t pad_19f2[0xdee];
    int32_t m_modeB;    // 0x27e0
    uint8_t pad_27e4[0x268];
    int32_t m_count;    // 0x2a4c
};

struct ServerWeaponCooldown
{
    uint8_t pad_0000[0x11f8];
    float m_endTimeA;   // 0x11f8
    float m_endTimeB;   // 0x11fc
    float m_savedTime;  // 0x1200
    uint8_t pad_1204[0x610];
    int32_t m_modeA;    // 0x1814
    uint8_t pad_1818[0x149];
    uint8_t m_bFlag;    // 0x1961
    uint8_t pad_1962[0xdee];
    int32_t m_modeB;    // 0x2750
    uint8_t pad_2754[0x268];
    int32_t m_count;    // 0x29bc
};

static FORCEINLINE float FloatMax(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" GlobalVarsBase* g_Globals_14D4EC368;

// @decomp va=0x140a43e70 symbol=Weapon_GetRemainingTime_Client_140A43E70 status=cleaned name=Weapon_GetRemainingTime_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetRemainingTime_Client_140A43E70(
    const ClientWeaponCooldown* self)
{
    float refTime = gpGlobals_Client_14171F448->curtime;
    if ((self->m_modeA > 0 || (self->m_modeB == 0 && !self->m_bFlag)) && self->m_count > 0)
        refTime = self->m_savedTime;

    float endTime = FloatMax(self->m_endTimeA, self->m_endTimeB);
    return FloatMax(0.0f, endTime - refTime);
}

// @decomp va=0x141007f00 symbol=Weapon_GetRemainingTime_Server_141007F00 status=cleaned name=Weapon_GetRemainingTime_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetRemainingTime_Server_141007F00(
    const ServerWeaponCooldown* self)
{
    float refTime = g_Globals_14D4EC368->curtime;
    if ((self->m_modeA > 0 || (self->m_modeB == 0 && !self->m_bFlag)) && self->m_count > 0)
        refTime = self->m_savedTime;

    float endTime = FloatMax(self->m_endTimeA, self->m_endTimeB);
    return FloatMax(0.0f, endTime - refTime);
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_fpprecise_11.cpp ---
namespace ag_u2 {
// Source Engine: Client weapon timing, sound scoping, turret dispatch, and missile helpers.

namespace
{
struct ClientGlobals
{
    uint8_t pad_0000[0x28];
    float curtime; // 0x28
};

struct Vec3
{
    float x, y, z;
};

struct ClientMgr
{
    void** vtbl;
};

struct WeaponIntVal
{
    uint8_t pad_0000[0x13a6];
    uint8_t m_bHasVal; // 0x13a6
    uint8_t pad_13a7[0x59];
    int32_t m_val;     // 0x1400
};

struct ClientWeaponActive
{
    uint8_t pad_0000[0x1308];
    float m_time1308; // 0x1308
    uint8_t pad_130c[0x38];
    int32_t m_state;  // 0x1344
    uint8_t pad_1348[0xae4];
    float m_window;   // 0x1e2c
    uint8_t pad_1e30[0xc20];
    uint8_t m_flag;   // 0x2a50
};

struct ClientFlag1348
{
    uint8_t pad_0000[0x1348];
    uint8_t m_flag;  // 0x1348
    uint8_t pad_1349[0x323];
    int32_t m_count; // 0x166c
    int32_t m_cur;   // 0x1670
};

struct ClientChargeWeapon
{
    uint8_t pad_0000[0x1d34];
    float m_chargeScale; // 0x1d34
};

struct ClientWeaponTiming
{
    uint8_t pad_0000[0x1308];
    float m_time1308;    // 0x1308
    float m_time130c;    // 0x130c
    uint8_t pad_1310[0x35c];
    int32_t m_count166c; // 0x166c
    int32_t m_cur1670;   // 0x1670
    uint8_t pad_1674[0x230];
    int32_t m_val18a4;   // 0x18a4
    float m_add18a8;     // 0x18a8
};

struct ClientTurretNameArg
{
    uint8_t pad_0000[0x2240];
    uintptr_t m_nameOffset; // 0x2240
    uint8_t pad_2248[0x1f58];
    int32_t m_nameId;       // 0x41a0
};

struct ClientWeaponStartAnim
{
    uint8_t pad_0000[0x1310];
    float m_time1310;     // 0x1310
    uint8_t pad_1314[0x114];
    float m_time1428;     // 0x1428
    uint8_t pad_142c[0x268];
    uint8_t m_flag1694;   // 0x1694
    uint8_t pad_1695[0x20f];
    int32_t m_mode18a4;   // 0x18a4
    uint8_t pad_18a8[0x149];
    uint8_t m_flag19f1;   // 0x19f1
    uint8_t pad_19f2[0xd0e];
    const char* m_pSound; // 0x2700
    uint8_t pad_2708[0xb8];
    uint8_t m_flag27c0;   // 0x27c0
    uint8_t pad_27c1[0x1f];
    int32_t m_mode27e0;   // 0x27e0
    uint8_t pad_27e4[0x268];
    int32_t m_val2a4c;    // 0x2a4c
};

struct ClientWeaponSound2148
{
    uint8_t pad_0000[0x2148];
    const char* m_pSound; // 0x2148
};

struct ClientMissile7
{
    uint8_t pad_0000[0xd0];
    float* m_pCurTime;  // 0xd0
    uint8_t pad_00d8[0x1234];
    float m_time130c;   // 0x130c
    uint8_t pad_1310[0xf2c];
    float m_num223c;    // 0x223c
    float m_den2240;    // 0x2240
    uint8_t pad_2244[0x234];
    uint8_t m_flag2478; // 0x2478
    uint8_t pad_2479[0x73];
    uint8_t m_flag24ec; // 0x24ec
    uint8_t pad_24ed[0x2fb];
    uint8_t m_flag27e8; // 0x27e8
    uint8_t pad_27e9[0x3];
    Vec3 m_pos27ec;     // 0x27ec
    uint8_t m_flag27f8; // 0x27f8
};
} // namespace

extern "C" ClientGlobals* gpGlobals_Client_14171F448;
extern "C" ClientMgr* g_TurretPool_14D413E20;
extern "C" ClientMgr* g_AudioMgr_14D415020;
extern "C" uint8_t g_bFlag_14D475397;
extern "C" uint8_t g_bPredicting_1423312E8;
extern "C" uint8_t g_bPredFlag_1423312F8;
extern "C" uint32_t g_StringBase_142385CC8;
extern "C" const Vec3 g_DefaultVec_167215060;

extern "C" void Error_1408DDB70(const char* fmt, ...);
extern "C" void ClientWeaponNotify_140A3FA00(void* self);
extern "C" void ClientWeaponReset_140A5DF00(void* self);
extern "C" float Weapon_GetChargeFraction_140A50850(void* self);
extern "C" float ClientWeaponBaseTime_140A58FB0(void* self);
extern "C" void ClientWeaponUpdate_140A01070(void* self, void* a2, void* a3);
extern "C" void ClientWeaponSetSound_1409A7690(void* self, const char* name);
extern "C" void ClientWeaponPlaySound_140A4D620(void* self, const char* name, const char* empty);
extern "C" uint8_t ClientEntCheck_14066CE30(void* ent);
extern "C" void MissileExpire_140A050C0(void* baseEnt);
extern "C" void MissileBase7_1409E5BD0(void* self, int32_t a2);

// @decomp va=0x140a50520 symbol=Weapon_GetValOrInvalid_140A50520 status=cleaned name=sub_140a50520 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int32_t Weapon_GetValOrInvalid_140A50520(const WeaponIntVal* self)
{
    if (!self->m_bHasVal)
        return -1;
    return self->m_val;
}

// @decomp va=0x140a3e3d0 symbol=Weapon_IsActiveState_Client_140A3E3D0 status=cleaned name=sub_140a3e3d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Weapon_IsActiveState_Client_140A3E3D0(const ClientWeaponActive* self)
{
    int32_t state = self->m_state;
    if (state == 2)
        return true;
    if (state == 4 && self->m_window > (self->m_time1308 - gpGlobals_Client_14171F448->curtime))
        return true;
    return self->m_flag != 0;
}

// @decomp va=0x140a3c580 symbol=Weapon_SetFlag1348_Client_140A3C580 status=cleaned name=sub_140a3c580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SetFlag1348_Client_140A3C580(ClientFlag1348* self, bool val)
{
    if (!val)
    {
        if (self->m_count > 0 && self->m_cur >= 1)
            ClientWeaponNotify_140A3FA00(self);
        ClientWeaponReset_140A5DF00(self);
    }
    self->m_flag = val;
}

// @decomp va=0x140a50980 symbol=Weapon_GetChargeTime_Client_140A50980 status=cleaned name=sub_140a50980 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE float Weapon_GetChargeTime_Client_140A50980(ClientChargeWeapon* self)
{
    float scale = self->m_chargeScale;
    if (scale == 0.0f)
    {
        Error_1408DDB70("Weapon does not have a charge fire mode");
        return 0.0f;
    }
    float result = 0.0f;
    if (scale > 0.0f)
        result = Weapon_GetChargeFraction_140A50850(self) * scale;
    return result;
}

// @decomp va=0x140a3fa00 symbol=ClientWeapon_AdvanceTiming_140A3FA00 status=cleaned name=sub_140a3fa00 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_AdvanceTiming_140A3FA00(ClientWeaponTiming* self)
{
    float next = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(self->m_time1308), _mm_set_ss(self->m_time130c)));
    next += self->m_add18a8;
    next -= ClientWeaponBaseTime_140A58FB0(self);
    self->m_count166c = self->m_val18a4;
    self->m_cur1670 = 0;
    self->m_time1308 = next;
    self->m_time130c = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(self->m_time130c), _mm_set_ss(next)));
}

// @decomp va=0x140a4ea30 symbol=ClientWeapon_UpdateScoped_140A4EA30 status=cleaned name=sub_140a4ea30 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_UpdateScoped_140A4EA30(void* self, void* a2, void* a3)
{
    typedef int32_t (*SaveFn)(void*);
    typedef void (*RestoreFn)(void*, int32_t);
    typedef void (*FlushFn)(void*, int32_t, int32_t);
    int32_t saved = reinterpret_cast<SaveFn>(g_AudioMgr_14D415020->vtbl[0x08 / 8])(g_AudioMgr_14D415020);
    ClientWeaponUpdate_140A01070(self, a2, a3);
    reinterpret_cast<RestoreFn>(g_AudioMgr_14D415020->vtbl[0])(g_AudioMgr_14D415020, saved);
    reinterpret_cast<FlushFn>(g_AudioMgr_14D415020->vtbl[0x18 / 8])(g_AudioMgr_14D415020, 0, 1);
}

// @decomp va=0x140a4de10 symbol=ClientWeapon_SetSoundScoped_140A4DE10 status=cleaned name=sub_140a4de10 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_SetSoundScoped_140A4DE10(void* self, const char* name)
{
    if (*name == '\0')
        return;
    typedef int32_t (*SaveFn)(void*);
    typedef void (*RestoreFn)(void*, int32_t);
    typedef void (*FlushFn)(void*, int32_t, int32_t);
    int32_t saved = reinterpret_cast<SaveFn>(g_AudioMgr_14D415020->vtbl[0x08 / 8])(g_AudioMgr_14D415020);
    if (!g_bPredicting_1423312E8 || g_bPredFlag_1423312F8)
        ClientWeaponSetSound_1409A7690(self, name);
    reinterpret_cast<RestoreFn>(g_AudioMgr_14D415020->vtbl[0])(g_AudioMgr_14D415020, saved);
    reinterpret_cast<FlushFn>(g_AudioMgr_14D415020->vtbl[0x18 / 8])(g_AudioMgr_14D415020, 0, 1);
}

// @decomp va=0x1409c94c0 symbol=ClientTurret_DispatchName_1409C94C0 status=cleaned name=sub_1409c94c0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientTurret_DispatchName_1409C94C0(void* unused, const ClientTurretNameArg* arg)
{
    const char* name = nullptr;
    if (arg->m_nameId > 0)
    {
        typedef const char* (*GetNameFn)(void*, int32_t);
        name = reinterpret_cast<GetNameFn>(g_TurretPool_14D413E20->vtbl[0x20 / 8])(g_TurretPool_14D413E20, arg->m_nameId);
    }
    if (!name || *name == '\0')
        name = *reinterpret_cast<const char* const*>(arg->m_nameOffset + g_StringBase_142385CC8);
    if (name && *name != '\0')
    {
        uint8_t prev = g_bFlag_14D475397;
        g_bFlag_14D475397 = 1;
        typedef void (*DispatchFn)(void*, const char*);
        reinterpret_cast<DispatchFn>(g_TurretPool_14D413E20->vtbl[0x10 / 8])(g_TurretPool_14D413E20, name);
        g_bFlag_14D475397 = prev;
    }
}

// @decomp va=0x140a4e380 symbol=ClientWeapon_StartAnim_140A4E380 status=cleaned name=sub_140a4e380 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_StartAnim_140A4E380(ClientWeaponStartAnim* self)
{
    if (g_bPredicting_1423312E8 && !g_bPredFlag_1423312F8)
        return;
    if (self->m_flag27c0 && !self->m_flag1694)
        return;
    float t = gpGlobals_Client_14171F448->curtime;
    if ((self->m_mode18a4 > 0 || (self->m_mode27e0 == 0 && !self->m_flag19f1)) && self->m_val2a4c > 0)
        t = self->m_time1310;
    self->m_time1428 = t;
    const char* snd = self->m_pSound;
    if (*snd != '\0')
        ClientWeaponPlaySound_140A4D620(self, snd, "");
    self->m_flag1694 = 0;
}

// @decomp va=0x140a4d8f0 symbol=ClientWeapon_TriggerSound_140A4D8F0 status=cleaned name=sub_140a4d8f0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientWeapon_TriggerSound_140A4D8F0(ClientWeaponSound2148* self, uint8_t* player)
{
    if (!self->m_pSound || *self->m_pSound == '\0')
        return;
    if (!player)
        return;
    typedef uint8_t (*IsPlayerFn)(void*);
    if (!reinterpret_cast<IsPlayerFn>((*reinterpret_cast<void***>(player))[0x4b8 / 8])(player))
        return;
    if (!player[0x3a92] || ClientEntCheck_14066CE30(player))
        return;
    ClientWeaponSetSound_1409A7690(self, self->m_pSound);
}

// @decomp va=0x140a04b10 symbol=C_Missile_OnDataChanged_140A04B10 status=cleaned name=C_Missile::vfunc_7 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_Missile_OnDataChanged_140A04B10(ClientMissile7* self, int32_t updateType)
{
    if (updateType == 1)
    {
        self->m_flag27e8 = 0;
        self->m_pos27ec.x = g_DefaultVec_167215060.x;
        self->m_pos27ec.y = g_DefaultVec_167215060.y;
        self->m_pos27ec.z = g_DefaultVec_167215060.z;
        self->m_flag27f8 = 0;
    }
    if (!self->m_flag24ec && self->m_flag2478)
    {
        float den = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(self->m_den2240), _mm_set_ss(FLT_MIN)));
        float endTime = self->m_num223c / den + self->m_time130c;
        if (*self->m_pCurTime >= endTime)
            MissileExpire_140A050C0(reinterpret_cast<uint8_t*>(self) - 0x18);
    }
    MissileBase7_1409E5BD0(self, updateType);
}
} // namespace ag_u2

// --- Merged from sh_combat_ops_fpprecise_12.cpp ---
namespace ag_u3 {
// Source Engine: Particle trace operator control-point update and shared bitflag remapper.

namespace
{
struct TraceObj
{
    uint8_t pad_0000[0x1a0];
    void* m_pMgr; // 0x1a0
};

struct ParticleTraceOp
{
    uint8_t pad_0000[0x78];
    float m_clampVal; // 0x78
    uint8_t pad_007c[0x4];
    uint8_t m_bClamp; // 0x80
    uint8_t pad_0081[0x8];
    uint8_t m_name;   // 0x89
    uint8_t pad_008a[0xa2];
    int32_t m_id;     // 0x12c
};

struct BitRemapBase
{
    void** vtbl;
};
} // namespace

extern "C" TraceObj* g_ParticleSystemMgr_14D4E6D68;

// @decomp va=0x140aaa1a0 symbol=C_OP_WorldTraceConstraint_Update_140AAA1A0 status=cleaned name=C_OP_WorldTraceConstraint::vfunc_1 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_OP_WorldTraceConstraint_Update_140AAA1A0(ParticleTraceOp* self)
{
    void* mgr = g_ParticleSystemMgr_14D4E6D68->m_pMgr;
    typedef int32_t (*LookupFn)(void*, const uint8_t*);
    self->m_id = reinterpret_cast<LookupFn>((*reinterpret_cast<void***>(mgr))[0xa0 / 8])(mgr, &self->m_name);
    if (self->m_bClamp)
    {
        __m128 v = _mm_set_ss(self->m_clampVal);
        v = _mm_max_ss(v, _mm_setzero_ps());
        v = _mm_min_ss(v, _mm_set_ss(1.0f));
        self->m_clampVal = _mm_cvtss_f32(v);
    }
}

// @decomp va=0x140aa8a20 symbol=Shared_RemapBitFlags_140AA8A20 status=cleaned name=shared_vfunc_aa8a20 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE uint32_t Shared_RemapBitFlags_140AA8A20(BitRemapBase* self)
{
    typedef uint32_t (*GetFn)(void*);
    uint32_t in = reinterpret_cast<GetFn>(self->vtbl[0x38 / 8])(self);
    uint32_t out = 0;
    if (in & 0x5u) out |= 0x2u;
    if (in & 0x102u) out |= 0x4u;
    if (in & 0x101030u) out |= 0x10u;
    if (in & 0x1800408u) out |= 0x20u;
    if (in & 0x100c0u) out |= 0x40u;
    if (in & 0x2200u) out |= 0x80u;
    if (in & 0xc000u) out |= 0x100u;
    if (in & 0x280000u) out |= 0x200u;
    return out;
}
} // namespace ag_u3

// --- Merged from sh_combat_ops_fpprecise_13.cpp ---
namespace ag_u4 {
// Source Engine: Server weapon state mutators, proxy reset helpers, and network property updates.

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
} // namespace ag_u4
