// Server script bindings collecting players, linked entities, and active entities into arrays.
#include "vscript/script_instance.h"

namespace ScriptEntityList
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" EntityList g_entities_165C19898;
extern "C" EntityList g_players_1657894A8;
extern "C" u8* g_globals_14D4EC368;
extern "C" void PushObject_141065150(VM*, Value*);

struct Slot
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Slot g_slots_14241F1A8[];

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = GetInstance_140B5EB70(entity);
    if (!instance)
        return;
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
using namespace ScriptEntityList;

// @decomp va=0x140c7e890 symbol=SQ_CollectPlayers_140C7E890 status=cleaned name=SQ_CollectPlayers subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollectPlayers_140C7E890(VM* vm)
{
    NewArray_141062040(vm, 0);
    for (int i = 1; i <= *reinterpret_cast<int*>(g_globals_14D4EC368 + 0x38); ++i)
    {
        if (short(i) == -1)
            continue;
        u8* data = *reinterpret_cast<u8**>(g_globals_14D4EC368 + 0x78);
        u8* entity = reinterpret_cast<u8**>(data + 0x3c040)[short(i)];
        using Check = bool (*)(u8*);
        if (entity && (*reinterpret_cast<Check**>(entity))[0x2e8 / 8](entity)
            && (*reinterpret_cast<Check**>(entity))[0x2e8 / 8](entity))
            Append(vm, entity);
    }
    return Finish(vm, 1);
}

// @decomp va=0x140c7fc40 symbol=SQ_CollectLinkedEntities_140C7FC40 status=cleaned name=SQ_CollectLinkedEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollectLinkedEntities_140C7FC40(VM* vm)
{
    NewArray_141062040(vm, 0);
    int count = g_entities_165C19898.count;
    for (int i = 0; i < count; ++i)
    {
        u8* owner = g_entities_165C19898.items[i];
        if (!(u8(~owner[0x230]) & 1))
            continue;
        u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0xd00));
        if (!entity || !(u8(~entity[0x230]) & 1) || *reinterpret_cast<int*>(entity + 0x594) == 1 || entity[0x499])
            continue;
        if (Value* instance = GetInstance_140B5EB70(entity))
        {
            alignas(16) Value copy = *instance;
            PushObject_141065150(vm, &copy);
            Append_1410621F0(vm, -2);
        }
    }
    return Finish(vm, 1);
}

// @decomp va=0x140c7fe40 symbol=SQ_CollectEntities_140C7FE40 status=cleaned name=SQ_CollectEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollectEntities_140C7FE40(VM* vm)
{
    NewArray_141062040(vm, 0);
    int count = g_entities_165C19898.count;
    for (int i = 0; i < count; ++i)
    {
        u8* entity = g_entities_165C19898.items[i];
        if (u8(~entity[0x230]) & 1)
            Append(vm, entity);
    }
    return Finish(vm, 1);
}

// @decomp va=0x140c7ffc0 symbol=SQ_CollectActiveEntities_140C7FFC0 status=cleaned name=SQ_CollectActiveEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollectActiveEntities_140C7FFC0(VM* vm)
{
    NewArray_141062040(vm, 0);
    u8** items = g_players_1657894A8.count > 0 ? g_players_1657894A8.items : nullptr;
    for (int i = 0; i < g_players_1657894A8.count; ++i)
    {
        u8* entity = items[i];
        if (entity[0x499] == 0 && *reinterpret_cast<int*>(entity + 0x594) != 1)
            Append(vm, entity);
    }
    return Finish(vm, 1);
}

extern "C" bool MatchesGroup_140BB6920(int filter, int state);

// @decomp va=0x140c5b7d0 symbol=SQ_CollectLinkedEntities_140C5B7D0 status=cleaned name=SQ_CollectLinkedEntitiesByState subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_CollectLinkedEntities_140C5B7D0(VM* vm, int filter, bool useGroup)
{
    NewArray_141062040(vm, 0);
    s32 count = g_entities_165C19898.count;
    for (s32 i = 0; i < count; ++i)
    {
        u8* owner = g_entities_165C19898.items[i];
        if (!(u8(~owner[0x230]) & 1))
            continue;
        u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0xd00));
        if (!entity || !(u8(~entity[0x230]) & 1))
            continue;
        const s32 state = *reinterpret_cast<s32*>(entity + 0x594);
        bool matches;
        if (useGroup)
            matches = MatchesGroup_140BB6920(filter, state);
        else if (filter == -1)
            matches = true;
        else if (filter == -2)
            matches = state != 1;
        else
            matches = filter == state;
        if (!matches || entity[0x499] != 0)
            continue;
        if (Value* instance = GetInstance_140B5EB70(entity))
        {
            alignas(16) Value copy = *instance;
            PushObject_141065150(vm, &copy);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
