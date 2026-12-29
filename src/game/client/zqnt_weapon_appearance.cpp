// Client weapons: applies weapon appearance and studio model settings to an entity.
#include "vscript/script_numeric.h"

using ScriptNumeric::VM;

namespace {
struct WeaponInfo;
struct StudioModel {
    byte pad00[0xec];
    int bodygroupCount;
};
struct StudioHeader {
    byte pad00[8];
    StudioModel* model;
};
struct Renderable;
struct RenderMethods {
    void* pad00[0x58 / 8];
    void* (*GetModel)(Renderable*);
};
struct Renderable { RenderMethods* methods; };
struct Animating {
    byte pad00[0x10];
    Renderable renderable;
    byte pad18[0x10e0 - 0x18];
    StudioHeader* studio;
};
struct Entity;
struct EntityMethods {
    void* pad00[0x110 / 8];
    Animating* (*GetAnimating)(Entity*);
};
struct Entity { EntityMethods* methods; };
struct GameMode {
    byte pad00[0x3c];
    int mode;
};
struct ScriptGlobals {
    byte pad00[0x4250];
    VM* vm;
};
struct ScriptInterface {
    byte pad00[0x60];
    ScriptGlobals* globals;
};
struct ScriptContext {
    byte pad00[8];
    ScriptInterface* interface;
};
struct WeaponMods {
    byte pad00[0x1e8];
    uint16 finalIndex;
    byte pad1ea[0x1150 - 0x1ea];
};

extern "C" GameMode* g_GameMode_14171F448;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" WeaponInfo* FindWeaponInfo_1408E3B70(const char*);
extern "C" ScriptContext* GetScriptContext_140C44B60(int);
extern "C" bool ParseWeaponModArray_1408E71A0(VM*, int, WeaponInfo*, uint32*);
extern "C" bool CalcWeaponMods_1408E6440(uint32, WeaponInfo*, WeaponMods*, bool, bool, int);
extern "C" void InitStudioHeader_1407CA870(Animating*);
extern "C" void SetBodygroup_1407CAC60(Animating*, int, int);
extern "C" void ApplyWeaponAppearance_1407E2D90(void*, Animating*, WeaponInfo*, WeaponMods*);
extern "C" void AppearanceChanged_14061A4D0(Animating*);
}

// @decomp va=0x1408b3b60 symbol=ApplyEntityWeaponAppearance status=cleaned name=ApplyEntityWeaponAppearance subsys=client_entities
extern "C" void ApplyEntityWeaponAppearance(Entity* entity, const char* classname, const void* modList) {
    Animating* animating = entity->methods->GetAnimating(entity);
    if (!animating) {
        ScriptError_1408DDB70("Entity does not support bodygroups.\n");
        return;
    }
    WeaponInfo* info = FindWeaponInfo_1408E3B70(classname);
    if (!info)
        ScriptError_1408DDB70("Unrecognized weapon classname '%s'.\n", classname);

    uint32 modMask = 0;
    uint32 selectedMods = 0;
    if (modList) {
        VM* vm = GetScriptContext_140C44B60(0)->interface->globals->vm;
        if (vm->args[3].type != 0x8000040) {
            ScriptError_1408DDB70("third parameter is not an array");
            return;
        }
        if (!ParseWeaponModArray_1408E71A0(vm, 4, info, &modMask)) {
            ScriptError_1408DDB70("Invalid mod list; see console");
            return;
        }
        selectedMods = modMask;
    }
    WeaponMods mods;
    mods.finalIndex = uint16(-1);
    const int mode = g_GameMode_14171F448->mode;
    if (!CalcWeaponMods_1408E6440(selectedMods, info, &mods, mode == 3, mode == 2, 0)) {
        ScriptError_1408DDB70("CalcWeaponMods() failed.");
        return;
    }

    if (!animating->studio && animating->renderable.methods->GetModel(&animating->renderable))
        InitStudioHeader_1407CA870(animating);
    const int count = animating->studio->model->bodygroupCount;
    for (int i = 0; i < count; ++i)
        SetBodygroup_1407CAC60(animating, i, 0);
    ApplyWeaponAppearance_1407E2D90(nullptr, animating, info, &mods);
    AppearanceChanged_14061A4D0(animating);
}
