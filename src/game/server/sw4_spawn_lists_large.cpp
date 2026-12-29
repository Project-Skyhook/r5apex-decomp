// Server collect spawn points and collect team spawn points.
#include "vscript/script_instance.h"

namespace SpawnLists
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    Value value = *instance;
    RefCounted* object = value.object;
    u32 refs = value.type & 0x08000000;
    if (refs)
        ++object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    if (refs)
        ++object->refs;
    ReplaceSlot(*reinterpret_cast<Value*>(address), value);
    if (refs)
    {
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    Append_1410621F0(vm, -2);
}
}
using namespace SpawnLists;


// @decomp va=0x140e19d00 symbol=CollectSpawnPoints_140E19D00 status=cleaned name=CollectSpawnPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE int CollectSpawnPoints_140E19D00(VM* vm, EntityList* list)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < list->count; ++i)
    {
        u8* entity = list->items[i];
        if (!(entity[0x230] & 1))
            Append(vm, entity);
    }
    return 1;
}

// @decomp va=0x140e19e10 symbol=CollectTeamSpawnPoints_140E19E10 status=cleaned name=CollectTeamSpawnPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE int CollectTeamSpawnPoints_140E19E10(VM* vm, EntityList* list)
{
    NewArray_141062040(vm, 0);
    int team = -1;
    const Value& arg = vm->args[1];
    if (arg.type & 0x4000000)
        team = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
    for (int i = 0; i < list->count; ++i)
    {
        u8* entity = list->items[i];
        if (static_cast<s64>(team) != -1 && *reinterpret_cast<int*>(entity + 0x594) != team)
            continue;
        if (!(entity[0x230] & 1))
            Append(vm, entity);
    }
    return 1;
}
