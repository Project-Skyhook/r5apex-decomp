// Parses UiData%u subkeys for a weapon or model descriptor and loads referenced UI assets.
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct KeyValues
{
    byte pad_00[0x03];
    byte m_bKeyNameLo;   // +0x03
    byte pad_04[0x24];
    byte type, reserved;
    u16 m_nKeyNameHi;    // +0x2a
    KeyValues* next;
    KeyValues* child;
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
    byte pad_00[0x02];
    u16 m_nAttachOff;    // +0x02
    u16 m_nMeshOff;      // +0x04
    byte pad_06[0x02];
    u32 m_nMeshHash;     // +0x08
    u16 m_nArgStart;     // +0x0c
    u16 m_nArgCount;     // +0x0e
    void* m_pAsset;      // +0x10
};

struct ArgRange { u16 start, count; };
struct UiAssetOwner
{
    byte pad_00[0x06];
    char m_szName[0x6de]; // +0x06
    char m_szStrings[0x569a8]; // +0x6e4
    int m_nArgCount;      // +0x5708c
    UiDataEntry m_UiData[32]; // +0x57090
    byte reserved[0x57994 - 0x57390];
    // Crosshair definitions have room for four asset sections in addition to defaults.
    ArgRange defaults, ranges[4];
    void* assets[4];
    float spread[4];
};

extern "C" SymbolTable g_KeyValuesSym_141F105C0;

extern "C" float KV_GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" const char* TempFmt_140437B60(const char* fmt, ...);
extern "C" void TempAppend_140437D00(const char* str);
extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* name, bool create);
extern "C" const char* KV_GetString_140474AE0(KeyValues* kv, const char* name, const char* defVal);
extern "C" void Log_Warn_140464C60(const char* fmt, ...);
extern "C" void* Asset_FindAligned_14046CD60(const char* path);
extern "C" void* Asset_FindUnaligned_14046CD70(const char* path);
extern "C" void* Asset_GetData_140442170(void* handle);
extern "C" u16 UiData_AddString_1408E3230(UiAssetOwner* self, const char* str);
extern "C" u32 Hash_Aligned_14046CB70(const char* str);
extern "C" u32 Hash_Unaligned_14046CC50(const char* str);
extern "C" int UiData_ParseArgs_1408E7670(UiAssetOwner* self, KeyValues* argsKv);

static FORCEINLINE const char* KV_GetName(KeyValues* kv)
{
    u32 sym = (static_cast<u32>(kv->m_nKeyNameHi) << 8) | kv->m_bKeyNameLo;
    return g_KeyValuesSym_141F105C0.vtable->String(&g_KeyValuesSym_141F105C0, sym);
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

static FORCEINLINE void* LoadUiAsset(char* uiPath)
{
    TempAppend_140437D00(".rpak");
    for (char* p = uiPath; *p; ++p)
    {
        if (*p == '/' || *p == '\\')
            *p = '\\';
    }

    void* assetHandle = FindAsset(uiPath);
    return !assetHandle ? nullptr : Asset_GetData_140442170(assetHandle);
}

static FORCEINLINE void ParseRange(UiAssetOwner* const& self, ArgRange& range, KeyValues* args)
{
    int count = UiData_ParseArgs_1408E7670(self, args);
    range.start = static_cast<u16>(self->m_nArgCount);
    range.count = static_cast<u16>(count);
    self->m_nArgCount += count;
}

static FORCEINLINE KeyValues* FirstSection(KeyValues* child)
{
    while (child && child->type)
        child = child->next;
    return child;
}

// @decomp va=0x1408e7930 symbol=ParseCrosshairData_1408E7930 status=cleaned name=ParseCrosshairData subsys=client_entities
extern "C" DECOMP_NOINLINE void ParseCrosshairData_1408E7930(UiAssetOwner* self, KeyValues* kv)
{
    KeyValues* root = KV_FindKey_1404744E0(kv, "RUI_CrosshairData", false);
    if (!root)
        return;
    KeyValues* defaults = KV_FindKey_1404744E0(root, "DefaultArgs", false);
    ParseRange(self, self->defaults, defaults);
    int i = 0;
    for (auto* section = FirstSection(root->child); PointerOps::ThroughSimd(section);
         section = section ? FirstSection(section->next) : nullptr)
    {
        if (section == defaults || !section)
            continue;

        char* uiPath = const_cast<char*>(TempFmt_140437B60("%s", KV_GetString_140474AE0(section, "ui", "")));
        if (!*uiPath)
        {
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it is missing \"ui\" to tell it what ui to use.\n",
                KV_GetName(section),
                self->m_szName);
            continue;
        }

        void* asset = LoadUiAsset(uiPath);
        self->assets[i] = asset;
        if (!asset)
        {
            const char* keyName = KV_GetName(section);
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it couldn't load ui asset \"%s\".\n",
                keyName,
                self->m_szName,
                uiPath);
            continue;
        }

        ArgRange& range = self->ranges[i];
        self->spread[i] = KV_GetFloat_140474A20(section, "base_spread", 0.0f);
        ParseRange(self, range, KV_FindKey_1404744E0(section, "Args", false));
        ++i;
    }
}

// @decomp va=0x1408e7f20 symbol=UiData_Parse_1408E7F20 status=cleaned name=UiData_Parse subsys=client_entities
extern "C" DECOMP_NOINLINE void UiData_Parse_1408E7F20(UiAssetOwner* self, KeyValues* kv)
{
    ParseCrosshairData_1408E7930(self, kv);

    for (u32 i = 0; i < 32; ++i)
    {
        UiDataEntry* entry = &self->m_UiData[i];
        KeyValues* section = KV_FindKey_1404744E0(kv, TempFmt_140437B60("UiData%u", i + 1), false);
        if (!section)
            continue;

        char* uiPath = const_cast<char*>(TempFmt_140437B60("%s", KV_GetString_140474AE0(section, "ui", "")));
        if (!*uiPath)
        {
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it is missing \"ui\" to tell it what ui to use.\n",
                KV_GetName(section),
                self->m_szName);
            continue;
        }

        void* asset = LoadUiAsset(uiPath);
        entry->m_pAsset = asset;
        if (!asset)
        {
            const char* keyName = KV_GetName(section);
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it couldn't load ui asset \"%s\".\n",
                keyName,
                self->m_szName,
                uiPath);
            continue;
        }

        entry->m_nMeshOff = UiData_AddString_1408E3230(self, KV_GetString_140474AE0(section, "mesh", ""));
        entry->m_nAttachOff = UiData_AddString_1408E3230(self, KV_GetString_140474AE0(section, "attach", ""));

        if (!entry->m_nMeshOff && !entry->m_nAttachOff)
        {
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it is missing \"attach\" and \"mesh\" to tell it where to go.\n",
                KV_GetName(section),
                self->m_szName);
            continue;
        }

        if (entry->m_nMeshOff && entry->m_nAttachOff)
        {
            Log_Warn_140464C60(
                "Can't parse ui data '%s' for '%s', because it has both \"attach\" and \"mesh\" to tell it where to go.\n",
                KV_GetName(section),
                self->m_szName);
            continue;
        }

        entry->m_nMeshHash = 0;
        if (entry->m_nMeshOff)
            entry->m_nMeshHash = HashString(self->m_szStrings + entry->m_nMeshOff);

        int argCount = UiData_ParseArgs_1408E7670(self, KV_FindKey_1404744E0(section, "Args", false));
        entry->m_nArgStart = static_cast<u16>(self->m_nArgCount);
        entry->m_nArgCount = static_cast<u16>(argCount);
        self->m_nArgCount += argCount;
    }
}
