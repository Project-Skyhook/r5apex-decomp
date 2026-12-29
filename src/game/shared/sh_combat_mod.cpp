// Consolidated Source Engine decompilation unit.
#include <emmintrin.h>
#include <intrin.h>
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <xmmintrin.h>
#include <string.h>
#include <malloc.h>
#include <cstring>
#include <cstddef>

// --- Merged from agq4_zipline_end_spawn.cpp ---
namespace src_m0 {
// Zipline endpoint entity spawn and zipline link binding.

namespace
{
struct Entity
{
    void* methods;
    u32 handle;
};

struct EntityEntry
{
    Entity* entity;
    u32 serial;
    byte pad[36];
};

struct Globals
{
    byte pad[0x78];
    short* flags;
};
}

extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" Globals* g_Globals_14D4EC368;
extern "C" byte* g_EntityLinks_14D4ECEF8;
extern "C" void BaseSpawn_140CFA810(byte*);
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" void UpdateBounds_140B75090(byte*);
extern "C" void UpdateCollision_140B74D70(byte*);

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[_mm_cvtsi128_si64(_mm_cvtsi64_si128(handle & 65535))];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}

static FORCEINLINE u32& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<u32*>(self + offset);
}

// @decomp va=0x140fd15b0 symbol=ZiplineEndSpawn_140FD15B0 status=cleaned name=CZiplineEnd::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ZiplineEndSpawn_140FD15B0(byte* self)
{
    BaseSpawn_140CFA810(self);
    SetFlags_140B72A90(self + 0x328, Field(self, 0x350) | 0x4000);
    UpdateBounds_140B75090(self + 0x328);
    UpdateCollision_140B74D70(self + 0x328);
    u32 link = Field(self, 0xac4);
    while (link != 0x3fff)
    {
        size_t slot = byte(link);
        size_t group = link >> 8;
        byte* page = reinterpret_cast<byte*>(Resolve(Field(g_EntityLinks_14D4ECEF8, 0xb80 + group * 4)));
        if (page)
        {
            Entity* entity = Resolve(Field(page, 0xf14 + slot * 4));
            using IsZipline = bool (*)(Entity*);
            if (entity && static_cast<IsZipline*>(entity->methods)[0x310 / 8](entity))
            {
                if (Resolve(Field(self, 0xb18)) != entity)
                {
                    MarkChanged(self);
                    Field(self, 0xb18) = entity->handle;
                }
                return;
            }
        }
        byte* next = reinterpret_cast<byte*>(Resolve(Field(g_EntityLinks_14D4ECEF8, 0xb80 + group * 4)));
        if (!next)
            return;
        link = Field(next, 0xb14 + _mm_cvtsi128_si64(_mm_cvtsi64_si128(slot)) * 4);
    }
}
} // namespace src_m0

// --- Merged from fw5_player_settings_apply_client.cpp ---
namespace src_m1 {
// Client player settings modifier applier: reapplies base settings, executes mod ops, and resolves model/spring/RUI assets.

namespace
{
struct PlayerSettingsMod
{
    u8 m_nBit;       // +0x00
    u8 m_pad01;      // +0x01
    u16 m_nOp;       // +0x02
    u32 m_nOffset;   // +0x04
    union
    {
        u32 m_uVal;
        int m_iVal;
        float m_flVal;
        u8 m_bVal;
    };               // +0x08
};

struct PlayerSettingsAsset
{
    u8 pad_00[0x20];
    u32 m_bNoAssets; // +0x20
};

struct PlayerSettingsDef
{
    PlayerSettingsAsset* m_pAsset; // +0x00
    const void* m_pDefaults;       // +0x08
    const char* m_pszName;         // +0x10
    const char* m_pStringTable;    // +0x18
    u8 pad_20[0x10];
    PlayerSettingsMod* m_pMods;    // +0x30
    u32 m_nStructSize;             // +0x38
    u32 m_bForceBit0InMode3;       // +0x3C
    u8 pad_40[0x04];
    u32 m_nModCount;               // +0x44
};

struct PlayerSettingsInstance
{
    u8* m_pData;                   // +0x00
    PlayerSettingsDef* m_pDef;     // +0x08
    u64 m_nActiveMods;             // +0x10
};

struct CGlobalVars
{
    u8 pad_00[0x3C];
    int m_nGameMode;               // +0x3C
};

struct ResolvedAssets
{
    int m_nModel0;
    int m_nModel1;
    int m_nModel2;
    int m_nModel3;
    int m_nSpring;
    u32 pad_14;
    void* m_pRUIAsset;
};
} // namespace

extern "C" void sub_14119E100(void* dst, const void* src, u32 size);
extern "C" int sub_1405B9410(const char* name);
extern "C" int sub_1408DFDB0(const char* name);
extern "C" void sub_140464C60(const char* fmt, ...);
extern "C" void* sub_1405B9C50(const char* name);

extern "C" CGlobalVars* g_Global_14171F448;
extern "C" int g_Global_142388320;
extern "C" u32 g_Global_142387BD0;
extern "C" u32 g_Global_142386E88;
extern "C" u32 g_Global_142387438;
extern "C" u32 g_Global_142387708;
extern "C" u32 g_Global_142387858;
extern "C" u32 g_Global_142386AB8;

static FORCEINLINE int ResolveModelClient(const char* name)
{
    if (*name != '\0')
        return sub_1405B9410(name);
    return -1;
}

static FORCEINLINE void* ResolveRUIAsset(const char* name)
{
    if (*name != '\0')
        return sub_1405B9C50(name);
    return nullptr;
}

// @decomp va=0x1409eeec0 symbol=Func_1409EEEC0 status=cleaned name=sub_1409eeec0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_1409EEEC0(PlayerSettingsInstance* inst, u64 modMask, bool bForce)
{
    if (modMask == inst->m_nActiveMods && !bForce)
        return;

    PlayerSettingsDef* def = inst->m_pDef;
    u8* data = inst->m_pData;
    PlayerSettingsAsset* asset = def->m_pAsset;

    sub_14119E100(data, def->m_pDefaults, def->m_nStructSize);

    if (def->m_bForceBit0InMode3 && g_Global_14171F448->m_nGameMode == 3)
        modMask |= 1ULL;

    if (modMask != 0)
    {
        for (u32 i = 0; i < def->m_nModCount; ++i)
        {
            const PlayerSettingsMod& mod = def->m_pMods[i];
            if ((modMask & (1ULL << mod.m_nBit)) == 0)
                continue;

            switch (mod.m_nOp)
            {
            case 0:
                *reinterpret_cast<int*>(data + mod.m_nOffset) += mod.m_iVal;
                break;
            case 1:
                *reinterpret_cast<int*>(data + mod.m_nOffset) *= mod.m_iVal;
                break;
            case 2:
                *reinterpret_cast<float*>(data + mod.m_nOffset) += mod.m_flVal;
                break;
            case 3:
                *reinterpret_cast<float*>(data + mod.m_nOffset) *= mod.m_flVal;
                break;
            case 4:
                *reinterpret_cast<u8*>(data + mod.m_nOffset) = mod.m_bVal;
                break;
            case 5:
                *reinterpret_cast<u32*>(data + mod.m_nOffset) = mod.m_uVal;
                break;
            case 6:
                *reinterpret_cast<const char**>(data + mod.m_nOffset) = inst->m_pDef->m_pStringTable + mod.m_iVal;
                break;
            default:
                break;
            }
        }
    }

    inst->m_nActiveMods = modMask;
    if (asset->m_bNoAssets != 0)
        return;

    ResolvedAssets* resolved = reinterpret_cast<ResolvedAssets*>(inst->m_pData + g_Global_142388320);

    resolved->m_nModel0 = ResolveModelClient(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142387BD0));
    resolved->m_nModel1 = ResolveModelClient(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142386E88));
    resolved->m_nModel2 = ResolveModelClient(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142387438));
    resolved->m_nModel3 = ResolveModelClient(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142387708));

    resolved->m_nSpring = -1;
    const char* springName = *reinterpret_cast<const char**>(inst->m_pData + g_Global_142387858);
    if (*springName != '\0')
    {
        int springIdx = sub_1408DFDB0(springName);
        resolved->m_nSpring = springIdx;
        if (springIdx == -1)
        {
            sub_140464C60(
                "Spring named \"%s\" (from player settings \"%s\") not found",
                *reinterpret_cast<const char**>(inst->m_pData + g_Global_142387858),
                inst->m_pDef->m_pszName);
        }
    }

    resolved->m_pRUIAsset = ResolveRUIAsset(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142386AB8));
}
} // namespace src_m1

