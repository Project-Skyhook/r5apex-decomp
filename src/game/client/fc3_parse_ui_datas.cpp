// Parses the UiDatas subkey list for a weapon or model descriptor and loads referenced UI assets.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    byte pad_00[0x03];
    byte m_bKeyNameLo;    // +0x03
    byte pad_04[0x04];
    union
    {
        const char* m_sValue; // +0x08
        const wchar_t* m_wsValue; // +0x10 (offset 0x10 below)
    };
    const wchar_t* m_pwsValue; // +0x10
    union
    {
        int m_iValue;     // +0x18
        float m_flValue;  // +0x18
    };
    byte pad_1c[0x0c];
    signed char m_iDataType; // +0x28
    byte pad_29;
    u16 m_nKeyNameHi;     // +0x2a
    byte pad_2c[0x04];
    KeyValues* m_pPeer;   // +0x30
    KeyValues* m_pSub;    // +0x38
};

struct SymbolTable
{
    struct VTable
    {
        void* pad_00[0x20 / 8];
        const char* (*String)(SymbolTable*, u32 sym);
    }* vtable;
};

struct UiDataEntry
{
    u16 m_nNameOff;      // +0x00
    u16 m_nAttachOff;    // +0x02
    u16 m_nMeshOff;      // +0x04
    byte m_bDrawCloaked; // +0x06
    byte pad_07;
    u32 m_nMeshHash;     // +0x08
    u16 m_nArgStart;     // +0x0c
    u16 m_nArgCount;     // +0x0e
    void* m_pAsset;      // +0x10
};

struct UiAssetOwner
{
    byte pad_00[0x06];
    char m_szName[0x6de];       // +0x06
    char m_szStrings[0x569a8];  // +0x6e4
    int m_nArgCount;            // +0x5708c
    UiDataEntry m_UiData[32];   // +0x57090
    UiDataEntry m_UiDatas[32];  // +0x57390
    u32 m_nUiDataCount;         // +0x57690
};

extern "C" SymbolTable g_KeyValuesSym_141F105C0;

extern "C" const char* TempFmt_140437B60(const char* fmt, ...);
extern "C" void TempAppend_140437D00(const char* str);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* name, const char* defVal);
extern "C" const char* KV_GetName_140473320(KeyValues* kv);
extern "C" void Log_Warn_140464C60(const char* fmt, ...);
extern "C" void Script_Error_1408DDB70(const char* fmt, ...);
extern "C" void* Asset_FindAligned_14046CD60(const char* path);
extern "C" void* Asset_FindUnaligned_14046CD70(const char* path);
extern "C" void* Asset_GetData_140442170(void* handle);
extern "C" u16 UiData_AddString_1408E3230(UiAssetOwner* self, const char* str);
extern "C" u32 Hash_Aligned_14046CB70(const char* str);
extern "C" u32 Hash_Unaligned_14046CC50(const char* str);
extern "C" int UiData_ParseArgs_1408E7670(UiAssetOwner* self, KeyValues* argsKv);
extern "C" int Crt_atoi_1411ADD80(const char* s);
extern "C" int Crt_wtoi_1411ADD54(const wchar_t* s);

static FORCEINLINE const char* KV_GetName(KeyValues* kv)
{
    u32 sym = (static_cast<u32>(kv->m_nKeyNameHi) << 8) | kv->m_bKeyNameLo;
    return g_KeyValuesSym_141F105C0.vtable->String(&g_KeyValuesSym_141F105C0, sym);
}

static FORCEINLINE int KV_GetInt(KeyValues* kv, const char* keyName, int defaultValue)
{
    KeyValues* dat = KV_FindKey_1404744E0(kv, keyName, false);
    if (dat)
    {
        switch (dat->m_iDataType)
        {
        case 1:
            return Crt_atoi_1411ADD80(dat->m_sValue);
        case 3:
            return static_cast<int>(dat->m_flValue);
        case 5:
            return Crt_wtoi_1411ADD54(dat->m_pwsValue);
        case 7:
            return 0;
        default:
            return dat->m_iValue;
        }
    }
    return defaultValue;
}

