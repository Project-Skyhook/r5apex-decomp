#include "vscript/script_variant.h"
#include <intrin.h>

namespace ScriptWeaponMods
{
using ScriptCallback::Variant;
using ScriptCallback::ScriptCall_141055BF0;
using ScriptCallback::g_ServerVM_14D4EA680;

struct Globals
{
    byte pad[0x3c];
    int mode;
    byte gap[0x38];
    struct Table
    {
        byte pad[0x40];
        short dirty[0x8000];
    }* table;
};
extern "C" Globals* g_Globals_14D4EC368;
struct Weapon
{
    byte pad[0x58];
    short index;
    byte gap[0x120c - 0x5a];
    u32 mods;
    u32 selected;
    byte gap2[0x1228 - 0x1214];
    const char* data;
    byte gap3[8];
    byte settings[1];

    FORCEINLINE void Set(u32& field, u32 mask)
    {
        if (field != mask)
        {
            if (index != -1)
                _InterlockedOr16(&g_Globals_14D4EC368->table->dirty[index], 0x200);
            field = mask;
        }
    }
};
extern "C" void* g_ChooseMod_141725FD8;
extern "C" void* GetScriptInstance_140B5EB70(void*);
extern "C" bool FindMod_140C77910(const char*, const char*, int*);
extern "C" bool ApplyMods_140C76CE0(u32, const char*, byte*, bool, bool, u32);

// @decomp va=0x140fb11b0 size=469 symbol=ChooseWeaponMod_140FB11B0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ChooseWeaponMod_140FB11B0(Weapon* self, void* source, void* target)
{
    Variant result;
    result.flags = 0;
    result.kind = 0;
    result.object = nullptr;
    void* callback = g_ChooseMod_141725FD8;
    if (callback && self->data)
    {
        void* first = source ? GetScriptInstance_140B5EB70(source) : nullptr;
        const char* name = self->data + 6;
        void* second = GetScriptInstance_140B5EB70(target);
        Variant args[3];
        args[0].flags = 0;
        args[0].kind = 35;
        args[1].flags = 0;
        args[1].kind = 35;
        args[2].flags = 0;
        args[2].kind = 34;
        args[0].object = first;
        args[1].object = second;
        args[2].text = name;
        ScriptCall_141055BF0(g_ServerVM_14D4EA680, callback, args, 3, &result, nullptr);
        const char* mod = result.text;
        int index;
        if (mod && *mod && FindMod_140C77910(mod, self->data, &index))
        {
            self->Set(self->selected, 1u << index);
            self->Set(self->mods, self->mods | self->selected);
            ApplyMods_140C76CE0(self->mods, self->data, self->settings, g_Globals_14D4EC368->mode == 3,
                g_Globals_14D4EC368->mode == 2, self->selected);
        }
    }
}
}