// --- Merged from fw5_player_settings_apply_server.cpp ---
namespace src_m2 {
// Server player settings modifier applier: reapplies base settings, executes mod ops, and resolves model/spring/RUI assets.

namespace
{
struct PlayerSettingsMod
{
    u8 m_nBit;       // +0x00
    u8 m_pad01;      // +0x01
    u16 m_nOp;       // +0x02
    u32 m_nOffset;   // +0x04
    union
    {
        u32 m_uVal;
        int m_iVal;
        float m_flVal;
        u8 m_bVal;
    };               // +0x08
};

struct PlayerSettingsAsset
{
    u8 pad_00[0x20];
    u32 m_bNoAssets; // +0x20
};

struct PlayerSettingsDef
{
    PlayerSettingsAsset* m_pAsset; // +0x00
    const void* m_pDefaults;       // +0x08
    const char* m_pszName;         // +0x10
    const char* m_pStringTable;    // +0x18
    u8 pad_20[0x10];
    PlayerSettingsMod* m_pMods;    // +0x30
    u32 m_nStructSize;             // +0x38
    u32 m_bForceBit0InMode3;       // +0x3C
    u8 pad_40[0x04];
    u32 m_nModCount;               // +0x44
};

struct PlayerSettingsInstance
{
    u8* m_pData;                   // +0x00
    PlayerSettingsDef* m_pDef;     // +0x08
    u64 m_nActiveMods;             // +0x10
};

struct CGlobalVars
{
    u8 pad_00[0x3C];
    int m_nGameMode;               // +0x3C
};

struct IModelInfo
{
    struct VTable
    {
        void* pad0[0x40 / 8];
        int (*GetModelIndex)(IModelInfo*, bool flags, const char* name, int unk, void* unkPtr);
    }* vtable;
};

struct ResolvedAssets
{
    int m_nModel0;
    int m_nModel1;
    int m_nModel2;
    int m_nModel3;
    int m_nSpring;
    u32 pad_14;
    void* m_pRUIAsset;
};
} // namespace

extern "C" void sub_14119E100(void* dst, const void* src, u32 size);
extern "C" int sub_1408DFDB0(const char* name);
extern "C" void sub_140464C60(const char* fmt, ...);
extern "C" void* sub_1405B9C50(const char* name);

extern "C" CGlobalVars* g_Global_14D4EC368;
extern "C" IModelInfo* g_Global_14D4EC398;
extern "C" int g_Global_142388320;
extern "C" u32 g_Global_142387BD0;
extern "C" u32 g_Global_142386E88;
extern "C" u32 g_Global_142387438;
extern "C" u32 g_Global_142387708;
extern "C" u32 g_Global_142387858;
extern "C" u32 g_Global_142386AB8;

static FORCEINLINE int ResolveModelServer(const char* name)
{
    if (*name != '\0')
        return g_Global_14D4EC398->vtable->GetModelIndex(g_Global_14D4EC398, true, name, -1, nullptr);
    return -1;
}

static FORCEINLINE void* ResolveRUIAsset(const char* name)
{
    if (*name != '\0')
        return sub_1405B9C50(name);
    return nullptr;
}

// @decomp va=0x140fb36d0 symbol=Func_140FB36D0 status=cleaned name=sub_140fb36d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_140FB36D0(PlayerSettingsInstance* inst, u64 modMask, bool bForce)
{
    if (modMask == inst->m_nActiveMods && !bForce)
        return;

    PlayerSettingsDef* def = inst->m_pDef;
    u8* data = inst->m_pData;
    PlayerSettingsAsset* asset = def->m_pAsset;

    sub_14119E100(data, def->m_pDefaults, def->m_nStructSize);

    if (def->m_bForceBit0InMode3 && g_Global_14D4EC368->m_nGameMode == 3)
        modMask |= 1ULL;

    if (modMask != 0)
    {
        for (u32 i = 0; i < def->m_nModCount; ++i)
        {
            const PlayerSettingsMod& mod = def->m_pMods[i];
            if ((modMask & (1ULL << mod.m_nBit)) == 0)
                continue;

            switch (mod.m_nOp)
            {
            case 0:
                *reinterpret_cast<int*>(data + mod.m_nOffset) += mod.m_iVal;
                break;
            case 1:
                *reinterpret_cast<int*>(data + mod.m_nOffset) *= mod.m_iVal;
                break;
            case 2:
                *reinterpret_cast<float*>(data + mod.m_nOffset) += mod.m_flVal;
                break;
            case 3:
                *reinterpret_cast<float*>(data + mod.m_nOffset) *= mod.m_flVal;
                break;
            case 4:
                *reinterpret_cast<u8*>(data + mod.m_nOffset) = mod.m_bVal;
                break;
            case 5:
                *reinterpret_cast<u32*>(data + mod.m_nOffset) = mod.m_uVal;
                break;
            case 6:
                *reinterpret_cast<const char**>(data + mod.m_nOffset) = inst->m_pDef->m_pStringTable + mod.m_iVal;
                break;
            default:
                break;
            }
        }
    }

    inst->m_nActiveMods = modMask;
    if (asset->m_bNoAssets != 0)
        return;

    ResolvedAssets* resolved = reinterpret_cast<ResolvedAssets*>(inst->m_pData + g_Global_142388320);

    resolved->m_nModel0 = ResolveModelServer(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142387BD0));
    resolved->m_nModel1 = ResolveModelServer(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142386E88));
    resolved->m_nModel2 = ResolveModelServer(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142387438));
    resolved->m_nModel3 = ResolveModelServer(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142387708));

    resolved->m_nSpring = -1;
    const char* springName = *reinterpret_cast<const char**>(inst->m_pData + g_Global_142387858);
    if (*springName != '\0')
    {
        int springIdx = sub_1408DFDB0(springName);
        resolved->m_nSpring = springIdx;
        if (springIdx == -1)
        {
            sub_140464C60(
                "Spring named \"%s\" (from player settings \"%s\") not found",
                *reinterpret_cast<const char**>(inst->m_pData + g_Global_142387858),
                inst->m_pDef->m_pszName);
        }
    }

    resolved->m_pRUIAsset = ResolveRUIAsset(*reinterpret_cast<const char**>(inst->m_pData + g_Global_142386AB8));
}
} // namespace src_m2

// --- Merged from fw5_script_set_weapon_mods.cpp ---
namespace src_m3 {
// Script binding: sets active weapon mods from a Squirrel array of mod names.

namespace
{
struct CGlobalVars
{
    u8 pad_00[0x78];
    u8* m_pEdicts;
};

struct CEntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    CEntInfo* m_pPrev;
    CEntInfo* m_pNext;
    u8 pad[0x10];
};

struct SQObject
{
    u8 pad_00[0x10];
    u32 m_type;
};

struct HSQUIRRELVM_Fake
{
    u8 pad_00[0x58];
    SQObject* m_pStackArg; // +0x58 (index 0xB)
};

struct ModBitfield
{
    u32 m_bits;
    u8 pad_04[0x14];
};

struct CWeapon
{
    u8 pad_00[0x58];
    short m_nEdictIndex;  // +0x58
    u8 pad_5A[0x1196];
    u32 m_hOwner;         // +0x11F0 (0x47c * 4)
    u8 pad_11F4[0x380];
    u32 m_nBaseMods;      // +0x1574 (0x55d * 4)
    u32 m_nActiveMods;    // +0x1578 (0x55e * 4)
    u32 m_nCombinedMods;  // +0x157C (0x55f * 4)
    u8 pad_1580[0x28];
    void* m_pWeaponInfo;  // +0x15A8 (0x56a * 4)
    char m_szName[0x230]; // +0x15B0 (0x56c * 4)
    u8 m_extra17E0[1];    // +0x17E0 (0x5f8 * 4)
};
} // namespace

extern "C" CGlobalVars* g_Global_14D4EC368;
extern "C" CEntInfo g_Global_14241F1A8[];

extern "C" void sub_1408DDB70(const char* fmt, ...);
extern "C" bool sub_140C77A30(HSQUIRRELVM_Fake* vm, int idx, void* weaponInfo, u32* out);
extern "C" bool sub_14101B6B0(CWeapon* w);
extern "C" void sub_14101B780(CWeapon* w);
extern "C" void sub_14101E1E0(CWeapon* w);
extern "C" void sub_140B69A90(int zero, CWeapon* w, void* weaponInfo, void* extra);

static FORCEINLINE void MarkDirty(CWeapon* w)
{
    if (w->m_nEdictIndex != -1)
    {
        short* pFlags = reinterpret_cast<short*>(g_Global_14D4EC368->m_pEdicts + 0x40) + w->m_nEdictIndex;
        _InterlockedOr16(pFlags, 0x200);
    }
}

static FORCEINLINE u8* LookupEnt(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    const CEntInfo* info = &g_Global_14241F1A8[handle & 0xFFFF];
    if (info->m_SerialNumber != static_cast<int>(handle >> 16))
        return nullptr;
    return info->m_pEntity;
}

// @decomp va=0x1410204b0 symbol=Func_1410204B0 status=cleaned name=sub_1410204b0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Func_1410204B0(CWeapon* self, HSQUIRRELVM_Fake* vm)
{
    if (vm->m_pStackArg->m_type != 0x8000040u)
    {
        sub_1408DDB70("Argument must be array of mod names.");
        return 0;
    }

    u32 mods;
    if (!sub_140C77A30(vm, 2, self->m_pWeaponInfo, &mods))
    {
        sub_1408DDB70("Error calculating bitfield for mods on weapon '%s'. See console log for details.", self->m_szName);
        return 0;
    }

    u32 combined = self->m_nBaseMods | mods;
    if (self->m_nCombinedMods != combined)
    {
        MarkDirty(self);
        self->m_nCombinedMods = combined;
    }
    u32 mods2 = mods;

    if (!sub_14101B6B0(self))
    {
        sub_1408DDB70("Error setting mods on weapon '%s'. See console log for details.", self->m_szName);
        return 0;
    }

    if (self->m_nActiveMods != mods2)
    {
        if (self->m_nEdictIndex != -1)
        {
            short* pFlags = reinterpret_cast<short*>(g_Global_14D4EC368->m_pEdicts + 0x40) + self->m_nEdictIndex;
            _InterlockedOr16(pFlags, 0x200);
            mods2 = mods;
        }
        self->m_nActiveMods = mods2;
    }

    sub_14101B780(self);

    if (static_cast<u32>(self->m_hOwner) == 0xFFFFFFFFu
        || g_Global_14241F1A8[static_cast<u16>(self->m_hOwner)].m_SerialNumber != static_cast<int>(static_cast<u32>(self->m_hOwner) >> 16)
        || g_Global_14241F1A8[static_cast<u16>(self->m_hOwner)].m_pEntity == nullptr)
    {
        sub_14101B6B0(self);
        sub_14101E1E0(self);
        sub_140B69A90(0, self, self->m_pWeaponInfo, self->m_extra17E0);
    }

    return 0;
}
} // namespace src_m3

