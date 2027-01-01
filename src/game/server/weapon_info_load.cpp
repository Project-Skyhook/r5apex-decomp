// @decomp-ltcg
#include "tier1/stricmp.h"
#include "tier0/pointer_bits.h"
#include "tier0/wide_bits.h"
#include <intrin.h>
// @decomp-flags /GA /d2mtschedlimit65535
// Weapon KeyValues loader and mod table parser.
#include "tier0/platform.h"
#include <stdlib.h>
#include <string.h>

namespace WeaponDefinitionLoader
{
struct KeyValues
{
    u8 pad00[0x08];
    const char* m_sValue;     // +0x08
    const wchar_t* m_wsValue; // +0x10
    union {
        s32 m_iValue;         // +0x18
        float m_flValue;      // +0x18
    };
    u8 pad1c[0x0c];
    s8 m_iDataType;           // +0x28
    u8 pad29[0x07];
    KeyValues* m_pPeer;       // +0x30
    KeyValues* m_pSub;        // +0x38
};

struct TableEntry24
{
    const char* key;
    u8 pad08[0x10];
};
static_assert(sizeof(TableEntry24) == 0x18, "TableEntry24 size");

struct ModEntry
{
    u16 index;
    u16 firstSetting;
    u16 settingCount;
    u16 flags;
};

#pragma pack(push, 2)
struct BaseModSlot
{
    ModEntry data;
    bool present;
    u8 pad09;
};
#pragma pack(pop)
static_assert(sizeof(BaseModSlot) == 0x0a, "BaseModSlot size");

struct WeaponInfo
{
    u8 pad00[0x02];
    u8 m_bLoaded;                       // +0x02
    u8 pad03[0x02];
    u8 m_bUpdate;                           // +0x05
    char m_szName[0x50];                // +0x06 .. +0x55
    u16 m_hDroppedModel;                // +0x56
    u16 m_hTable1[45];                  // +0x58 .. +0xb1
    u8 padB2[0x06];
    u8 m_bZeroBlock[0x168];             // +0xb8 .. +0x21f
    u16 m_hTable2[5];                   // +0x220 .. +0x229
    u8 pad22a[0x06];
    u64 m_q230[5];                      // +0x230 .. +0x257
    u16 m_hProjTrailAttach;             // +0x258
    u16 m_hWeaponClass;                 // +0x25a
    s32 m_iRumble;                      // +0x25c
    float m_flFireAnimRate;             // +0x260
    s32 m_iWeaponType;                  // +0x264
    s32 m_iAmmoPoolType;                // +0x268
    bool m_bAlwaysShow;                 // +0x26c
    bool m_bStatsRecord;                // +0x26d
    u8 pad26e[0x02];
    float m_flAddOwnerVelFrac;          // +0x270
    bool m_bPlayOffhandCharging;        // +0x274
    bool m_bPlayOffhandStartEnd;        // +0x275
    bool m_bPlayOffhandFire;            // +0x276
    bool m_bIsTossWeapon;               // +0x277
    bool m_bPlayFireSoundOnToss;        // +0x278
    bool m_bAllowEmptyClick;            // +0x279
    bool m_bEmptyReloadOnly;            // +0x27a
    bool m_bNoAmmoPrimary;              // +0x27b
    bool m_bProjAdjustBarrel;           // +0x27c
    bool m_bProjAdjustHand;             // +0x27d
    bool m_bBoneMergeWorldModel;        // +0x27e
    bool m_bEntityColorCharge;          // +0x27f
    bool m_bEntityColorLStar;           // +0x280
    bool m_bUsesIndirectFire;           // +0x281
    u8 pad282[0x02];
    s32 m_iOwnerMuzzleIndex;            // +0x284
    u8 pad288[0x04];
    u16 m_hPickupHoldPrompt;            // +0x28c
    u16 m_hPickupPressPrompt;           // +0x28e
    s32 m_iDamageType;                  // +0x290
    float m_flColorAdsFactor;           // +0x294
    float m_flSmartMinX;                // +0x298
    float m_flSmartMaxX;                // +0x29c
    float m_flSmartMinY;                // +0x2a0
    float m_flSmartMaxY;                // +0x2a4
    bool m_bSmartSearchProj;            // +0x2a8
    bool m_bSmartTitansBlockLOS;        // +0x2a9
    u8 pad2aa[0x02];
    float m_flSmartOwnProjGrace;        // +0x2ac
    const char* m_pTitanLockPoints[14]; // +0x2b0 .. +0x31f
    s32 m_nTitanLockPoints;             // +0x320
    bool m_bSmartNpcUse;                // +0x324
    bool m_bNetOptimize;                // +0x325
    u8 pad326[0x02];
    s32 m_iNpcTargetArmorType;          // +0x328
    s32 m_iNpcTitanAbility;             // +0x32c
    s32 m_iNpcUseCheckType;             // +0x330
    s32 m_iNpcAltFireCheckType;         // +0x334
    float m_flNpcAltFireCheckValue;     // +0x338
    u8 m_SwaySettings[0x344];                 // +0x33c .. +0x67f
    float m_flImpactSoundRadius;        // +0x680
    float m_flScriptedProjMaxTimestep;  // +0x684
    u16 m_hSoundTriggerPull;            // +0x688
    u16 m_hSoundTriggerRelease;         // +0x68a
    float m_flViewmodelShakeFwd;        // +0x68c
    float m_flViewmodelShakeUp;         // +0x690
    float m_flViewmodelShakeRight;      // +0x694
    float m_flViewpunchMult;            // +0x698
    bool m_bDisableTempVMHack;          // +0x69c
    bool m_bOffhandKeepPrimary;         // +0x69d
    bool m_bOffhandHolsterPrimary;      // +0x69e
    bool m_bHideWhenHolstered;          // +0x69f
    bool m_bSpecial3pAttack;            // +0x6a0
    bool m_bSpecial3pAttackAfterCharge; // +0x6a1
    bool m_bGestureAttackAnim;          // +0x6a2
    bool m_bShowGrenadeIndicator;       // +0x6a3
    bool m_bGrenadeShowToOwner;         // +0x6a4
    bool m_bHudGrappleIndicator;        // +0x6a5
    u16 m_hBodygroupNames[32];          // +0x6a6 .. +0x6e5
    u16 m_hBodygroupAdsScope;           // +0x6e6
    u16 m_hClipBodygroup;               // +0x6e8
    u8 pad6ea[0x02];
    s32 m_iClipBgShown;                 // +0x6ec
    s32 m_iClipBgHidden;                // +0x6f0
    bool m_bClipBgMilestone0;           // +0x6f4
    bool m_bClipBgMilestone1;           // +0x6f5
    bool m_bClipBgMilestone2;           // +0x6f6
    bool m_bClipBgMilestone3;           // +0x6f7
    char m_stringPool[0xc00];
    s32 m_stringPoolUsed;
    u8 pad12fc[4];
    u8 m_WeaponSettings[0x1150];               // +0x1300 .. +0x244f
    ModEntry m_Mods[32];                // +0x2450 .. +0x254f
    u8 m_modSettings[512][16];
    s32 m_nMods;                        // +0x4550
    s32 m_nModSettings;
    BaseModSlot m_SPBase;               // +0x4558 .. +0x4561
    BaseModSlot m_MPBase;               // +0x4562 .. +0x456b
    BaseModSlot m_PVEBase;              // +0x456c .. +0x4575
    u8 pad4576[0x02];
    KeyValues* m_pKV;                   // +0x4578
    u8 pad4580[0x20];
    // Each weapon has room for up to 32 groups.
    u32 m_nGroups;
    u8 m_Groups[32][0x498];
};
static_assert(__builtin_offsetof(WeaponInfo, m_SPBase) == 0x4558, "m_SPBase");
static_assert(__builtin_offsetof(WeaponInfo, m_MPBase) == 0x4562, "m_MPBase");
static_assert(__builtin_offsetof(WeaponInfo, m_PVEBase) == 0x456c, "m_PVEBase");
static_assert(__builtin_offsetof(WeaponInfo, m_pKV) == 0x4578, "m_pKV");

static_assert(__builtin_offsetof(WeaponInfo, m_Groups) == 0x45a4, "m_Groups");
static_assert(__builtin_offsetof(WeaponInfo, m_Mods) == 0x2450, "m_Mods");
static_assert(sizeof(ModEntry) == 8, "ModEntry stride");
static_assert(__builtin_offsetof(WeaponInfo, m_stringPoolUsed) == 0x12f8, "string table count");
static_assert(__builtin_offsetof(WeaponInfo, m_modSettings) == 0x2550, "mod settings");
static_assert(__builtin_offsetof(KeyValues, m_iDataType) == 0x28, "KeyValues type");
static_assert(__builtin_offsetof(KeyValues, m_pSub) == 0x38, "KeyValues first child");

extern "C" int ParseWideInteger_1411ADD54(const wchar_t*);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" const char* KV_GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" float KV_GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" u16 InternString_140C725A0(WeaponInfo*, const char*);
static DECOMP_NOINLINE int Q_stricmp_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}
extern "C" void Warning_140464C60(const char*, ...);
extern "C" ptrdiff_t Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" char* FormatString_32_1403280D0(char*, const char*, ...);
extern "C" s32 ParseArmorType_140B51DE0(const char*);
extern "C" void LoadWeaponSway_140FCBBE0(void*, KeyValues*);
extern "C" void LoadWeaponGroups_140C77B90(WeaponInfo*, KeyValues*);
extern "C" void LoadWeaponSettings_140C75730(WeaponInfo*, KeyValues*, void*);
extern "C" void ParseMod_140C75B40(KeyValues*, WeaponInfo*, const char*, ModEntry*);

