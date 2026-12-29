// Squirrel bindings returning client entities and NPCs within a given team, filter, and radius.
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct Npc
{
    void** methods;
    byte fields[0x518 - 8];
    const char* name;
    byte pad[0x730 - 0x520];
    bool hidden;
    byte pad2[0x1a38 - 0x731];
    int subclass;
};
struct List
{
    Npc** entries;
    s64 capacity, grow;
    int count;
};
struct Vector { float x, y, z; };
extern "C" List g_Npcs_14231EB30;
extern "C" List g_Entities_14233FEF8;
extern "C" bool Matches_14082D8A0(int, int);
extern "C" byte names_1647CCF48[];
extern "C" const char* Intern_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(Npc*);
extern "C" void Append_1410621F0(VM*, int);

extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void TypeName_14109AED0(VM*, Value*, Value*);
extern "C" int ScriptError_1410833A0(VM*, const char*, ...);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        TypeName_14109AED0(vm, arg, &type);
        ScriptError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


}

// @decomp va=0x1408cdc00 symbol=EntitiesInRange_1408CDC00 status=cleaned name=EntitiesInRange subsys=client_entities
extern "C" DECOMP_NOINLINE int EntitiesInRange_1408CDC00(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    // The script bindings require numeric team, filter and radius arguments.
    int team, filter;
    if (vm->args[2].type & 0x4000000)
        team = vm->args[2].type == 0x5000004 ? int(vm->args[2].number) : vm->args[2].integer;
    if (vm->args[3].type & 0x4000000)
        filter = vm->args[3].type == 0x5000004 ? int(vm->args[3].number) : vm->args[3].integer;
    Vector* origin = vm->args[4].type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&vm->args[4]) + 4) : nullptr;
    float radius;
    if (vm->args[5].type & 0x4000000)
        radius = vm->args[5].type == 0x5000002 ? float(vm->args[5].integer) : vm->args[5].number;
    float distance = radius * radius;
    NewArray_141062040(vm, 0);
    auto** cursor = g_Entities_14233FEF8.count ? g_Entities_14233FEF8.entries : nullptr;
    int match = strcmp(name, "any");
    auto key = Intern_14047BD30(names_1647CCF48, name);
    if (!key)
        return 1;
    for (int i = 0; i < g_Entities_14233FEF8.count; ++i, ++cursor)
    {
        Npc* entity = *cursor;
        int id = reinterpret_cast<int(*)(Npc*)>(entity->methods[88])(entity);
        if (team > -1 && team != id)
            continue;
        if (filter > -1 && !Matches_14082D8A0(filter, id))
            continue;
        if (match && key != entity->name)
            continue;
        if (radius > 0.0f)
        {
            auto* location = reinterpret_cast<Vector*(*)(Npc*)>(entity->methods[8])(entity);
            Vector delta;
            delta.x = location->x - origin->x;
            _ReadBarrier();
            delta.y = location->y - origin->y;
            delta.z = location->z - origin->z;
            if (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z > distance)
                continue;
        }
        if (Value* instance = GetInstance_1407D9330(entity))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x1408cd510 symbol=NpcsInRange_1408CD510 status=cleaned name=NpcsInRange subsys=client_entities
extern "C" DECOMP_NOINLINE int NpcsInRange_1408CD510(VM* vm)
{
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    // The script bindings require numeric team, filter and radius arguments.
    int team, filter;
    if (vm->args[2].type & 0x4000000)
        team = vm->args[2].type == 0x5000004 ? int(vm->args[2].number) : vm->args[2].integer;
    if (vm->args[3].type & 0x4000000)
        filter = vm->args[3].type == 0x5000004 ? int(vm->args[3].number) : vm->args[3].integer;
    Vector* origin = vm->args[4].type == 0x40000 ? reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&vm->args[4]) + 4) : nullptr;
    float radius;
    if (vm->args[5].type & 0x4000000)
        radius = vm->args[5].type == 0x5000002 ? float(vm->args[5].integer) : vm->args[5].number;
    float distance = radius * radius;
    NewArray_141062040(vm, 0);
    auto** cursor = g_Npcs_14231EB30.count > 0 ? g_Npcs_14231EB30.entries : nullptr;
    int match = strcmp(name, "any");
    auto key = Intern_14047BD30(names_1647CCF48, name);
    for (int i = 0; i < g_Npcs_14231EB30.count; ++i, ++cursor)
    {
        Npc* entity = *cursor;
        if (entity->hidden)
            continue;
        int id = reinterpret_cast<int(*)(Npc*)>(entity->methods[88])(entity);
        if (team > -1 && team != id)
            continue;
        if (filter > -1 && !Matches_14082D8A0(filter, id))
            continue;
        if (match && key != entity->name)
            continue;
        if (radius > 0.0f)
        {
            auto* location = reinterpret_cast<Vector*(*)(Npc*)>(entity->methods[8])(entity);
            Vector delta;
            delta.x = location->x - origin->x;
            _ReadBarrier();
            delta.y = location->y - origin->y;
            delta.z = location->z - origin->z;
            if (delta.x*delta.x + delta.y*delta.y + delta.z*delta.z > distance)
                continue;
        }
        if (Value* instance = GetInstance_1407D9330(entity))
        {
            Value value = *instance;
            RefCounted* object = value.object;
            u32 refs = value.type & 0x08000000;
            if (refs)
                ++object->refs;
            const u32 index = vm->top++;
            Value* slot = vm->stack + index;
            if (refs)
                ++object->refs;
            ReplaceSlot(*slot, value);
            if (refs && !--object->refs)
                object->Release();
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