// --- Merged from fw5_server_player_movement_dispatch.cpp ---
namespace src_m4 {
// Dispatches server movement simulation step for a player and resets cached move delta globals.

namespace
{
struct CMoveData
{
    u8 pad_00[0x44];
    int m_n44;           // +0x44
    u8 m_b48;            // +0x48
    u8 pad_49[0x02];
    u8 m_b4B;            // +0x4B
};

struct CBaseEntity
{
    struct VTable
    {
        void* pad0[0x230 / 8];
        bool (*HasSpecialState)(CBaseEntity*);
        void* pad1[(0x2E8 - 0x238) / 8];
        bool (*IsPlayer)(CBaseEntity*);
    }* vtable;
    u8 pad_08[0x59C4];
    float m_flInterval;  // +0x59CC
    u8 pad_59D0[0xDF0];
    u32 m_nZero67C0;     // +0x67C0
};

struct CGlobalVars
{
    u8 pad_00[0x30];
    float m_flFrameTime;
};
} // namespace

extern "C" float g_Global_1427C4E84;
extern "C" float g_Global_1427C4E88;
extern "C" float g_Global_1427C4E8C;
extern "C" float g_Global_1427C4ED0;
extern "C" float g_Global_1427C4ED4;
extern "C" float g_Global_1427C4ED8;
extern "C" CGlobalVars* g_Global_14D4EC368;

extern "C" void sub_140F9A670(CMoveData* md, CBaseEntity* ent);
extern "C" void sub_140F9B090(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, CBaseEntity* player, float dt);
extern "C" void sub_140F9BCC0(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, CBaseEntity* player, float dt, u64 a7);
extern "C" void sub_140F9CF50(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, CBaseEntity* player, float dt, u64 a7);

// @decomp va=0x140f9dcf0 symbol=Func_140F9DCF0 status=cleaned name=sub_140f9dcf0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Func_140F9DCF0(CMoveData* md, void* a2, CBaseEntity* ent, u64 a4, u64 a5, u64 a6)
{
    (void)a5;
    sub_140F9A670(md, ent);

    CBaseEntity* player = (ent && ent->vtable->IsPlayer(ent)) ? ent : nullptr;
    float dt = g_Global_14D4EC368->m_flFrameTime;
    if (ent->vtable->HasSpecialState(ent))
    {
        CBaseEntity* target = ent->vtable->HasSpecialState(ent) ? ent : nullptr;
        dt = target->m_flInterval;
    }

    if (md->m_b48)
        sub_140F9B090(md, a2, ent, a4, player, dt);

    if (md->m_b4B || md->m_n44 > 3)
        sub_140F9BCC0(md, a2, ent, a4, player, dt, a6);
    else if (!md->m_b48)
        sub_140F9CF50(md, a2, ent, a4, player, dt, a6);

    if (player)
    {
        float x = g_Global_1427C4ED0;
        float y = g_Global_1427C4ED4;
        g_Global_1427C4E84 = x;
        float z = g_Global_1427C4ED8;
        g_Global_1427C4E8C = z;
        g_Global_1427C4E88 = y;
        player->m_nZero67C0 = 0;
    }

    return md->m_n44 > 0;
}
} // namespace src_m4

// --- Merged from zq2s_grapple_animation.cpp ---
namespace src_m5 {
namespace
{
struct Player
{
    struct Table
    {
        void* pad[93];
        bool (*IsPlayer)(Player*);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad1[0x633c - 0x5a];
    unsigned proxy;
    byte pad2[0x6780 - 0x6340];
    bool attached;
    byte pad3[0x67b8 - 0x6781];
    bool active;
    byte pad4[0x6914 - 0x67b9];
    int animation;
    bool playing;
    int sequence, nextSequence;
};
struct Proxy
{
    byte pad[0x58];
    short index;
    byte pad1[0xfc - 0x5a];
    bool enabled;
    byte pad2[0x4c4 - 0xfd];
    int flags;
    byte pad3[0xb60 - 0x4c8];
    byte layers[0xdc0 - 0xb60];
    bool animated;
};
struct EntityInfo
{
    Proxy* entity;
    unsigned serial;
    byte pad[36];
};
struct Globals
{
    byte pad[0x78];
    short* flags;
};
extern "C" EntityInfo g_Entities_14241F1A8[];
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void ResetAnimation_140B468C0(Proxy*);
extern "C" void ResetLayers_140C2F740(void*);
extern "C" void* GetModel_140B38A40(Proxy*);
extern "C" int FindGroup_140B4F470(Proxy*, const char*);
extern "C" void SetGroup_140B4F520(Proxy*, int, int);
extern "C" void Update_140BF5750(Player*);
extern "C" void Restore_140BF7F30(Player*);

static FORCEINLINE void Dirty(short index)
{
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + 32 + index, 0x200);
}
static FORCEINLINE Proxy* Resolve(const unsigned& handle)
{
    unsigned copy;
    copy = _mm_cvtsi128_si32(_mm_cvtsi32_si128(handle));
    if (copy == 0xffffffff)
        return nullptr;
    unsigned index = u16(handle);
    auto& info = g_Entities_14241F1A8[index];
    return info.serial == handle >> 16 ? info.entity : nullptr;
}
}

// @decomp va=0x140f9cd60 symbol=StopGrappleAnimation_140F9CD60 status=cleaned name=StopGrappleAnimation subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void StopGrappleAnimation_140F9CD60(Player* player)
{
    if (player->animation != 5)
        return;
    Dirty(player->index);
    player->animation = 0;
    _ReadWriteBarrier();

    Proxy* proxy = Resolve(player->proxy);
    if (proxy->animated)
        ResetAnimation_140B468C0(proxy);
    if (proxy->enabled)
    {
        Dirty(proxy->index);
        proxy->enabled = false;
    }
    if (proxy->flags)
    {
        Dirty(proxy->index);
        proxy->flags = 0;
    }
    ResetLayers_140C2F740(proxy->layers);
    if (GetModel_140B38A40(proxy))
    {
        int normal = FindGroup_140B4F470(proxy, "glove_default");
        if (normal >= 0)
        {
            int animated = FindGroup_140B4F470(proxy, "glove_animated");
            if (animated >= 0)
            {
                SetGroup_140B4F520(proxy, normal, 1);
                SetGroup_140B4F520(proxy, animated, 0);
            }
        }
    }
    Update_140BF5750(player);
    if (player->active && player->playing)
        Restore_140BF7F30(player);
    Dirty(player->index);
    player->sequence = -1;
    _ReadWriteBarrier();
    Dirty(player->index);
    player->nextSequence = -1;
}
} // namespace src_m5

// --- Merged from zq2s_indexed_pointer.cpp ---
namespace src_m6 {
namespace
{
using Tree = UtlTree::CUtlRBTree<u16, 48>;

struct Allocator
{
    void (**vtable)(Allocator*, void*);
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void Tree_Unlink_140A24F60(Tree*, u16);

struct Storage
{
    void** data;
    s64 capacity;
    s64 growth;

    FORCEINLINE void Purge()
    {
        if (growth >= 0)
        {
            void** old = data;
            if (old)
            {
                Allocator* allocator = g_MemAlloc_14D40B538;
                if (!allocator)
                {
                    allocator = CreateGlobalMemAlloc_140462930();
                    old = data;
                    g_MemAlloc_14D40B538 = allocator;
                }
                allocator->vtable[5](allocator, old);
                data = nullptr;
            }
            capacity = 0;
        }
    }
};
struct PointerArray
{
    Storage storage;
    s32 size;

    FORCEINLINE void Erase(void* pointer)
    {
        s32 index = 0;
        for (; index < size; ++index)
        {
            if (storage.data[index] == pointer)
                goto found;
        }
        return;

    found:
        if (index != -1 && size > 0)
        {
            if (index != size - 1)
                storage.data[index] = storage.data[size - 1];
            --size;
        }
    }
};
struct Record
{
    u16 left, right, parent, tag;
    Storage key;
    s64 keyLength;
    PointerArray* values;
};
struct Table
{
    byte prefix[0x3d8];
    Tree keys;

    FORCEINLINE Record& At(u16 index)
    {
        return reinterpret_cast<Record*>(keys.m_pElements)[index];
    }
};
}

// @decomp va=0x140a248c0 symbol=EraseIndexedPointer_140A248C0 status=cleaned name=ScriptMenu::vfunc_237 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EraseIndexedPointer_140A248C0(Table* table, u16 index, void* value)
{
    table->At(index).values->Erase(value);
    PointerArray* values = table->At(index).values;
    if (table->At(index).values->size != 0)
        return;

    if (values)
    {
        values->size = 0;
        values->storage.Purge();
        values->storage.Purge();
        SizedDelete_14117FCF0(values, sizeof(PointerArray));
    }

    Tree* tree = &table->keys;
    if (index == 0xffffu)
        return;

    Tree_Unlink_140A24F60(tree, index);
    Record& record = reinterpret_cast<Record*>(tree->m_pElements)[index];
    record.keyLength = 0;
    record.key.Purge();
    reinterpret_cast<Record*>(tree->m_pElements)[index].left = index;
    reinterpret_cast<Record*>(tree->m_pElements)[index].right = tree->m_FirstFree;
    --reinterpret_cast<u16*>(&tree->m_Root)[1];
    tree->m_FirstFree = index;
}
} // namespace src_m6

// --- Merged from zq2s_particle_effect.cpp ---
namespace src_m7 {
namespace
{
struct Weapon
{
    void* methods;
    unsigned handle;
    byte pad[44];
    int index;
    byte pad2[0x2aa0 - 0x3c];
    u64 effect;
};
struct EffectData
{
    __m128 origin;
    __m128 start;
    __m128 normal;
    int flags, reserved;
    u64 effect;
    int id, reserved2;
    u64 user;
    unsigned handle;
    int surface;
    float scale;
    int magnitude, radius;
    int worldIndex, viewIndex;
    bool custom;
    int attachMode;
    int owner, attachment;
    int worldSystem, viewSystem;
    int color;
    bool useColor;
    int hitbox;
    byte pad[12];
    bool persistent;
    byte tail[8];

