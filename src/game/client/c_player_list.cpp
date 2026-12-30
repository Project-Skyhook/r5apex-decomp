// @decomp-ltcg
#include "tier1/stricmp.h"

namespace
{
struct KeyValues
{
    u8         m_pad00[0x03];
    u8         m_iKeyNameHigh; // +0x03
    u8         m_pad04[0x04];
    union
    {
        const char* m_sValue; // +0x08
        u64         m_uVal;
    };
    u64        m_wValue;       // +0x10
    union
    {
        s32   m_iValue;        // +0x18
        float m_flValue;       // +0x18
    };
    u8         m_pad1C[0x0C];
    s8         m_iDataType;    // +0x28
    u8         m_pad29;
    u16        m_iKeyNameLow;  // +0x2A
    u8         m_pad2C[0x04];
    KeyValues* m_pPeer;        // +0x30
    KeyValues* m_pSub;         // +0x38
};
struct CPlayerList
{
    u8         m_pad00[0x3D4];
    s32        m_nTeamFilter;             // +0x3D4
    s32        m_nTeamRelationshipFilter; // +0x3D8
    u8         m_pad3DC[0x04];
    KeyValues* m_pListEntrySettings;      // +0x3E0
};

struct KeyValuesSysObj
{
    void** vtbl;
};
extern "C"
{
    extern KeyValuesSysObj g_KeyValuesSys_141f105c0;
    void GenericPanelList_ApplySettings_140942FF0(void* self, KeyValues* kv);
    KeyValues* FindKey_1404744E0(KeyValues* self, const char* name, bool create);
    const char* GetString_140474AE0(KeyValues* self, const char* name, const char* def);
    void DestroyKeyValues_140473210(KeyValues* self);
    KeyValues* MakeCopy_140475760(KeyValues* self);
    s32 Atoi_1411ADD80(const char*);
    s32 Wtoi_1411ADD54(const wchar_t*);
}

static FORCEINLINE s32 KV_GetInt(KeyValues* kv, const char* keyName, s32 defaultValue)
{
    KeyValues* dat = FindKey_1404744E0(kv, keyName, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return Atoi_1411ADD80(dat->m_sValue);
        case 3:
            return static_cast<s32>(dat->m_flValue);
        case 5:
            return Wtoi_1411ADD54(reinterpret_cast<const wchar_t*>(dat->m_wValue));
        case 7:
            return 0;
        default:
            return dat->m_iValue;
        }
    }
    return defaultValue;
}
}

extern "C"
{
    static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
    {
        return V_stricmp_Unrolled(left, right);
    }
}

// @decomp va=0x140933a30 symbol=CPlayerList_ApplySettings_140933A30 status=cleaned name=CPlayerList::ApplySettings subsys=client_entities
extern "C" DECOMP_NOINLINE void CPlayerList_ApplySettings_140933A30(CPlayerList* self, KeyValues* kv)
{
    GenericPanelList_ApplySettings_140942FF0(self, kv);
    self->m_nTeamFilter = KV_GetInt(kv, "teamFilter", -1);
    const char* rel = GetString_140474AE0(kv, "teamRelationshipFilter", "");
    if (Compare_140466D30(rel, "friendly") == 0)
        self->m_nTeamRelationshipFilter = 1;
    else if (Compare_140466D30(rel, "enemy") == 0)
        self->m_nTeamRelationshipFilter = 2;
    else
        self->m_nTeamRelationshipFilter = 0;
    KeyValues* old = self->m_pListEntrySettings;
    if (old)
    {
        DestroyKeyValues_140473210(old);
        reinterpret_cast<void (*)(KeyValuesSysObj*, void*)>(g_KeyValuesSys_141f105c0.vtbl[0x10 / 8])(
            &g_KeyValuesSys_141f105c0, old);
        self->m_pListEntrySettings = nullptr;
    }
    KeyValues* sub = FindKey_1404744E0(kv, "listEntrySettings", false);
    if (sub)
        self->m_pListEntrySettings = MakeCopy_140475760(sub);
}
