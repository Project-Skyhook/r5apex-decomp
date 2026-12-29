// Server push weapon setting.
#include "tier0/platform.h"

namespace WeaponScript
{
struct VM;
struct Field
{
    const char* name;
    u8 pad[8];
    u8 type;
    u8 gap[3];
    u16 offset;
    u8 tail[10];
};
extern "C" Field g_fields_165C41D60[];
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void PushInteger_141061C70(VM*, int);
extern "C" void PushFloat_141061DA0(VM*, float);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
extern "C" void PushVector_141061D30(VM*, const float*);

static DECOMP_NOINLINE const char* TypeName_140C739D0(u8 type)
{
    switch (type)
    {
    case 2: return "float";
    case 1: return "int";
    case 8: return "enum";
    case 3: return "bool";
    case 4: return "string";
    case 5: return "asset";
    case 6: return "vector";
    case 7: return "weapon_string";
    case 9: return "<special>";
    default: return "";
    }
}
}
using namespace WeaponScript;

// @decomp va=0x140c73a70 symbol=PushWeaponSetting_140C73A70 status=cleaned name=PushWeaponSetting subsys=server_and_world
extern "C" DECOMP_NOINLINE bool PushWeaponSetting_140C73A70(
    VM* vm, void*, int index, const u8* settings, u8 expected)
{
    if (index <= 0 || index >= 984)
    {
        Error_1408DDB70("Invalid weapon setting index #%d.", index);
        return false;
    }
    const Field& field = g_fields_165C41D60[index];
    if (expected && expected != field.type)
    {
        Error_1408DDB70("Weapon setting '%s' is type %s, not %s.\n",
                        field.name, TypeName_140C739D0(field.type), TypeName_140C739D0(expected));
        return false;
    }
    switch (field.type)
    {
    case 1:
    case 8:
        PushInteger_141061C70(vm, *reinterpret_cast<const int*>(settings + field.offset));
        return true;
    case 2:
        PushFloat_141061DA0(vm, *reinterpret_cast<const float*>(settings + field.offset));
        return true;
    case 3:
        PushBool_141061CD0(vm, settings[field.offset]);
        return true;
    case 4:
        PushString_141061A50(vm, *reinterpret_cast<const char* const*>(settings + field.offset), -1);
        return true;
    case 5:
        PushAsset_141061B50(vm, *reinterpret_cast<const char* const*>(settings + field.offset), -1);
        return true;
    case 6:
        PushVector_141061D30(vm, reinterpret_cast<const float*>(settings + field.offset));
        return true;
    case 7:
        Error_1408DDB70("Unhandled wpn-str-type mod setting \"%s\". Code will need to specifically support this type.", field.name);
        return false;
    case 9:
        Error_1408DDB70("Unhandled special-type mod setting \"%s\". Code will need to specifically support this type.", field.name);
        return false;
    default:
        return false;
    }
}