    FORCEINLINE EffectData()
    {
        user = 0;
        origin = _mm_castsi128_ps(_mm_setzero_si128());
        custom = false;
        magnitude = radius = 0;
        normal = origin;
        scale = 1.0f;
        start = _mm_castpd_ps(_mm_setzero_pd());
        surface = -1;
        color = 0;
        useColor = false;
        owner = 0;
        attachment = 1;
        hitbox = -1;
    }
};
extern "C" const char* WeaponName_140A263C0(Weapon*);
extern "C" const char* ModelName_1407DBD40(Weapon*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" bool g_Predicting_1423312E8;
extern "C" bool g_FirstTime_1423312F8;
extern "C" int ParticleIndex_1405B94D0(const char*);
extern "C" bool Dispatch_140A00110(EffectData*);
}

// @decomp va=0x140a00b50 symbol=PlayWeaponParticleEffectOnIdx_140A00B50 status=cleaned name=PlayWeaponParticleEffectOnIdx subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PlayWeaponParticleEffectOnIdx_140A00B50(Weapon* weapon, const char* view,
    const char* world, int viewIndex, int worldIndex, int attachment, bool alternate, bool persistent, int id)
{
    bool hasView = view && *view;
    bool hasWorld = world && *world;
    if (!hasView && !hasWorld)
    {
        const int weaponIndex = weapon->index;
        Warning_1408DDB70("%s - No viewmodel or world effect names given, weapon #%d '%s'.\n",
            "PlayWeaponParticleEffectOnIdx", weaponIndex, WeaponName_140A263C0(weapon));
        return false;
    }
    if (hasWorld && worldIndex == -1)
    {
        Warning_1408DDB70("PlayWeaponParticleEffect: Model '%s' doesn't have attachment '%d'.\n", ModelName_1407DBD40(weapon), worldIndex);
        return false;
    }
    if (g_Predicting_1423312E8 && !g_FirstTime_1423312F8)
        return false;

    int viewSystem = 0;
    int worldSystem = 0;
    if (hasView)
    {
        viewSystem = ParticleIndex_1405B94D0(view);
        if (!viewSystem)
            Warning_1408DDB70("PlayWeaponParticleEffect: Unable to find particle system '%s'. It may need to be precached.\n", view);
    }
    if (hasWorld)
    {
        worldSystem = ParticleIndex_1405B94D0(world);
        if (!worldSystem)
            Warning_1408DDB70("PlayWeaponParticleEffect: Unable to find particle system '%s'. It may need to be precached.\n", world);
    }
    if (!viewSystem && !worldSystem)
        return false;

    EffectData data;
    data.effect = weapon->effect;
    data.id = id;
    data.handle = weapon->handle;
    data.worldSystem = worldSystem;
    data.viewSystem = viewSystem;
    data.viewIndex = viewIndex;
    data.worldIndex = worldIndex;
    data.persistent = persistent;
    data.attachMode = 7;
    if (attachment != -1)
    {
        data.owner = weapon->index;
        data.attachment = attachment;
    }
    data.flags = 1;
    if (alternate)
        data.flags |= 8;
    return Dispatch_140A00110(&data);
}
} // namespace src_m7

// --- Merged from zq2s_sentry_turret.cpp ---
namespace src_m8 {
// Initialize the sentry turret outputs, replicated state and collision type.

namespace SentryTurret
{
struct NetworkState
{
    byte pad[0x78];
    short* flags;
};

extern "C" NetworkState* g_State_14D4EC368;
extern "C" void InitNPC_140EB7120(byte*);
extern "C" void SetCollisionType_140B72690(byte*, int);
extern "C" void* g_Vtable_1415B1D10[];
extern "C" void* g_Vtable_1415B1C90[];
extern "C" void* g_Vtable_1415B1CC0[];
extern "C" void* g_Vtable_1414DA970[];
extern "C" float g_Vector_167215060[3];

struct EntityOutput
{
    void* methods;
    volatile int flags;
    byte pad[12];
    volatile int handle;
    volatile int count;
    void* actions;
};

static FORCEINLINE void InitOutput(byte* entry)
{
    auto& output = *reinterpret_cast<EntityOutput*>(entry);
    output.flags = 0;
    output.handle = -1;
    output.count = 0;
    output.methods = g_Vtable_1414DA970;
}

static FORCEINLINE void SetNetInt(byte* self, int offset, int value)
{
    int& field = *reinterpret_cast<int*>(self + offset);
    if (field != value)
    {
        short index = *reinterpret_cast<short*>(self + 0x58);
        if (index != -1)
            _InterlockedOr16(g_State_14D4EC368->flags + 32 + index, 0x200);
        field = value;
    }
}

// @decomp va=0x14103a250 symbol=InitSentryTurret_14103A250 status=cleaned name=InitSentryTurret subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte* InitSentryTurret_14103A250(byte* self)
{
    InitNPC_140EB7120(self);
    *reinterpret_cast<void**>(self) = g_Vtable_1415B1D10;
    *reinterpret_cast<void**>(self + 0x5960) = g_Vtable_1415B1C90;
    *reinterpret_cast<void**>(self + 0x5968) = g_Vtable_1415B1CC0;
    *reinterpret_cast<volatile int*>(self + 0x6664) = -1;

    InitOutput(self + 0x66a8);
    InitOutput(self + 0x66d0);
    InitOutput(self + 0x66f8);
    *reinterpret_cast<int*>(self + 0x6668) = 0;
    self[0x666c] = 0;

    float* position = reinterpret_cast<float*>(self + 0x6678);
    position[0] = g_Vector_167215060[0];
    position[1] = g_Vector_167215060[1];
    position[2] = g_Vector_167215060[2];
    *reinterpret_cast<u64*>(self + 0x6684) = 0;
    *reinterpret_cast<u64*>(self + 0x668c) = 0;
    *reinterpret_cast<u64*>(self + 0x6694) = 0;

    SetNetInt(self, 0x6658, 0);
    SetNetInt(self, 0x665c, 0);
    *reinterpret_cast<float*>(self + 0x6720) = 180.f;
    SetNetInt(self, 0x6654, 1);
    SetCollisionType_140B72690(self + 0x328, 6);
    return self;
}
}
} // namespace src_m8

// --- Merged from zq2s_settings_field_finders.cpp ---
namespace src_m9 {
// Register settings field finders and check that their assets are loaded.

namespace SettingsFieldFinder
{
struct Finder { const char* name; };
struct FinderList
{
    Finder** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" FinderList g_Finders_165E4A5F0;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(FinderList& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<Finder**>(Memory()->Realloc(list.entries, list.capacity * sizeof(Finder*)));
    else
    {
        size_t bytes = list.capacity * sizeof(Finder*);
        list.entries = static_cast<Finder**>(Memory()->Alloc(bytes));
    }
}

static FORCEINLINE void Append(FinderList& list, Finder* finder)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = finder;
}

struct Slot
{
    u64 key;
    u64 reserved;
    void* asset;
    u64 pad;
};
struct Registry
{
    byte pad[0x1000];
    Slot entries[0x40000];
};
struct Record
{
    void* owner;
    Finder* finder;
    byte pad[0x18];
};
extern "C" Registry g_Registry_16723FB30;
extern "C" Record g_Records_14D4ED1F0[64];
extern "C" byte g_Lock_165E4A5C8[];
extern "C" void (*Lock_1412969C0)(void*);
extern "C" void (*Unlock_1412969B0)(void*);
extern "C" u64 HashAligned_14046CD60(const char*);
extern "C" u64 HashUnaligned_14046CD70(const char*);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE void* FindAsset(const char* name)
{
    auto hash = (size_t(name) & 3) ? HashUnaligned_14046CD70 : HashAligned_14046CD60;
    u64 key = hash(name);
    if (!key)
        return nullptr;
    u32 index = u32(key) & 0x3ffff;
    // Keep a separate cursor for linear probing after the initial lookup.
    u32 pos;
    _addcarry_u32(0, index, 0, &pos);
    u64 current = g_Registry_16723FB30.entries[index].key;
    index = pos;
    while (current != key)
    {
        if (!current)
            return nullptr;
        _addcarry_u32(0, index, 1, &index);
        index &= 0x3ffff;
        current = g_Registry_16723FB30.entries[index].key;
    }
    return g_Registry_16723FB30.entries[index].asset;
}

// @decomp va=0x140fb2f10 symbol=RegisterFinders_140FB2F10 status=cleaned name=RegisterFinders subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void RegisterFinders_140FB2F10()
{
    Lock_1412969C0(g_Lock_165E4A5C8);
    Record* next = g_Records_14D4ED1F0;
    for (size_t n = 0; n < 64; ++n, ++next)
    {
        Record& record = *next;
        if (!record.owner)
            continue;
        Append(g_Finders_165E4A5F0, record.finder);
        if (!FindAsset(record.finder->name))
            Error_140464C60("Failed to load \"%s\" (requested by a SettingsFieldFinder)", record.finder->name);
    }
    Unlock_1412969B0(g_Lock_165E4A5C8);
}
}
} // namespace src_m9