static FORCEINLINE void* FindAsset(const char* path)
{
    void* (*fn)(const char*) = (reinterpret_cast<uintptr_t>(path) & 3) ? Asset_FindUnaligned_14046CD70 : Asset_FindAligned_14046CD60;
    return fn(path);
}

static FORCEINLINE u32 HashString(const char* str)
{
    u32 (*fn)(const char*) = (reinterpret_cast<uintptr_t>(str) & 3) ? Hash_Unaligned_14046CC50 : Hash_Aligned_14046CB70;
    return fn(str);
}
}

// @decomp va=0x1408e7bb0 symbol=UiDatas_Parse_1408E7BB0 status=cleaned name=sub_1408e7bb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void UiDatas_Parse_1408E7BB0(UiAssetOwner* self, KeyValues* kv)
{
    KeyValues* root = KV_FindKey_1404744E0(kv, "UiDatas", false);
    if (!root)
        return;

    self->m_nUiDataCount = 0;
    for (KeyValues* sub = root->m_pSub; sub; sub = sub->m_pPeer)
    {
        if (static_cast<u32>(self->m_nUiDataCount) >= 32)
        {
            Script_Error_1408DDB70("\nParsing weapon info for: %s;\n Too many UIDatas. Max is %d.", self->m_szName, 32);
            break;
        }

        UiDataEntry* entry = &self->m_UiDatas[self->m_nUiDataCount++];
        entry->m_nNameOff = UiData_AddString_1408E3230(self, KV_GetName(sub));

        char* uiPath = const_cast<char*>(TempFmt_140437B60("%s", KV_GetString_140474AE0(sub, "ui", "")));
        if (!*uiPath)
        {
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it is missing \"ui\" to tell it what ui to use.\n",
                KV_GetName(sub),
                self->m_szName);
            continue;
        }

        TempAppend_140437D00(".rpak");
        for (char* p = uiPath; *p; ++p)
        {
            if (*p == '/' || *p == '\\')
                *p = '\\';
        }

        void* assetHandle = FindAsset(uiPath);
        void* asset = !assetHandle ? nullptr : Asset_GetData_140442170(assetHandle);
        entry->m_pAsset = asset;
        if (!asset)
        {
            const char* keyName = KV_GetName(sub);
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it couldn't load ui asset \"%s\".\n",
                keyName,
                self->m_szName,
                uiPath);
            continue;
        }

        entry->m_nMeshOff = UiData_AddString_1408E3230(self, KV_GetString_140474AE0(sub, "mesh", ""));
        entry->m_nAttachOff = UiData_AddString_1408E3230(self, KV_GetString_140474AE0(sub, "attach", ""));
        entry->m_bDrawCloaked = KV_GetInt(sub, "draw_cloaked", 1) != 0;

        if (!entry->m_nMeshOff && !entry->m_nAttachOff)
        {
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it is missing \"attach\" and \"mesh\" to tell it where to go.\n",
                KV_GetName_140473320(sub),
                self->m_szName);
            continue;
        }

        if (entry->m_nMeshOff && entry->m_nAttachOff)
        {
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it has both \"attach\" and \"mesh\" to tell it where to go.\n",
                KV_GetName_140473320(sub),
                self->m_szName);
            continue;
        }

        entry->m_nMeshHash = 0;
        if (entry->m_nMeshOff)
            entry->m_nMeshHash = HashString(self->m_szStrings + entry->m_nMeshOff);

        int argCount = UiData_ParseArgs_1408E7670(self, KV_FindKey_1404744E0(sub, "Args", false));
        entry->m_nArgStart = static_cast<u16>(self->m_nArgCount);
        entry->m_nArgCount = static_cast<u16>(argCount);
        self->m_nArgCount += argCount;
    }
}
