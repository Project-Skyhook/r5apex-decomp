// @decomp-ltcg
#include "vscript/script_instance.h"
#include <intrin.h>

namespace
{
using ScriptBinding::Value;
using ScriptBinding::VM;
using ScriptBinding::SQTypeTag;
struct Entity { void** methods; };
struct Player { byte pad[0x5f08]; byte* data; };
struct Weapon { byte pad[0x1a20]; float range, angle; };
struct Vector { float x, y, z; };
struct Hit
{
    Entity* entity;
    Vector position;
    int index;
    bool visible;
    Vector normal;
    int group;
};
struct Hits { Hit values[10]; s64 count; };
extern "C"
{
    extern SQTypeTag EntityTag_1423A29D0;
    // Keep the generic type-tag argument available to other bindings under LTCG.
    __declspec(dllexport) void* CastServerMeleeObject(VM* vm, const Value* object, SQTypeTag* tag)
    {
        return ScriptBinding::CastType(vm, object, tag);
    }
    extern u32 TypeOffset_1423880E0;
    extern int Type_142395008, Entity_142395048, Position_142394F98, Index_142394FB8;
    extern int Visible_142395028, Normal_142394FD8, Group_142394F78;
    void Warn_1408DDB70(const char*, ...);
    void Eye_140BE1970(Player*, Vector*, bool);
    void Aim_140BE0A20(Player*, Vector*);
    void AngleVectors_14042C150(Vector*, Vector*);
    void Find_140C4B000(Vector*, Vector*, float, float, Player**, int, u32, int, Player*, void*, Hits*);
    void Array_141062040(VM*, int);
    void Table_141063280(VM*, int);
    void PushEntity_140B38340(VM*, Entity*);
    void Field_1410633B0(VM*, int);
    void Vector_141061D30(VM*, Vector*);
    void Integer_141061C70(VM*, int);
    void Bool_141061CD0(VM*, bool);
    void Append_1410621F0(VM*, int);
}
}

static FORCEINLINE int Query(Player* player, Vector& eye, Vector& aim, float range, float angle, VM* vm)
{
    Player* ignore = player;
    Hits hits;
    hits.count = 0;
    Find_140C4B000(&eye, &aim, range, angle * 0.017453292f,
                   &ignore, 1, 0x46404033, 2, player, nullptr, &hits);
    Array_141062040(vm, 0);
    s64 count = hits.count;
    for (int i = 0; i < count; ++i)
    {
        Hit& hit = hits.values[i];
        Table_141063280(vm, Type_142395008);
        PushEntity_140B38340(vm, hit.entity);
        Field_1410633B0(vm, Entity_142395048);
        Vector_141061D30(vm, &hit.position);
        Field_1410633B0(vm, Position_142394F98);
        Integer_141061C70(vm, hit.index);
        Field_1410633B0(vm, Index_142394FB8);
        Bool_141061CD0(vm, hit.visible);
        Field_1410633B0(vm, Visible_142395028);
        Vector_141061D30(vm, &hit.normal);
        Field_1410633B0(vm, Normal_142394FD8);
        Integer_141061C70(vm, hit.group);
        Field_1410633B0(vm, Group_142394F78);
        Append_1410621F0(vm, -2);
    }
    return 1;
}

// @decomp va=0x140c4c730 symbol=FindMeleeTargets_140C4C730 status=cleaned name=PlayerMelee_FindVisibleEntitiesInCone subsys=server_and_world
extern "C" DECOMP_NOINLINE int FindMeleeTargets_140C4C730(VM* vm)
{
    const char* name = "PlayerMelee_FindVisibleEntitiesInCone";
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 3)
    {
        Warn_1408DDB70("%s: Expected two arguments (titanPlayer, meleeWeapon)", name);
        return -1;
    }
    union { Value arg; Vector aim; };
    arg = vm->args[1];
    Entity* entity = static_cast<Entity*>(ScriptBinding::CastType(vm, &arg, &EntityTag_1423A29D0));
    Player* player = reinterpret_cast<Player*>(entity);
    if (!player || !reinterpret_cast<bool (*)(Entity*)>(entity->methods[0x2e8 / 8])(entity))
    {
        Warn_1408DDB70("%s: titanPlayer parameter is not a player entity or null", name);
        return -1;
    }
    int type = *reinterpret_cast<int*>(player->data + TypeOffset_1423880E0);
    if (type != 1 && type != 3)
    {
        Warn_1408DDB70("%s: titanPlayer parameter is not a titan", name);
        return -1;
    }
    arg = vm->args[2];
    entity = static_cast<Entity*>(ScriptBinding::CastType(vm, &arg, &EntityTag_1423A29D0));
    Weapon* weapon = entity ? reinterpret_cast<Weapon* (*)(Entity*)>(entity->methods[0x250 / 8])(entity) : nullptr;
    if (!weapon)
    {
        Warn_1408DDB70("%s: meleeWeapon parameter is not a weapon or null", name);
        return -1;
    }
    Vector eye, angles;
    Eye_140BE1970(player, &eye, true);
    Aim_140BE0A20(player, &angles);
    AngleVectors_14042C150(&angles, &aim);
    return Query(player, eye, aim, weapon->range, weapon->angle, vm);
}