// --- Merged from zq2s_slot_storage.cpp ---
namespace src_m10 {
namespace
{
struct Slot
{
    u64 marker;
    void* next;
    s32 previousFree;
    s32 first;
    s32 last;
    s32 used;
    s32 reserved;
    bool active;
};

struct SlotStorage
{
    s32 width;
    s32 capacity;
    void* data;
    u64 dataSize;
    Slot* volatile slots;
    s32 first;
    s32 lastFree;
    void* extra;
    s32 extraCount;
    u64 reservedSize;
    s32 count;
    s32 freeCount;
    s32 used;
    s32 stride;
    void* allocation;
};

static FORCEINLINE Slot* Slots(SlotStorage* storage)
{
    u64 result;
    _addcarry_u64(0, u64(storage->slots), 0, &result);
    return reinterpret_cast<Slot*>(result);
}

struct Allocator
{
    struct Table
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

static Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE void* Allocate(size_t size)
{
    if (!g_allocator_14D40B538)
        g_allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_allocator_14D40B538->methods->Allocate(g_allocator_14D40B538, size);
}
}

extern "C" void ResetSlotStorage_140F79C40(SlotStorage*);

// @decomp va=0x140aa2cd0 symbol=InitializeSlotStorage_140AA2CD0 status=cleaned name=InitializeSlotStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeSlotStorage_140AA2CD0(SlotStorage* storage)
{
    void* allocation = Allocate(0x6008);
    storage->allocation = allocation;
    ResetSlotStorage_140F79C40(storage);
    storage->capacity = 5;

    auto* slots = static_cast<Slot*>(Allocate(0xc8));
    storage->data = allocation;
    storage->slots = slots;
    storage->dataSize = 0x6008;
    storage->width = 4;

    slots->marker = ~0ull;
    storage->slots[0].next = nullptr;
    storage->slots[0].previousFree = -1;
    storage->slots[0].first = -1;
    storage->slots[0].last = 0;
    storage->slots[0].used = 0;
    storage->slots[0].reserved = 0;
    storage->slots[0].active = false;
    storage->slots[1].marker = reinterpret_cast<uintptr_t>(storage->data);
    storage->slots[1].next = reinterpret_cast<void*>(storage->dataSize | 0x80000000ull);
    storage->slots[1].previousFree = -1;
    storage->slots[1].first = -1;
    storage->slots[1].last = 0;
    storage->slots[1].used = 0;
    storage->slots[1].reserved = 0;
    storage->slots[1].active = false;
    storage->used = 0;
    storage->stride = 1;
    storage->first = 1;
    storage->lastFree = -1;
    for (s32 index = 2; index < storage->capacity; ++index)
    {
        Slots(storage)[index].marker = ~0ull;
        Slots(storage)[index].next = nullptr;
        const s32 previousFree = _mm_cvtsi128_si32(_mm_cvtsi32_si128((volatile s32&)storage->lastFree));
        Slots(storage)[index].previousFree = previousFree;
        Slots(storage)[index].first = -1;
        Slots(storage)[index].last = -1;
        Slots(storage)[index].used = -1;
        Slots(storage)[index].reserved = -1;
        Slots(storage)[index].active = false;
        storage->lastFree = index;
    }
    storage->reservedSize = storage->dataSize;
    storage->freeCount = storage->capacity - 2;
    storage->extra = nullptr;
    storage->extraCount = 0;
    storage->count = 1;
}
} // namespace src_m10

// --- Merged from zqnt_vector_length.cpp ---
namespace src_m11 {
// Shared math: rescales a 3D vector to a target length.

namespace
{
struct Vector3
{
    f32 x, y, z;
};

static FORCEINLINE f32 LengthSquared(const Vector3& value)
{
    return value.x * value.x + value.y * value.y + value.z * value.z;
}
}

// @decomp va=0x140a6eea0 symbol=SetVectorLength_140A6EEA0 status=cleaned name=SetVectorLength subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SetVectorLength_140A6EEA0(Vector3* vector, f32 targetLength)
{
    Vector3& result = *vector;
    const f32 length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSquared(result))));
    if (length > 0.0f)
    {
        const f32 scale = targetLength / length;
        result.x *= scale;
        result.y *= scale;
        result.z *= scale;
    }
    else
    {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
    }

}
} // namespace src_m11

// --- Merged from zqpair_projectile_impact.cpp ---
namespace src_m12 {
namespace
{
struct Vector
{
    float x, y, z;
};
#pragma pack(push, 4)
struct alignas(8) Arg
{
    union {
        Vector vec;
        void* obj;
        int integer;
        bool flag;
    };
    short flags, kind;

    FORCEINLINE Arg(void* v) : flags(0), kind(35)
    {
        obj = v;
    }
    FORCEINLINE Arg(bool v) : flags(0), kind(6)
    {
        flag = v;
    }
    FORCEINLINE Arg(int v) : flags(0), kind(5)
    {
        integer = v;
    }
    FORCEINLINE Arg(const Vector& v) : flags(0), kind(3)
    {
        vec.x = v.x;
        vec.y = v.y;
        vec.z = v.z;
    }
};
#pragma pack(pop)
static_assert(sizeof(Arg) == 16, "Script argument size");
template <int Size> struct Entry
{
    byte* ptr;
    unsigned serial;
    byte pad[Size - 12];
};
template <class T> static FORCEINLINE T& Field(byte* base, int off)
{
    return *reinterpret_cast<T*>(base + off);
}
extern "C" Entry<32> g_Entities_141F33F58[];
extern "C" Entry<48> g_Entities_14241F1A8[];
extern "C" void *g_VM_14D4D9700, *g_VM_14D4EA680;
extern "C" bool IsSpecial_1409C8040(byte*, byte*, int, int, int);
extern "C" bool IsSpecial_140F924A0(byte*, byte*, int, int, int);
extern "C" void* Handle_1407D9330(byte*);
extern "C" void* Handle_140B5EB70(byte*);
extern "C" void Invoke_141055BF0(void*, void*, Arg*, int, void*, void*);
extern "C" byte* Cast_14119FA5C(byte*, int, void*, void*, int);
extern "C" byte g_Base_14288CBF8, g_Base_142895A58, g_Missile_14288ED40, g_Missile_14289EFA0;
extern "C" void MissileTrace_140A04D40(byte*, void*);
extern "C" void Finish_140FC8890(byte*, void*);
} // namespace

// @decomp va=0x1409e4950 symbol=OnImpact_1409E4950 status=cleaned name=ProjectileImpactClient subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OnImpact_1409E4950(byte* self, const Vector* pos, const Vector* normal,
                                                   byte* hit, int part, void* trace)
{
    if (Field<void*>(self, 0x24a0))
    {
        const unsigned& h = Field<unsigned>(self, 0x43c);
        byte* owner;
        if (h != -1u)
        {
            auto& e = g_Entities_141F33F58[h & 65535];
            if (e.serial == h >> 16)
                owner = e.ptr;
            else
                owner = nullptr;
        }
        else
            owner = nullptr;
        int flags = Field<int>(Field<byte*>(self, 0x1330), 0x290);
        bool special = IsSpecial_1409C8040(owner, hit, part, 10, flags);
        Arg isSpecial = special;
        Arg hitPart = part;
        Arg hitEntity = hit ? Handle_1407D9330(hit) : nullptr;
        Arg hitNormal = *normal;
        Arg hitPosition = *pos;

        alignas(8)
            Arg args[] = {Handle_1407D9330(self), hitPosition, hitNormal, hitEntity, hitPart, isSpecial};
        Invoke_141055BF0(g_VM_14D4D9700, Field<void*>(self, 0x24a0), args, 6, nullptr, nullptr);
    }
    int n = Field<int>(self, 0x200c);
    if (n >= 0 && Field<int>(self, 0x24e4) >= n)
    {
        if (auto missile = Cast_14119FA5C(self, 0, &g_Base_14288CBF8, &g_Missile_14288ED40, 0))
            MissileTrace_140A04D40(missile, trace);
    }
}

// @decomp va=0x140fab2c0 symbol=OnImpact_140FAB2C0 status=cleaned name=ProjectileImpactServer subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void OnImpact_140FAB2C0(byte* self, const Vector* pos, const Vector* normal,
                                                   byte* hit, int part, void* trace)
{
    if (Field<void*>(self, 0x2398))
    {
        const unsigned& h = Field<unsigned>(self, 0x3a0);
        byte* owner;
        if (h != -1u)
        {
            auto& e = g_Entities_14241F1A8[h & 65535];
            if (e.serial == h >> 16)
                owner = e.ptr;
            else
                owner = nullptr;
        }
        else
            owner = nullptr;
        int flags = Field<int>(Field<byte*>(self, 0x1228), 0x290);
        bool special = IsSpecial_140F924A0(owner, hit, part, 10, flags);
        Arg isSpecial = special;
        Arg hitPart = part;
        Arg hitEntity = hit ? Handle_140B5EB70(hit) : nullptr;
        Arg hitNormal = *normal;
        Arg hitPosition = *pos;

        alignas(8)
            Arg args[] = {Handle_140B5EB70(self), hitPosition, hitNormal, hitEntity, hitPart, isSpecial};
        Invoke_141055BF0(g_VM_14D4EA680, Field<void*>(self, 0x2398), args, 6, nullptr, nullptr);
    }
    int n = Field<int>(self, 0x1f04);
    if (n >= 0 && Field<int>(self, 0x23dc) >= n)
    {
        if (auto missile = Cast_14119FA5C(self, 0, &g_Base_142895A58, &g_Missile_14289EFA0, 0))
            Finish_140FC8890(missile, trace);
    }
}
} // namespace src_m12

// --- Merged from zqwc_airburst.cpp ---
namespace src_m13 {
// Shared weapons: evaluates missile airburst trigger conditions.

namespace
{
struct Vector { float x, y, z; };

struct alignas(16) EffectData
{
    Vector origin;
    float pad;
    __m128 start;
    float flags;
    Vector direction;
    int material;
    int reserved0;
    u64 secondary;
    int secondaryIndex;
    int reserved1;
    u64 secondaryFlags;
    u32 handle;
    int index;
    float scale;
    int value[2];
    int color[2];
    byte attachment;
    int params[2];
    int count;
    int extra[2];
    int effect;
    byte enabled;
    int source;
    byte reserved[12];
    byte custom;
    byte tail[12];
};
extern "C" void DispatchTempEffect_1406D1C20(const char*, const EffectData*);
}

// @decomp va=0x140a54770 symbol=MissileAirBurst_140A54770 status=cleaned name=MissileAirBurst subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MissileAirBurst_140A54770(const byte* entity, const Vector& origin, const Vector& direction, int effect, u64)
{
    EffectData data;
    data.scale = 1.f;
    data.start = _mm_setzero_ps();
    data.origin.x = origin.x;
    data.origin.y = origin.y;
    data.origin.z = origin.z;
    data.direction.x = direction.x;
    data.direction.y = direction.y;
    data.direction.z = direction.z;
    data.pad = 0.f;
    data.flags = 0.f;
    data.material = 0;
    data.secondary = 0;
    data.secondaryIndex = 0;
    data.secondaryFlags = 0;
    data.index = -1;
    data.color[0] = data.color[1] = 0;
    data.attachment = 0;
    data.value[0] = data.value[1] = 0;
    data.params[0] = data.params[1] = 0;
    data.extra[0] = data.extra[1] = 0;
    data.enabled = false;
    data.custom = false;
    data.count = 1;
    data.source = -1;
    data.effect = effect;
    data.handle = entity ? *reinterpret_cast<const u32*>(entity + 8) : ~0u;
    DispatchTempEffect_1406D1C20("MissileAirBurst", &data);
}
} // namespace src_m13

