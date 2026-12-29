// Server set weapon body groups.
#include "tier0/platform.h"

namespace ScriptBodyGroups
{
struct ModelHeader { u8 pad[0xec]; int bodyParts; };
struct Studio { void* pad; ModelHeader* header; };
struct Animating
{
    u8 pad[0xde];
    short modelIndex;
    u8 gap[0xef8];
    Studio* studio;
};
struct Entity;
struct Methods
{
    void* pad[49];
    Animating* (*AsAnimating)(Entity*);
};
struct Entity { Methods* methods; };
struct ModelInfo;
struct ModelMethods
{
    void* pad;
    void* (*GetModel)(ModelInfo*, int);
};
struct ModelInfo { ModelMethods* methods; };
struct Globals { u8 pad[0x3c]; int mode; };
struct Args { u8 pad[0x30]; int thirdType; };
struct VM { u8 pad[0x58]; Args* args; };
struct Shared { u8 pad[0x4250]; VM* current; };
struct ScriptVM { u8 pad[0x60]; Shared* shared; };
struct Script { void* pad; ScriptVM* vm; };
struct WeaponInfo;
struct WeaponMods
{
    u8 pad[0x1e8];
    u16 index;
    u8 gap[0x1150 - 0x1ea];
};

extern "C" ModelInfo* g_models_14D4EC360;
extern "C" Globals* g_globals_14D4EC368;
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" WeaponInfo* FindWeapon_140C72F60(const char*);
extern "C" Script* GetScript_140C44B60(int);
extern "C" bool ParseMods_140C77A30(VM*, int, WeaponInfo*, u32*);
extern "C" bool CalcWeaponMods_140C76CE0(u32, WeaponInfo*, WeaponMods*, bool, bool, int);
extern "C" void LoadStudio_140B4F170(Animating*);
extern "C" void SetBodyGroup_140B4F520(Animating*, int, int);
extern "C" void ApplyBodyGroups_140B69A90(Animating*, Animating*, WeaponInfo*, WeaponMods*);

static FORCEINLINE Studio* GetStudio(Animating* entity)
{
    if (!entity->studio && g_models_14D4EC360->methods->GetModel(g_models_14D4EC360, entity->modelIndex))
        LoadStudio_140B4F170(entity);
    Studio* studio = entity->studio;
    return studio && studio->header ? studio : nullptr;
}
}
using namespace ScriptBodyGroups;

// @decomp va=0x140c47cd0 symbol=SetWeaponBodyGroups_140C47CD0 status=cleaned name=SetWeaponBodyGroups subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetWeaponBodyGroups_140C47CD0(
    Entity* entity, const char* weapon, void* mods)
{
    Animating* anim = entity->methods->AsAnimating(entity);
    if (!anim)
    {
        ReportError_1408DDB70("Entity does not support bodygroups.\n");
        return;
    }
    WeaponInfo* info = FindWeapon_140C72F60(weapon);
    if (!info)
        ReportError_1408DDB70("Unrecognized weapon classname '%s'.\n", weapon);

    u32 mask = 0;
    if (mods)
    {
        VM* vm = GetScript_140C44B60(0)->vm->shared->current;
        if (vm->args->thirdType != 0x08000040)
        {
            ReportError_1408DDB70("third parameter is not an array");
            return;
        }
        if (!ParseMods_140C77A30(vm, 4, info, &mask))
        {
            ReportError_1408DDB70("Invalid mod list; see console");
            return;
        }
    }

    WeaponMods settings;
    settings.index = 0xffff;
    int mode = g_globals_14D4EC368->mode;
    if (!CalcWeaponMods_140C76CE0(mask, info, &settings, mode == 3, mode == 2, 0))
    {
        ReportError_1408DDB70("CalcWeaponMods() failed.");
        return;
    }
    int count = GetStudio(anim)->header->bodyParts;
    for (int i = 0; i < count; ++i)
        SetBodyGroup_140B4F520(anim, i, 0);
    ApplyBodyGroups_140B69A90(nullptr, anim, info, &settings);
}