extern "C" TableEntry24 g_Table1_14172C930[45];
extern "C" TableEntry24 g_Table2_14172C2B0[5];
extern "C" const char* g_WeaponTypes_141458980[9];
extern "C" u16 g_nAmmoPoolTypes_14D4E6F70;
extern "C" const char* g_AmmoPoolTypes_14D4E6F78[];
extern "C" const char* g_TitanAbilities_14131B3D0[5];
extern "C" const char* g_NpcUseChecks_14131B370[10];
extern "C" const char* g_NpcAltFireChecks_14131B490[3];
extern "C" const char g_Empty_141324120[];

static FORCEINLINE s32 KV_GetInt(KeyValues* kv, const char* key, s32 defVal)
{
    KeyValues* dat = KV_FindKey_1404744E0(kv, key, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1: return atoi(dat->m_sValue);
        case 3: return _mm_cvttss_si32(_mm_load_ss(&dat->m_flValue));
        case 5: return ParseWideInteger_1411ADD54(dat->m_wsValue);
        case 7: return 0;
        default: return dat->m_iValue;
        }
    }
    return defVal;
}

static FORCEINLINE char* Q_strncat(char* dst, const char* src, size_t destBufferSize)
{
    size_t len1 = strlen(dst);
    size_t len2 = strlen(src);
    size_t maxCopy = destBufferSize - 1 - len1;
    if (len1 + len2 >= destBufferSize)
        len2 = maxCopy;
    if (len2)
    {
        dst = strncat(dst, src, len2);
        dst[destBufferSize - 1] = 0;
    }
    return dst;
}

