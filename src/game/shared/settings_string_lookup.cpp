// @decomp-flags /d2SSAOptimizerCFG-
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Settings { void* layout; byte* data; };
struct Record { u64 guid; void* info; Settings* settings; void* link; };
struct Assets { byte pad[4096]; Record records[0x40000]; };
struct Field { u16 type, index; u32 offset; };
extern "C" Assets g_AssetTable_16723FB30;
extern "C" const char* g_Types_14131FDF0[];
extern "C" u64 LookupSettings_140FB3590(const char*);
extern "C" Field* WeaponTable_Find_140FB3E00(void*, const char*);

extern "C" void Warning_1408DDB70(const char*, ...);

extern "C" const char* StringOverride_140C8DF20(const char*, u64, u32);
extern "C" const char* ResolveName_1408FEF80(const char*, u64, u32);

// LookupSettings returns a key only after finding a non-null record in this registry.
static FORCEINLINE Settings* Find(u64 guid)
{
    u32 i = guid & 0x3ffff;
    u64 id = g_AssetTable_16723FB30.records[i].guid;
    while (id != guid)
    {
        if (!id)
            return nullptr;
        i = (i + 1) & 0x3ffff;
        id = g_AssetTable_16723FB30.records[i].guid;
    }
    return g_AssetTable_16723FB30.records[i].settings;
}

template<bool Server>
static FORCEINLINE const char* ReadSetting(const char* path, const char* key)
{
    u64 guid = LookupSettings_140FB3590(path);
    if (!guid)
        Warning_1408DDB70("Invalid settings asset \"%s\" (note: must be $\"settings/something.rpak\")", path);
    else
    {
        union { byte* data; u64 addressBits; };
        data = Find(guid)->data;
        Field* field = WeaponTable_Find_140FB3E00(Find(guid)->layout, key);
        if (field)
        {
            u32 offset = field->offset & 0xffffff;
            if (field->type == 5)
            {
                const char* text = *reinterpret_cast<const char**>(data + offset);
                return Server ? StringOverride_140C8DF20(text, guid, offset) : ResolveName_1408FEF80(text, guid, offset);
            }
            Warning_1408DDB70("Setting \"%s\" is not of type %s", key, g_Types_14131FDF0[5]);
        }
        else
            Warning_1408DDB70("Setting \"%s\" does not exist", key);
    }
    return "";
}

template<bool Asset, bool Server>
static FORCEINLINE const char** ReadName(const char** out, const char* path, const char* key)
{
    u64 guid = LookupSettings_140FB3590(path);
    if (!guid)
        Warning_1408DDB70("Invalid settings asset \"%s\" (note: must be $\"settings/something.rpak\")", path);
    else
    {
        union { byte* data; u64 addressBits; };
        data = Find(guid)->data;
        Field* field = WeaponTable_Find_140FB3E00(Find(guid)->layout, key);
        if (field)
        {
            u16 type;
            u32 offset;
            if (Asset)
            {
                type = field->type;
                offset = static_cast<volatile Field*>(field)->offset & 0xffffff;
            }
            else
            {
                offset = field->offset & 0xffffff;
                type = field->type;
            }
            if (Asset ? (u16(type - 6) <= 1) : (type == 5))
            {
                const char* text = *reinterpret_cast<const char**>(data + offset);
                *out = Server ? StringOverride_140C8DF20(text, guid, offset) : ResolveName_1408FEF80(text, guid, offset);
                return out;
            }
            Warning_1408DDB70("Setting \"%s\" is not of type %s", key, g_Types_14131FDF0[Asset ? 7 : 5]);
        }
        else
            Warning_1408DDB70("Setting \"%s\" does not exist", key);
    }
    *out = "";
    return out;
}
}

// @decomp va=0x1408b3530 symbol=ReadAssetName_1408B3530 status=cleaned name=ReadAssetName subsys=client_entities
extern "C" const char** ReadAssetName_1408B3530(const char** out, const char* path, const char* key)
{
    return ReadName<true, false>(out, path, key);
}

// @decomp va=0x1408b3690 symbol=ReadString_1408B3690 status=cleaned name=ReadString subsys=client_entities
extern "C" const char** ReadString_1408B3690(const char** out, const char* path, const char* key)
{
    return ReadName<false, false>(out, path, key);
}

// @decomp va=0x140c47740 symbol=ReadSettingAsset_140C47740 status=cleaned name=ReadSettingAsset subsys=server_and_world
extern "C" const char** ReadSettingAsset_140C47740(const char** out, const char* path, const char* key)
{
    return ReadName<true, true>(out, path, key);
}

// @decomp va=0x140c478a0 symbol=ReadSettingString_140C478A0 status=cleaned name=ReadSettingString subsys=server_and_world
extern "C" const char** ReadSettingString_140C478A0(const char** out, const char* path, const char* key)
{
    return ReadName<false, true>(out, path, key);
}

// @decomp va=0x1408b33b0 symbol=Settings_GetString_1408B33B0 status=cleaned name=Settings_GetString subsys=client_entities
extern "C" const char* Settings_GetString_1408B33B0(const char* path, const char* key)
{
    return ReadSetting<false>(path, key);
}

// @decomp va=0x140c475c0 symbol=Settings_GetString_140C475C0 status=cleaned name=Settings_GetString subsys=server_and_world
extern "C" const char* Settings_GetString_140C475C0(const char* path, const char* key)
{
    return ReadSetting<true>(path, key);
}
