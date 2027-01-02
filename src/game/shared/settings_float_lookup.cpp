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

extern "C" void OverrideClient_1409EF160(Settings*, u32, size_t, void*);
extern "C" void OverrideServer_140FB39C0(Settings*, u32, size_t, void*);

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

template<class T, int Type, bool Server>
static FORCEINLINE T ReadNumber(const char* path, const char* key, T fallback, T& value)
{
    u64 guid = LookupSettings_140FB3590(path);
    if (!guid)
    {
        Warning_1408DDB70("Invalid settings asset \"%s\" (note: must be $\"settings/something.rpak\")", path);
        return fallback;
    }
    {
        union { byte* data; u64 addressBits; };
        data = Find(guid)->data;
        Field* field = WeaponTable_Find_140FB3E00(Find(guid)->layout, key);
        if (field)
        {
            u32 offset = field->offset & 0xffffff;
            if (field->type == Type)
            {
                value = *reinterpret_cast<const T*>(data + offset);
                auto* asset = Find(guid);
                if (Server)
                    OverrideServer_140FB39C0(asset, offset, sizeof(T), &value);
                else
                    OverrideClient_1409EF160(asset, offset, sizeof(T), &value);
                return value;
            }
            Warning_1408DDB70("Setting \"%s\" is not of type %s", key, g_Types_14131FDF0[Type]);
        }
        else
            Warning_1408DDB70("Setting \"%s\" does not exist", key);
    }
    return fallback;
}
}

// @decomp va=0x1408ed100 symbol=ReadSettingFloat_1408ED100 status=cleaned name=ReadSettingFloat subsys=client_entities
extern "C" DECOMP_NOINLINE float ReadSettingFloat_1408ED100(const char* path, const char* key, float fallback)
{
    float value;
    return ReadNumber<float, 2, false>(path, key, fallback, value);
}

// @decomp va=0x140c7d420 symbol=ReadSettingFloat_140C7D420 status=cleaned name=ReadSettingFloat subsys=server_and_world
extern "C" DECOMP_NOINLINE float ReadSettingFloat_140C7D420(const char* path, const char* key, float fallback)
{
    float value;
    return ReadNumber<float, 2, true>(path, key, fallback, value);
}