static FORCEINLINE KeyValues* GetFirstTrueSubKey(KeyValues* kv)
{
    KeyValues* pRet = kv->m_pSub;
    while (pRet && pRet->m_iDataType != 0)
        pRet = pRet->m_pPeer;
    return pRet;
}

static FORCEINLINE KeyValues* GetNextTrueSubKey(KeyValues* kv)
{
    KeyValues* pRet;
    if (kv)
    {
        pRet = kv->m_pPeer;
        while (pRet && pRet->m_iDataType != 0)
            pRet = pRet->m_pPeer;
    }
    else
        pRet = PointerOps::ThroughSimd(static_cast<KeyValues*>(nullptr));
    return pRet;
}

static FORCEINLINE void FormatTitanIndex(char* dst, u64 i)
{
    // Keep the loop index at native width until the %d argument conversion.
    const u64 v = WideOps::ThroughSimd(i);
    const int n = static_cast<int>(v);
    Format_14047CBE0(dst, 3, "%d", n);
}
} // namespace WeaponDefinitionLoader
using namespace WeaponDefinitionLoader;

// @decomp va=0x140c77ea0 symbol=WeaponInfo_LoadFromKV_140C77EA0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void WeaponInfo_LoadFromKV_140C77EA0(WeaponInfo* self, KeyValues* kv, const char* weaponName)
{
    self->m_bLoaded = 1;
    strncpy(PointerOps::ThroughSimd(self->m_szName), PointerOps::ThroughSimd(weaponName),
            WideOps::ThroughSimd(sizeof(self->m_szName)));
    self->m_szName[sizeof(self->m_szName) - 1] = 0;

    self->m_hDroppedModel = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "droppedmodel", g_Empty_141324120));
    self->m_bUpdate = 0;
    memset(self->m_bZeroBlock, 0, sizeof(self->m_bZeroBlock));
    memset(self->m_q230, 0, sizeof(self->m_q230));

    for (s32 i = 0; i < 45; i++)
        self->m_hTable1[i] = InternString_140C725A0(self, KV_GetString_140474AE0(kv, g_Table1_14172C930[i].key, g_Empty_141324120));
    for (s32 i = 0; i < 5; i++)
        self->m_hTable2[i] = InternString_140C725A0(self, KV_GetString_140474AE0(kv, g_Table2_14172C2B0[i].key, g_Empty_141324120));

    self->m_hProjTrailAttach = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "projectile_trail_attachment", g_Empty_141324120));
    self->m_hWeaponClass = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "weaponClass", g_Empty_141324120));
    self->m_iRumble = KV_GetInt(kv, "rumble", -1);
    // ResetServerRecord_140C73860 seeds the fallback rate to 1.0f.
    self->m_flFireAnimRate = KV_GetFloat_140474A20(kv, "fire_anim_rate", self->m_flFireAnimRate);
    self->m_bPlayOffhandCharging = KV_GetInt(kv, "play_offhand_charging_anim", 0) != 0;
    self->m_bPlayOffhandStartEnd = KV_GetInt(kv, "play_offhand_start_end_anim", 0) != 0;
    self->m_bPlayOffhandFire = KV_GetInt(kv, "play_offhand_fire_anim", 0) != 0;
    self->m_bIsTossWeapon = KV_GetInt(kv, "is_toss_weapon", 0) != 0;
    self->m_bPlayFireSoundOnToss = KV_GetInt(kv, "play_fire_weapon_sound_on_toss", 0) != 0;

    const char* wtype = KV_GetString_140474AE0(kv, "weaponType", g_Empty_141324120);
    s32 wtypeIdx;
    if (wtype)
    {
        if (!*wtype)
        {
            wtypeIdx = 0;
            goto found_wtype;
        }
        for (s32 i = 0; i < 9; i++)
        {
            if (Q_stricmp_140466D30(wtype, g_WeaponTypes_141458980[i]) == 0)
            {
                wtypeIdx = i;
                goto found_wtype;
            }
        }
        Warning_140464C60("Invalid weaponType '%s' specified in '%s'.", wtype, weaponName);
    }
    wtypeIdx = 0;
