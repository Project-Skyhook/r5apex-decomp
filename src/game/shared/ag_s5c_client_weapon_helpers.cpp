// @decomp-flags /fp:precise
// Source Engine: Client weapon timing, sound scoping, turret dispatch, and missile helpers.
#include "tier0/platform.h"
#include <float.h>
#include <xmmintrin.h>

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