// --- Merged from zqwc_allocate_bounds_node.cpp ---
namespace src_m14 {
// Weapons and combat: allocates and initializes a bounds tree node, growing pool storage when empty.

namespace
{
struct Allocator
{
    virtual void* Reserved0() = 0;
    virtual void* Allocate(size_t) = 0;
    virtual void* Reserved2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

extern "C" void* ResizeStorage_140461330(void*, size_t);
struct Vector
{
    float x, y, z;
};
extern "C" const Vector g_EmptyBounds_141F06DE0;

struct Node
{
    u16 left, right, parent, color;
    u64 data[8];
    Vector bound;
    float scale[5];
    bool active;

};
static_assert(sizeof(Node) == 0x70, "Tree node layout");

struct Tree
{
    u64 reserved;
    Node* memory;
    s64 capacity;
    s64 growSize;
    u16 root, size, firstFree, lastAllocated;
    Node* nodes;

    FORCEINLINE void Grow()
    {
        s64 grow = growSize;
        if (grow < 0)
            return;
        s64 requested = capacity + 1;
        s64 count = capacity;
        if (grow)
        {
            s64 current = requested - 1;
            count = current - current % grow + grow;
        }
        else
        {
            if (!count)
                count = 1;
            while (count < requested)
                count *= 2;
        }
        if (u16(count) < requested)
        {
            if (u16(count) == 0 && requested <= 0xffff)
                --count;
            else
            {
                if (u16(requested) != requested)
                    return;
                while (u16(count) < requested)
                    count = (count + requested) / 2;
            }
        }
        Node* old = memory;
        size_t bytes = count * sizeof(Node);
        capacity = count;
        if (old)
            memory = static_cast<Node*>(ResizeStorage_140461330(old, bytes));
        else
        {
            Allocator* allocator = g_MemAlloc_14D40B538;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc_140462930();
                g_MemAlloc_14D40B538 = allocator;
            }
            memory = static_cast<Node*>(allocator->Allocate(bytes));
        }
    }

    struct Iterator
    {
        u16 index;
        FORCEINLINE Iterator(u16 value) : index(value) {}
    };
    FORCEINLINE bool IsValid(const Iterator& it) const
    {
        return it.index < u16(capacity);
    }
    FORCEINLINE Iterator After(const Iterator& it) const
    {
        u16 index = it.index;
        ++index;
        return IsValid(index) ? Iterator(index) : Iterator(0xffff);
    }
    FORCEINLINE Iterator First() const
    {
        return IsValid(0) ? Iterator(0) : Iterator(0xffff);
    }
    FORCEINLINE Iterator NextIndex() const
    {
        return IsValid(lastAllocated) ? After(lastAllocated) : First();
    }
};
}

// @decomp va=0x1409c5290 symbol=AllocateBoundsNode_1409C5290 status=cleaned name=AllocateBoundsNode subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE u16 AllocateBoundsNode_1409C5290(Tree* tree)
{
    u16 index;
    if (tree->firstFree == 0xffffu)
    {
        Tree::Iterator next = tree->NextIndex();
        if (!tree->IsValid(next))
        {
            tree->Grow();
            next = tree->NextIndex();
        }
        tree->lastAllocated = next.index;
        index = tree->lastAllocated;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    const size_t offset = size_t(index) * sizeof(Node);
    byte* storage = reinterpret_cast<byte*>(tree->memory);
    Node& node = tree->memory[index];
    *reinterpret_cast<u64*>(storage + offset + 8) = 0;
    node.data[1] = 0;
    node.data[2] = 0;
    node.data[3] = 0;
    node.data[4] = 0;
    node.data[5] = 0;
    node.data[6] = 0;
    node.data[7] = 0;
    node.bound = g_EmptyBounds_141F06DE0;
    node.scale[0] = 1.0f;
    node.scale[1] = 1.0f;
    node.scale[2] = 1.0f;
    node.scale[3] = 1.0f;
    node.scale[4] = 1.0f;
    node.active = false;
    tree->nodes = tree->memory;
    return index;
}
} // namespace src_m14

// --- Merged from zqwc_alternate_activities.cpp ---
namespace src_m15 {
// Source Engine game/shared: TranslateWeaponActivity implementation.

extern "C" bool UsesAlternateActivities_140A57D60(void* weapon);

// @decomp va=0x140a57dc0 symbol=TranslateWeaponActivity_140A57DC0 status=cleaned name=TranslateWeaponActivity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int TranslateWeaponActivity_140A57DC0(void* weapon, int activity)
{
    if (UsesAlternateActivities_140A57D60(weapon))
    {
        switch (activity)
        {
        case 449: return 579;
        case 451: return 580;
        case 453: return 581;
        case 455: return 582;
        case 456: return 583;
        case 457: return 584;
        case 458: return 585;
        case 460: return 586;
        case 461: return 587;
        case 462: return 588;
        case 463: return 589;
        case 464: return 590;
        case 465: return 591;
        case 466: return 592;
        case 467: return 593;
        case 468: return 594;
        case 469: return 595;
        case 470: return 596;
        case 471: return 597;
        case 472:
        case 473:
        case 474:
        case 475:
        case 476: return 598;
        case 478: return 599;
        case 484: return 600;
        case 485: return 601;
        case 486: return 602;
        case 487: return 603;
        case 488: return 604;
        case 489: return 605;
        case 490: return 606;
        case 491: return 607;
        case 499: return 608;
        case 500: return 609;
        case 501: return 610;
        case 502: return 611;
        case 503: return 612;
        case 504: return 613;
        case 505: return 614;
        case 506: return 615;
        case 507: return 616;
        case 508: return 617;
        case 509: return 618;
        case 510: return 619;
        case 511: return 620;
        case 512: return 621;
        case 513: return 622;
        case 514: return 623;
        case 515: return 624;
        case 516: return 625;
        case 517: return 626;
        case 518: return 627;
        case 519: return 628;
        case 520: return 629;
        case 521: return 630;
        case 522: return 631;
        case 523: return 632;
        case 524: return 633;
        case 525: return 634;
        case 537: return 635;
        case 538: return 636;
        case 539: return 637;
        case 540: return 638;
        case 542: return 639;
        case 543: return 640;
        case 544: return 641;
        case 545: return 642;
        case 546: return 643;
        case 549: return 644;
        case 550: return 645;
        case 551: return 646;
        case 552: return 647;
        case 566: return 648;
        }
    }
    return activity;
}
} // namespace src_m15

// --- Merged from zqwc_client_bodies.cpp ---
namespace src_m16 {
// Weapons and combat: collects dirty physics bodies into a global tracking vector.

namespace ClientDirtyQueue
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc_14D40B538;
extern "C" void* Resize_140461330(void*, size_t);
extern "C" VectorAllocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = m_nAllocationCount + num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        size_t bytes = m_nAllocationCount * ElemSize;
        u8* memory = m_pMemory;
        if (memory)
            m_pMemory = (u8*)Resize_140461330(memory, bytes);
        else
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(bytes);
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.Grow(need);
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};

struct Body
{
    void* methods;
    void* object;
};
struct Entity
{
    byte pad[0x778];
    Body* body;
};
struct Instance
{
    struct Methods { void* pad[6]; Entity* (*GetEntity)(Instance*); }* methods;
};
struct EntitySlot
{
    Instance* instance;
    byte pad[24];
};
struct EntityList
{
    void* methods;
    EntitySlot slots[32768];
};
extern "C" RecordVector<8> g_Objects_165710C80;
extern "C" u64 g_Dirty_165710480[256];
extern "C" EntityList g_List_141F33F50;
extern "C" void UpdateEntity_1407D7A90(Entity*);

// @decomp va=0x140a86df0 symbol=CollectDirtyBodies_140A86DF0 status=cleaned name=CollectDirtyBodies subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CollectDirtyBodies_140A86DF0()
{
    g_Objects_165710C80.m_Size = 0;
    unsigned word = ~0u;
    u64 bits = 0;
    for (;;)
    {
        while (!bits)
        {
            if (++word == 256)
            {
                memset(g_Dirty_165710480, 0, sizeof(g_Dirty_165710480));
                return;
            }
            bits = g_Dirty_165710480[word];
        }
        int bit = int(__popcnt64((bits - 1) & ~bits));
        bits &= ~_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(1) << bit));
        int id = word * 64 + bit;
        Instance* instance;
        if (id <= -2)
            instance = g_List_141F33F50.slots[0x3ffe - id].instance;
        else if (id >= 0)
            instance = g_List_141F33F50.slots[id].instance;
        else
            continue;
        if (!instance)
            continue;
        Entity* entity = instance->methods->GetEntity(instance);
        if (!entity)
            continue;
        Body* body = entity->body;
        if (body)
        {
            UpdateEntity_1407D7A90(entity);
            void* object = body->object;
            *reinterpret_cast<void**>(g_Objects_165710C80.AddToTail()) = object;
        }
    }
}
}
} // namespace src_m16