found_wtype:
    self->m_iWeaponType = wtypeIdx;

    const char* ammoType = KV_GetString_140474AE0(kv, "ammo_pool_type", g_Empty_141324120);
    u32 ammoIdx;
    for (ammoIdx = 0; ammoIdx < g_nAmmoPoolTypes_14D4E6F70; ammoIdx++)
    {
        if (strcmp(ammoType, g_AmmoPoolTypes_14D4E6F78[ammoIdx]) == 0)
            goto found_ammo;
    }
    ammoIdx = ~0u;
found_ammo:
    self->m_iAmmoPoolType = (ammoIdx == ~0u) ? 0 : ammoIdx;

    self->m_bAlwaysShow = KV_GetInt(kv, "alwaysShow", 0) != 0;
    self->m_bStatsRecord = KV_GetInt(kv, "statsRecord", 1) != 0;
    self->m_flAddOwnerVelFrac = KV_GetFloat_140474A20(kv, "add_owner_velocity_frac", 0.0f);
    self->m_bAllowEmptyClick = KV_GetInt(kv, "allow_empty_click", 1) != 0;
    self->m_bEmptyReloadOnly = KV_GetInt(kv, "empty_reload_only", 0) != 0;
    self->m_bProjAdjustBarrel = KV_GetInt(kv, "projectile_adjust_to_gun_barrel", 1) != 0;
    self->m_bProjAdjustHand = KV_GetInt(kv, "projectile_adjust_to_hand", 0) != 0;
    if (self->m_bProjAdjustBarrel && self->m_bProjAdjustHand)
        Warning_140464C60("Weapon \"%s\" has both projectile_adjust_to_gun_barrel and projectile_adjust_to_hand", weaponName);

    self->m_bBoneMergeWorldModel = KV_GetInt(kv, "bone_merge_world_model", 0) != 0;
    self->m_bNoAmmoPrimary = KV_GetInt(kv, "no_ammo_used_on_primary_attack", 0) != 0;
    self->m_bEntityColorCharge = KV_GetInt(kv, "entity_color_from_charge", 0) != 0;
    self->m_bEntityColorLStar = KV_GetInt(kv, "entity_color_from_lstar_heat_fraction", 0) != 0;
    self->m_bUsesIndirectFire = KV_GetInt(kv, "uses_indirect_fire", 0) != 0;
    self->m_iOwnerMuzzleIndex = KV_GetInt(kv, "owner_muzzle_index", 0);

    const char* dmgType = KV_GetString_140474AE0(kv, "damage_type", g_Empty_141324120);
    s32 dmg;
    if (strcmp("bullet", dmgType) == 0)
        dmg = 2;
    else if (strcmp("burn", dmgType) == 0)
        dmg = 8;
    else if (strcmp("sniper", dmgType) == 0)
        dmg = 2;
    else if (strcmp("melee", dmgType) == 0)
        dmg = 0x20000000;
    else if (strcmp("none", dmgType) != 0)
        dmg = 2;
    else
        dmg = 0;
    self->m_iDamageType = dmg;

    self->m_flColorAdsFactor = KV_GetFloat_140474A20(kv, "entity_color_from_ads_factor", 0.0f);
    self->m_flSmartMinX = KV_GetFloat_140474A20(kv, "smart_ammo_screen_min_x", 0.0f);
    self->m_flSmartMaxX = KV_GetFloat_140474A20(kv, "smart_ammo_screen_max_x", 0.0f);
    self->m_flSmartMinY = KV_GetFloat_140474A20(kv, "smart_ammo_screen_min_y", 0.0f);
    self->m_flSmartMaxY = KV_GetFloat_140474A20(kv, "smart_ammo_screen_max_y", 0.0f);
    self->m_bSmartSearchProj = KV_GetInt(kv, "smart_ammo_search_projectiles", 1) != 0;
    self->m_bSmartTitansBlockLOS = KV_GetInt(kv, "smart_ammo_titans_block_los", 0) != 0;
    self->m_flSmartOwnProjGrace = KV_GetFloat_140474A20(kv, "smart_ammo_own_projectile_lock_grace", 2.0f);

    self->m_nTitanLockPoints = 0;
    for (u64 i = 0; i < 14; i++)
    {
        char idxBuf[3];
        FormatTitanIndex(idxBuf, i);
        idxBuf[2] = 0;
        alignas(16) char keyBuf[0x50] = "smart_ammo_titan_lock_point";
        Q_strncat(keyBuf, idxBuf, 0x50);
        const char* val = KV_GetString_140474AE0(kv, keyBuf, g_Empty_141324120);
        self->m_pTitanLockPoints[i] = val;
        if (!val[0]) break;
        self->m_nTitanLockPoints++;
    }

    self->m_bSmartNpcUse = KV_GetInt(kv, "smart_ammo_npc_use", 1) != 0;
    self->m_hPickupHoldPrompt = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "pickup_hold_prompt", "Hold [USE] to pickup [WEAPONNAME]"));
    self->m_hPickupPressPrompt = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "pickup_press_prompt", "Press [USE] to pickup [WEAPONNAME]"));
    self->m_hSoundTriggerPull = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "sound_trigger_pull", g_Empty_141324120));
    self->m_hSoundTriggerRelease = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "sound_trigger_release", g_Empty_141324120));
    self->m_bNetOptimize = KV_GetInt(kv, "net_optimize", 0) != 0;

    struct BodyGroupFormat { char reserved[16]; char text[32]; } fmt;
    for (u32 i = 0; i < 32; i++)
    {
        const char* key = FormatString_32_1403280D0(fmt.text, "bodygroup%i_name", static_cast<int>(i + 1));
        self->m_hBodygroupNames[i] = InternString_140C725A0(self, KV_GetString_140474AE0(kv, key, g_Empty_141324120));
    }

    self->m_hBodygroupAdsScope = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "bodygroup_ads_scope_name", g_Empty_141324120));
    self->m_hClipBodygroup = InternString_140C725A0(self, KV_GetString_140474AE0(kv, "clip_bodygroup", g_Empty_141324120));
    self->m_iClipBgShown = KV_GetInt(kv, "clip_bodygroup_index_shown", 0);
    self->m_iClipBgHidden = KV_GetInt(kv, "clip_bodygroup_index_hidden", 1);
    self->m_bClipBgMilestone0 = KV_GetInt(kv, "clip_bodygroup_show_for_milestone_0", 1) != 0;
    self->m_bClipBgMilestone1 = KV_GetInt(kv, "clip_bodygroup_show_for_milestone_1", 1) != 0;
    self->m_bClipBgMilestone2 = KV_GetInt(kv, "clip_bodygroup_show_for_milestone_2", 1) != 0;
    self->m_bClipBgMilestone3 = KV_GetInt(kv, "clip_bodygroup_show_for_milestone_3", 1) != 0;

    const char* armor = KV_GetString_140474AE0(kv, "npc_target_armor_type", g_Empty_141324120);
    self->m_iNpcTargetArmorType = armor[0] ? ParseArmorType_140B51DE0(armor) : 2;

    const char* titanAbility = KV_GetString_140474AE0(kv, "npc_titan_ability", "WTA_NONE");
    s32 taIdx;
    for (taIdx = 0; taIdx < 5; ++taIdx)
    {
        if (Q_stricmp_140466D30(titanAbility, g_TitanAbilities_14131B3D0[taIdx]) == 0)
            goto found_taIdx;
    }
    taIdx = 0;
