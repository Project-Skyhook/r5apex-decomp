// Looks up a settings asset handle in the open-addressed hash table.
#include "tier0/platform.h"

namespace SettingsAsset8B37E0Impl
{
struct SettingsRecord
{
    u8 m_pad00[0x20];
    s32 m_nId; // +0x20
};

struct HashSlot
{
    u64 m_nKey;              // +0x00
    u64 m_pad08;
    SettingsRecord* m_pRec;  // +0x10
    u64 m_pad18;
};

struct SettingsHashTable
{
    u8 m_pad00[0x1000];
    HashSlot m_Slots[0x40000]; // +0x1000
};

extern "C" SettingsHashTable g_SettingsTable_16723FB30;
extern "C" u64 Settings_HashAssetName_140FB3590(const char* name);
extern "C" void ScriptError_1408DDB70(const char* fmt, const char* name);
} // namespace SettingsAsset8B37E0Impl

using namespace SettingsAsset8B37E0Impl;

static DECOMP_FORCEINLINE SettingsRecord* FindSettingsRecord(u64 key)
{
    u32 idx = static_cast<u32>(key) & 0x3FFFFu;
    for (;;)
    {
        u64 slotKey = g_SettingsTable_16723FB30.m_Slots[idx].m_nKey;
        if (slotKey == key)
            return g_SettingsTable_16723FB30.m_Slots[idx].m_pRec;
        if (!slotKey)
            return nullptr;
        idx = (idx + 1u) & 0x3FFFFu;
    }
}

// @decomp va=0x1408b37e0 symbol=Settings_GetAssetId_1408B37E0 status=cleaned name=sub_1408b37e0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 Settings_GetAssetId_1408B37E0(const char* name)
{
    u64 key = Settings_HashAssetName_140FB3590(name);
    if (!key)
    {
        ScriptError_1408DDB70("Invalid settings asset \"%s\" (note: must be $\"settings/something.rpak\")", name);
        return -1;
    }

    return FindSettingsRecord(key)->m_nId;
}