// --- Merged from zqwc_client_connected_objects.cpp ---
namespace src_m17 {
namespace
{
struct Event
{
    byte pad[0x40];
    unsigned flags;
};
struct Object
{
    byte pad[0x70];
    Event* event;
    byte pad78[0x24];
    unsigned revision;
};
struct Link
{
    unsigned short first, second;
    unsigned short firstNext, secondNext;
};
struct Entry
{
    unsigned short index;
    Link* link;
};
struct ActiveObjects
{
    byte pad[0x3e818];
    int count;
};
extern "C" ActiveObjects* g_ActiveObjects_141723888;
extern "C" void DispatchEvent_140AA6650(Event*);

template<class T>
static FORCEINLINE T& At(ActiveObjects* active, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(active) + offset);
}
}

// @decomp va=0x140aa34c0 symbol=DispatchConnectedObjects_140AA34C0 status=cleaned name=DispatchConnectedObjects subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void DispatchConnectedObjects_140AA34C0(void*, int first)
{
    auto* active = g_ActiveObjects_141723888;
    if (first < 0)
        return;
    auto* current = static_cast<Entry*>(_alloca(active->count * sizeof(Entry)));
    Entry next;
    next.index = static_cast<unsigned short>(first);
    next.link = nullptr;
    *current = next;
    auto* rawObjects = &At<uintptr_t>(active, 0x3f020);
    auto* object = reinterpret_cast<Object*>(rawObjects[first] & ~uintptr_t(1));
    const unsigned revision = At<unsigned>(active, 0x71e68);
    if (object->revision != revision)
    {
        object->revision = revision;
        Event* event = object->event;
        if (event && !(event->flags & 0x20) && !(static_cast<byte>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(~(event->flags >> 2)))) & 1))
            DispatchEvent_140AA6650(event);
    }
    ptrdiff_t depth = 0;
    do
    {
        Link* link = current->link;
        const auto index = current->index;
        unsigned short nextLink;
        if (!link)
            nextLink = At<unsigned short>(active, 0x435ac + index * sizeof(unsigned short));
        else if (index == link->first)
            nextLink = link->firstNext;
        else
            nextLink = link->secondNext;
        link = !nextLink ? nullptr : reinterpret_cast<Link*>((nextLink * sizeof(Link) + 0x41024) + reinterpret_cast<uintptr_t>(active));
        current->link = link;
        if (!link)
        {
            --depth;
            current = reinterpret_cast<Entry*>(reinterpret_cast<uintptr_t>(current) - sizeof(Entry));
            continue;
        }
        const unsigned short peer = index == link->first ? link->second : link->first;
        if (!(reinterpret_cast<const byte*>(&rawObjects[peer])[0] & 1))
            continue;
        object = reinterpret_cast<Object*>(rawObjects[peer] & ~uintptr_t(1));
        const unsigned peerRevision = At<unsigned>(active, 0x71e68);
        if (object->revision == peerRevision)
            continue;
        object->revision = peerRevision;
        Event* event = object->event;
        if (!event || (event->flags & 0x20))
            continue;
        if (!(static_cast<byte>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(~(event->flags >> 2)))) & 1))
            DispatchEvent_140AA6650(event);
        ++depth;
        ++current;
        next.index = peer;
        next.link = nullptr;
        *current = next;
    } while (depth >= 0);
}
} // namespace src_m17

// --- Merged from zqwc_client_crc.cpp ---
namespace src_m18 {
// Weapons and combat: initializes client-side checksum descriptor entries.

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 ProcessName(const void* buffer, size_t length)
{
    u32 crc = ~0u;
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            _ReadWriteBarrier();
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}


namespace
{
struct Record
{
    const char* name;
    byte reserved[12];
    u32 checksum;
};
}
extern "C" Record g_Records_141723E90[45];
extern "C" int g_Current_142346838;

// @decomp va=0x140a36140 symbol=InitializeChecksums_140A36140 status=cleaned name=InitializeChecksums subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeChecksums_140A36140()
{
    g_Current_142346838 = 0;
    byte* checksum = reinterpret_cast<byte*>(g_Records_141723E90) + offsetof(Record, checksum);
    for (size_t i = 0; i < 45; ++i)
    {
        const char* name = *reinterpret_cast<const char**>(checksum - offsetof(Record, checksum));
        u32 state = ProcessName(name, strlen(name));
        *reinterpret_cast<u32*>(checksum) = ~state;
        checksum += sizeof(Record);
    }
}
} // namespace src_m18

// --- Merged from zqwc_client_menu_navigation.cpp ---
namespace src_m19 {
namespace WeaponMenu
{
struct Panel;
union Method
{
    bool (*check)(Panel*);
    Panel* (*child)(Panel*);
    const char* (*name)(Panel*);
    void (*navigate)(Panel*);
    void (*action)(Panel*, int);
};
struct Panel
{
    Method* methods;
    byte pad[0x10];
    int direction;
    byte extra[0x3c1-0x1c];
    bool disabled;
};
struct Input { void (**methods)(Input*, bool); };
struct Sound { void (**methods)(Sound*, const char*); };
struct Focus { void* (**methods)(Focus*); };
struct Registry { Panel* (**methods)(Registry*, void*, const char*); };

extern "C" Input g_Input_1422D0710;
extern "C" Sound* g_Sound_14D40B3B0;
extern "C" Focus* g_Focus_14D40B3B8;
extern "C" Registry* g_Registry_14D40B358;
extern "C" int g_Handled_14D410874;
extern "C" Panel* g_Parent_14D4108C8;
extern "C" void BaseKey_1404C72B0(Panel*, int);
extern "C" unsigned Key_1402298B0(int);
extern "C" void Back_1407A0010(int);
extern "C" void ResetIdle_1407A1700();
extern "C" Panel* GetNavUp_1404D3930(Panel*);
extern "C" Panel* GetNavDown_1404D3A90(Panel*);
extern "C" Panel* GetNavLeft_1404D3BF0(Panel*, int);
extern "C" Panel* GetNavRight_1404D3E40(Panel*, int);

// @decomp va=0x140a24310 symbol=MenuNavigation_140A24310 status=cleaned name=MenuNavigation subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void MenuNavigation_140A24310(Panel* self, int button)
{
    BaseKey_1404C72B0(self, button);
    int key = Key_1402298B0(button);
    if (unsigned(key) <= 107)
        g_Input_1422D0710.methods[0x240/8](&g_Input_1422D0710, false);
    else if (key >= 115 && key <= 308)
        g_Input_1422D0710.methods[0x240/8](&g_Input_1422D0710, true);

    int direction;
    switch (key)
    {
    case 70:
    case 116:
        g_Sound_14D40B3B0->methods[0x338/8](g_Sound_14D40B3B0, "UI_Menu_Back");
        Back_1407A0010(4);
        ResetIdle_1407A1700();
        return;
    case 88: case 243: direction = 0; break;
    case 90: case 245: direction = 1; break;
    case 89: case 246: direction = 2; break;
    case 91: case 244: direction = 3; break;
    default: return;
    }
    if (self->disabled || g_Handled_14D410874)
        return;
    void* focus = g_Focus_14D40B3B8->methods[4](g_Focus_14D40B3B8);
    Registry* registry = g_Registry_14D40B358;
    Panel* panel = registry->methods[0x270/8](registry, focus, self->methods[0x100/8].name(self));
    if (panel && (GetNavUp_1404D3930(panel) || GetNavDown_1404D3A90(panel) ||
        GetNavLeft_1404D3BF0(panel, 0) || GetNavRight_1404D3E40(panel, 0)))
        return;
    g_Handled_14D410874 = 1;
    Panel* parent = g_Parent_14D4108C8;
    if (parent && parent->methods[0x920/8].check(parent))
    {
        parent->direction = direction;
        parent->methods[0x5d8/8].navigate(parent);
        return;
    }
    if (!parent || (!parent->methods[0x140/8].check(parent) && !g_Parent_14D4108C8->methods[0x920/8].check(g_Parent_14D4108C8)))
        parent = self->methods[0x668/8].child(self);
    if (parent)
        parent->methods[0x78/8].action(parent, 0);
}
}
} // namespace src_m19

