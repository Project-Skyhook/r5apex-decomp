// Server read weapon setting.
#include "tier0/platform.h"

namespace WeaponSettings
{
struct Field
{
    const char* name;
    u8 pad[12];
    u16 offset;
};
struct KeyValues;
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" int Resolve_1408DFF40(const char*);
extern "C" int Resolve_1408DFE40(const char*);
extern "C" int Resolve_1408DFEC0(const char*);
extern "C" int Resolve_1408DFDB0(const char*);
extern "C" int Resolve_1408E1CE0(const char*);
extern "C" int ParseFlags_140C71530(u16, const char*, const char*, const char*);
extern "C" int g_defaultFlags_14D4E6F60;
extern "C" void Warning_140464C60(const char*, ...);

template<int (*Resolve)(const char*)>
static FORCEINLINE void ReadEnum(KeyValues* data, Field* field, u8* dest)
{
    int& out = *reinterpret_cast<int*>(dest + field->offset);
    const char* value = GetString_140474AE0(data, field->name, "");
    out = Resolve(value);
    if (*value && out < 0)
        Warning_140464C60("Weapon has unknown \"%s\" setting \"%s\"\n", field->name, value);
}
}
using namespace WeaponSettings;

// @decomp va=0x140c75290 symbol=ReadWeaponSetting_140C75290 status=cleaned name=ReadWeaponSetting subsys=server_and_world
extern "C" DECOMP_NOINLINE void ReadWeaponSetting_140C75290(
    u16 id, KeyValues* data, Field* field, u8* dest, const char* weapon)
{
    switch (id)
    {
    case 125:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        if (*value)
        {
            out = Resolve_1408E1CE0(value);
            if (out < 0)
                Warning_140464C60("Weapon has invalid \"%s\" setting \"%s\"\n", field->name, value);
        }
        else
            out = 0;
        break;
    }
    case 144:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_140C71530(144, value, weapon, field->name);
        break;
    }
    case 145:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_140C71530(144, value, weapon, field->name);
        if (!out)
            out = g_defaultFlags_14D4E6F60;
        break;
    }
    case 146:
    {
        int& out = *reinterpret_cast<int*>(dest + field->offset);
        const char* value = GetString_140474AE0(data, field->name, "");
        out = ParseFlags_140C71530(146, value, weapon, field->name);
        break;
    }
    case 207:
    case 391:
        ReadEnum<Resolve_1408DFF40>(data, field, dest);
        break;
    case 211:
        ReadEnum<Resolve_1408DFE40>(data, field, dest);
        break;
    case 407:
    case 408:
    case 412:
        ReadEnum<Resolve_1408DFDB0>(data, field, dest);
        break;
    case 418:
        ReadEnum<Resolve_1408DFEC0>(data, field, dest);
        break;
    }
}