found_taIdx:
    self->m_iNpcTitanAbility = taIdx;

    const char* useCheck = KV_GetString_140474AE0(kv, "npc_use_check_type", "WNUC_NONE");
    s32 ucIdx;
    for (ucIdx = 0; ucIdx < 10; ++ucIdx)
    {
        if (Q_stricmp_140466D30(useCheck, g_NpcUseChecks_14131B370[ucIdx]) == 0)
            goto found_ucIdx;
    }
    ucIdx = 0;
found_ucIdx:
    self->m_iNpcUseCheckType = ucIdx;

    const char* altCheck = KV_GetString_140474AE0(kv, "npc_alt_fire_check_type", "WNAF_NONE");
    s32 acIdx;
    for (acIdx = 0; acIdx < 3; ++acIdx)
    {
        if (Q_stricmp_140466D30(altCheck, g_NpcAltFireChecks_14131B490[acIdx]) == 0)
            goto found_acIdx;
    }
    acIdx = 0;
found_acIdx:
    self->m_iNpcAltFireCheckType = acIdx;

    self->m_flNpcAltFireCheckValue = KV_GetFloat_140474A20(kv, "npc_alt_fire_check_value", 0.0f);
    LoadWeaponSway_140FCBBE0(self->m_SwaySettings, kv);
    self->m_flImpactSoundRadius = KV_GetFloat_140474A20(kv, "impact_sound_radius", 200.0f);
    self->m_flScriptedProjMaxTimestep = KV_GetFloat_140474A20(kv, "scripted_projectile_max_timestep", 0.0f);
    self->m_flViewmodelShakeFwd = KV_GetFloat_140474A20(kv, "viewmodel_shake_forward", 0.0f);
    self->m_flViewmodelShakeUp = KV_GetFloat_140474A20(kv, "viewmodel_shake_up", 0.0f);
    self->m_flViewmodelShakeRight = KV_GetFloat_140474A20(kv, "viewmodel_shake_right", 0.0f);
    self->m_flViewpunchMult = KV_GetFloat_140474A20(kv, "viewpunch_multiplier", 1.0f);
    self->m_bDisableTempVMHack = KV_GetInt(kv, "disableTempViewmodelHack", 0) != 0;
    self->m_bOffhandKeepPrimary = KV_GetInt(kv, "offhand_keep_primary_in_hand", 0) != 0;
    self->m_bOffhandHolsterPrimary = KV_GetInt(kv, "offhand_holster_primary", 0) != 0;
    self->m_bHideWhenHolstered = KV_GetInt(kv, "hide_when_holstered", 0) != 0;
    self->m_bSpecial3pAttack = KV_GetInt(kv, "special_3p_attack_anim", 0) != 0;
    self->m_bSpecial3pAttackAfterCharge = KV_GetInt(kv, "special_3p_attack_anim_after_charge", 0) != 0;
    self->m_bGestureAttackAnim = KV_GetInt(kv, "gesture_attack_anim", 1) != 0;
    self->m_bShowGrenadeIndicator = KV_GetInt(kv, "show_grenade_indicator", 0) != 0;
    self->m_bGrenadeShowToOwner = KV_GetInt(kv, "grenade_show_indicator_to_owner", 1) != 0;
    self->m_bHudGrappleIndicator = KV_GetInt(kv, "hud_grapple_indicator", 0) != 0;

    LoadWeaponGroups_140C77B90(self, kv);
    LoadWeaponSettings_140C75730(self, kv, self->m_WeaponSettings);

    memset(&self->m_SPBase.data, 0, sizeof(ModEntry));
    KeyValues* sp = KV_FindKey_1404744E0(kv, "SP_BASE", false);
    if (sp)
    {
        ParseMod_140C75B40(sp, self, weaponName, &self->m_SPBase.data);
        self->m_SPBase.present = true;
    }
    else
    {
        self->m_SPBase.present = false;
    }

    memset(&self->m_MPBase.data, 0, sizeof(ModEntry));
    KeyValues* mp = KV_FindKey_1404744E0(kv, "MP_BASE", false);
    if (mp)
    {
        ParseMod_140C75B40(mp, self, weaponName, &self->m_MPBase.data);
        self->m_MPBase.present = true;
    }
    else
    {
        self->m_MPBase.present = false;
    }

    memset(&self->m_PVEBase.data, 0, sizeof(ModEntry));
    KeyValues* pve = KV_FindKey_1404744E0(kv, "PVE_BASE", false);
    if (pve)
    {
        ParseMod_140C75B40(pve, self, weaponName, &self->m_PVEBase.data);
        self->m_PVEBase.present = true;
    }
    else
    {
        self->m_PVEBase.present = false;
    }

    memset(self->m_Mods, 0, sizeof(self->m_Mods));
    KeyValues* modsKV = KV_FindKey_1404744E0(kv, "Mods", false);
    if (!modsKV)
    {
        self->m_nMods = 0;
    }
    else
    {
        u64 count = 0;
        ModEntry* outMod = self->m_Mods;
        for (KeyValues* sub = GetFirstTrueSubKey(modsKV); sub; sub = GetNextTrueSubKey(sub))
        {
            if (count == 31)
                continue;
            ParseMod_140C75B40(sub, self, weaponName, outMod);
            count++;
            outMod++;
        }
        self->m_nMods = (s32)count;
    }
    self->m_pKV = kv;
}