// --- Merged from zqwc_client_missile_predict.cpp ---
namespace src_m20 {
// Weapons and combat: predicts client missile velocity over a future time delta.

struct Vector
{
    float x, y, z;
};

extern "C" void UpdateVelocity_140620060(byte*);
extern "C" __declspec(noalias) void SetVelocity_14061EF30(byte*, const Vector&);
extern "C" __declspec(noalias) Vector* GetMissileVelocity_140A073C0(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetGuidedVelocity_140A07580(byte*, Vector*, float, float);
extern "C" __declspec(noalias) Vector* GetFlightVelocity_140A055D0(byte*, Vector*, float);
extern "C" __declspec(noalias) Vector* GetProjectileVelocity_1409E5110(byte*, Vector*, float, float);
extern "C" byte* g_Gravity_14231ED78;

static FORCEINLINE Vector Velocity(byte* self)
{
    UpdateVelocity_140620060(self);
    return *reinterpret_cast<Vector*>(self + 0x140);
}

// @decomp va=0x140a05d20 symbol=PredictMissileVelocity_140A05D20 status=cleaned name=PredictMissileVelocity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vector* PredictMissileVelocity_140A05D20(byte* self, Vector* result, float time, float delta)
{
    Vector saved, tmp[2];
    Vector& temp = tmp[0];
    Vector& other = tmp[1];
    if (*reinterpret_cast<void**>(self + 0x24b8))
    {
        saved = Velocity(self);
        SetVelocity_14061EF30(self, *GetFlightVelocity_140A055D0(self, &temp, delta));
        {
            Vector* __restrict v = GetProjectileVelocity_1409E5110(self, &temp, time, delta);
            result->x = v->x;
            float y = v->y, z = v->z;
            result->y = y;
            result->z = z;
        }
        SetVelocity_14061EF30(self, saved);
    }
    else if (self[0x288c])
    {
        saved = Velocity(self);
        SetVelocity_14061EF30(self, *GetFlightVelocity_140A055D0(self, &temp, delta));
        time -= *reinterpret_cast<float*>(self + 0x24d0);
        const Vector& v = self[0x288d] ? *GetGuidedVelocity_140A07580(self, &temp, time, delta)
                               : *GetMissileVelocity_140A073C0(self, &other, time, delta);
        float x = v.x, y = _mm_cvtss_f32(_mm_set_ss(v.y)), z = v.z;
        volatile Vector* out = result;
        out->x = x;
        out->y = y;
        out->z = z;
        SetVelocity_14061EF30(self, saved);
    }
    else
    {
        Vector* __restrict v = GetFlightVelocity_140A055D0(self, &other, delta);
        result->x = v->x;
        float y = v->y, z = v->z;
        result->y = y;
        result->z = z;
    }
    if (self[0x452] == 5 || self[0x452] == 7)
    {
        using Gravity = float (*)(byte*);
        float gravity = (*reinterpret_cast<Gravity**>(self))[0x670 / 8](self);
        float z = result->z;
        _ReadWriteBarrier();
        result->z = z - gravity * *reinterpret_cast<float*>(g_Gravity_14231ED78 + 0x68) * delta;
    }
    return result;
}
} // namespace src_m20

// --- Merged from zqwc_combat_init.cpp ---
namespace src_m21 {
// Shared combat: initializes a combat entity and registers it in global lists.

namespace ClientCombatSpawn
{
struct CombatEntity
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x1330 - 0x30];
    volatile int index;
};
struct CombatEntityVector
{
    CombatEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" CombatEntityVector g_CombatEntities_16570D728;
extern "C" byte g_Methods_1414AEE70[], g_Render_1414B1CB8[], g_Network_1414AA0E8[];
extern "C" byte g_Think_1414A98C8[], g_Unknown_1414AE438[];
extern "C" void InitBase_1405EB5A0(CombatEntity*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(CombatEntityVector& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<CombatEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(CombatEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(CombatEntity*);
        list.entries = static_cast<CombatEntity**>(Memory()->Alloc(bytes));
    }
}

extern "C" CombatEntityVector g_All_16434DC40;
extern "C" void Append_1401E97E0(CombatEntityVector*, CombatEntity* const*);

static FORCEINLINE int Find(const CombatEntityVector& list, CombatEntity* entity)
{
    for (int i = 0; i < list.count; ++i)
        if (list.entries[i] == entity)
            return i;
    return -1;
}

// @decomp va=0x1409c8d90 symbol=InitCombatEntity_1409C8D90 status=cleaned name=InitCombatEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CombatEntity* InitCombatEntity_1409C8D90(CombatEntity* self)
{
    InitBase_1405EB5A0(self);
    self->methods = g_Methods_1414AEE70;
    self->renderable = g_Render_1414B1CB8;
    self->networkable = g_Network_1414AA0E8;
    self->thinkable = g_Think_1414A98C8;
    self->unknown = g_Unknown_1414AE438;
    self->index = -1;
    if (Find(g_All_16434DC40, self) == -1)
    {
        CombatEntity* member = self;
        Append_1401E97E0(&g_All_16434DC40, &member);
    }
    CombatEntityVector& list = g_CombatEntities_16570D728;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    return self;
}
}
} // namespace src_m21

// --- Merged from zqwc_combat_state.cpp ---
namespace src_m22 {
// Client combat entity initialization and registration.

namespace ClientCombatState
{
struct CombatEntity
{
    void* methods;
    u32 handle, reserved;
    void* renderable;
    void* networkable;
    void* thinkable;
    void* unknown;
    byte data[0x1000 - 0x30];
};
struct CombatEntityVector
{
    CombatEntity** entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" CombatEntityVector g_CombatEntities_16570C600;
extern "C" byte g_Methods_1414AB310[], g_Render_1414B1B08[], g_Network_1414AEDA8[];
extern "C" byte g_Think_1414B1900[], g_Unknown_1414AED90[];
extern "C" void InitBase_1406161B0(CombatEntity*);
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_Allocator_14D40B538;
}

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 4;
    while (current < needed)
        current *= 2;
    return current;
}

static FORCEINLINE void Grow(CombatEntityVector& list, s64 extra)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;
    s64 needed = extra + list.capacity;
    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    list.capacity = capacity;
    if (list.entries)
        list.entries = static_cast<CombatEntity**>(Memory()->Realloc(list.entries, list.capacity * sizeof(CombatEntity*)));
    else
    {
        size_t bytes = list.capacity * sizeof(CombatEntity*);
        list.entries = static_cast<CombatEntity**>(Memory()->Alloc(bytes));
    }
}

extern "C" byte g_State_1414BBAF8[], g_Entry_1414BBAE0[], g_Slot_1414BBAC8[];
extern "C" void* Clear_14119FFD0(void*, int, size_t);

template<typename T>
static FORCEINLINE T& Field(CombatEntity* self, int offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

// @decomp va=0x140a0e5a0 symbol=InitCombatEntity_140A0E5A0 status=cleaned name=InitCombatEntity subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE CombatEntity* InitCombatEntity_140A0E5A0(CombatEntity* self)
{
    InitBase_1406161B0(self);
    self->methods = g_Methods_1414AB310;
    self->renderable = g_Render_1414B1B08;
    self->networkable = g_Network_1414AEDA8;
    self->thinkable = g_Think_1414B1900;
    self->unknown = g_Unknown_1414AED90;
    Field<void* volatile>(self, 0xa00) = g_State_1414BBAF8;
    Field<bool>(self, 0xa08) = false;
    Field<int>(self, 0xa0c) = 0;
    Field<void* volatile>(self, 0xa28) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xa48) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xa68) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xa88) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xaa8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xac8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xae8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb08) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb28) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb48) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb68) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xb88) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xba8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xbc8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xbe8) = g_Entry_1414BBAE0;
    Field<void* volatile>(self, 0xc08) = g_Entry_1414BBAE0;
    Field<int volatile>(self, 0xc2c) = 0;
    Field<s64 volatile>(self, 0xc30) = 0x3f800000;
    Field<int volatile>(self, 0xc38) = -1;
    Field<void* volatile>(self, 0xc40) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xc48) = -1;
    Field<void* volatile>(self, 0xc60) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xc68) = -1;
    Field<void* volatile>(self, 0xc80) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xc88) = -1;
    Field<void* volatile>(self, 0xca0) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xca8) = -1;
    Field<void* volatile>(self, 0xcc0) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xcc8) = -1;
    Field<void* volatile>(self, 0xce0) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xce8) = -1;
    Field<void* volatile>(self, 0xd00) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xd08) = -1;
    Field<void* volatile>(self, 0xd20) = g_Slot_1414BBAC8;
    Field<int volatile>(self, 0xd28) = -1;
    Field<int volatile>(self, 0xd44) = -1;
    Field<s64 volatile>(self, 0xd4c) = -1;
    Field<s64 volatile>(self, 0xe38) = 0;
    Field<int volatile>(self, 0xd48) = 0;
    Field<bool volatile>(self, 0xd55) = true;
    Field<float volatile>(self, 0xd58) = 350.f;
    Field<float volatile>(self, 0xd60) = 2.f;
    Field<bool volatile>(self, 0xd64) = true;
    Field<float volatile>(self, 0xe2c) = -1.f;
    Field<float volatile>(self, 0xe30) = 1.f;
    Clear_14119FFD0(&Field<byte>(self, 0xe40), 0, 0x1c0);
    CombatEntityVector& list = g_CombatEntities_16570C600;
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, extra);
    ++list.count;
    list.entries[index] = self;
    Field<bool>(self, 0x780) = true;
    return self;
}
}
} // namespace src_m22

// --- Merged from zqwc_crc_names.cpp ---
namespace src_m23 {
// Weapons and combat: initializes named checksum descriptor entries.

extern "C" const u32 g_CrcTable_141314540[256];

static FORCEINLINE u32 UpdateByte(u32 crc, u8 value)
{
    return g_CrcTable_141314540[size_t(value) ^ u8(crc)] ^ (crc >> 8);
}

static FORCEINLINE u32 ProcessName(const void* buffer, size_t length)
{
    u32 crc = ~0u;
    const u8* data = static_cast<const u8*>(buffer);
    for (;;)
    {
        switch (length)
        {
        case 7: crc = UpdateByte(crc, *data++);
        case 6: crc = UpdateByte(crc, *data++);
        case 5: crc = UpdateByte(crc, *data++);
        case 4:
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            return crc;
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        case 0:
            return crc;
        }

        size_t prefix = uintptr_t(data) & 3;
        length -= prefix;
        switch (prefix)
        {
        case 3: crc = UpdateByte(crc, *data++);
        case 2: crc = UpdateByte(crc, *data++);
        case 1: crc = UpdateByte(crc, *data++);
        }

        for (size_t blocks = length >> 3; blocks; --blocks)
        {
            crc ^= *reinterpret_cast<const u32*>(data);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            _ReadWriteBarrier();
            crc ^= *reinterpret_cast<const u32*>(data + 4);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            crc = g_CrcTable_141314540[u8(crc)] ^ (crc >> 8);
            data += 8;
        }
        length &= 7;
    }
}


namespace
{
struct Record
{
    const char* name;
    byte reserved[12];
    u32 checksum;
};
}
extern "C" Record g_Records_14172C930[45];
extern "C" int g_Current_1427D4838;

// @decomp va=0x140ff95b0 symbol=InitializeChecksums_140FF95B0 status=cleaned name=InitializeChecksums subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void InitializeChecksums_140FF95B0()
{
    g_Current_1427D4838 = 0;
    byte* checksum = reinterpret_cast<byte*>(g_Records_14172C930) + offsetof(Record, checksum);
    for (size_t i = 0; i < 45; ++i)
    {
        const char* name = *reinterpret_cast<const char**>(checksum - offsetof(Record, checksum));
        u32 state = ProcessName(name, strlen(name));
        *reinterpret_cast<u32*>(checksum) = ~state;
        checksum += sizeof(Record);
    }
}
} // namespace src_m23
