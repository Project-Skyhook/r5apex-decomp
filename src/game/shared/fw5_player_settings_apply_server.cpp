// Server player settings modifier applier: reapplies base settings, executes mod ops, and resolves model/spring/RUI assets.
#include "tier0/platform.h"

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
