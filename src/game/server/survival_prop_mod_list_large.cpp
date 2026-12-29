// Server survival prop script mod array builder.
#include "vscript/script_instance.h"

namespace SurvivalProp
{
using namespace ScriptBinding;
struct Prop
{
    u8 reserved[0x58];
    short index;
    u8 pad5a[0x11fc - 0x5a];
    int weapon;
    u32 mods;
    u16 definition;
};

struct Mod
{
    short index;
    u8 reserved[6];
};

struct Weapon
{
    u8 reserved[0x2450];
    Mod mods[0x2100 / 8];
    u32 count;
};

struct Entry
{
    u8 reserved[16];
    Weapon* info;
};

struct Globals
{
    u8 reserved[0x78];
    short* flags;
};

extern Entry* g_weapons; // 0x142391238
extern const char** g_modNames; // 0x165c4d1b8
extern Globals* g_globals; // 0x14d4ec368
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" void NewArray_141062040(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
extern "C" void PushAsset_141061A50(VM*, const char*, int);
extern "C" bool GetMask_140C77A30(VM*, int, Weapon*, u32*);
extern "C" const char* WeaponName_140C0FC20(Prop*);
}

using namespace SurvivalProp;

// @decomp va=0x140c0fdd0 symbol=SurvivalProp_GetMods_140C0FDD0 status=cleaned name=SurvivalProp_GetMods subsys=server_and_world
extern "C" DECOMP_NOINLINE int SurvivalProp_GetMods_140C0FDD0(Prop* self, VM* vm)
{
    NewArray_141062040(vm, 0);
    if (self->weapon == 255)
    {
        ScriptError_1408DDB70("Attempted to perform GetMods on a survival prop with no weapon name. Make sure to call SetWeaponName on the prop");
        return 1;
    }
    Weapon* info = g_weapons[self->definition].info;
    for (size_t i = 0; i < info->count; ++i)
    {
        if (self->mods & (1u << i))
        {
            PushAsset_141061A50(vm, g_modNames[info->mods[i].index], -1);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
