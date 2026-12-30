// Client script bindings collecting active, linked, and valid entities into arrays.
#include "vscript/script_instance.h"

namespace EntityArrays
{
using namespace ScriptBinding;

struct EntityList
{
    u8** items;
    u8 reserved[16];
    s32 count;
};

struct Slot
{
    u8* entity;
    u32 serial;
    u8 reserved[16];
};

extern "C"
{
    extern EntityList g_entities_1647d8ba8;
    extern Slot g_slots_141f33f58[];

    void NewArray_141062040(VM*, s32);
    Value* GetInstance_1407D9330(u8*);
    int sq_arrayappend_1410621F0(VM*, s32);
    void PushObject_141065150(VM*, Value*);
}

static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle != 0xffffffffu)
    {
        Slot& slot = g_slots_141f33f58[u16(handle)];
        if (slot.serial == (handle >> 16))
            return slot.entity;
    }
    return nullptr;
}

static FORCEINLINE void AppendEntity(VM* vm, u8* entity)
{
    Value* instance = GetInstance_1407D9330(entity);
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
    sq_arrayappend_1410621F0(vm, -2);
}

}

using namespace EntityArrays;

static FORCEINLINE u8 IsEnabled(u8 flags)
{
    u8 enabled = u8(~flags) & 1;
    _ReadBarrier();
    return enabled;
}

// @decomp va=0x1408efd30 symbol=SQ_CollectLinkedEntities_1408EFD30 status=cleaned name=SQ_CollectLinkedEntities_Client subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_CollectLinkedEntities_1408EFD30(VM* vm)
{
    NewArray_141062040(vm, 0);
    s32 count = g_entities_1647d8ba8.count;
    for (s32 i = 0; i < count; ++i)
    {
        u8* owner = g_entities_1647d8ba8.items[i];
        if (owner[0x731] != 0 || !IsEnabled(owner[0x58]))
            continue;
        u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0xa00));
        if (!entity || entity[0x731] != 0 || !IsEnabled(entity[0x58]))
            continue;
        using GetStateFn = s32 (*)(u8*);
        if ((*reinterpret_cast<GetStateFn**>(entity))[0x2c0 / 8](entity) == 1 || entity[0x730] != 0)
            continue;
        if (Value* instance = GetInstance_1407D9330(entity))
        {
            alignas(16) Value copy = *instance;
            PushObject_141065150(vm, &copy);
            sq_arrayappend_1410621F0(vm, -2);
        }
    }
    return Finish(vm, 1);
}

// @decomp va=0x1408eff50 symbol=SQ_CollectActiveEntities_1408EFF50 status=cleaned name=SQ_CollectActiveEntities_1408EFF50 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_CollectActiveEntities_1408EFF50(VM* vm)
{
    NewArray_141062040(vm, 0);
    int count = g_entities_1647d8ba8.count;
    for (int i = 0; i < count; ++i)
    {
        u8* entity = g_entities_1647d8ba8.items[i];
        if (!entity[0x731] && IsEnabled(entity[0x58]))
            AppendEntity(vm, entity);
    }
    return Finish(vm, 1);
}

extern "C" bool MatchesGroup_14082D8A0(int filter, int state);

// @decomp va=0x1408cbe90 symbol=SQ_CollectLinkedEntities_1408CBE90 status=cleaned name=SQ_CollectLinkedEntitiesByState subsys=client_entities
extern "C" DECOMP_NOINLINE s32 SQ_CollectLinkedEntities_1408CBE90(VM* vm, int filter, bool useGroup)
{
    NewArray_141062040(vm, 0);
    s32 count = g_entities_1647d8ba8.count;
    for (s32 i = 0; i < count; ++i)
    {
        u8* owner = g_entities_1647d8ba8.items[i];
        if (owner[0x731] != 0 || !IsEnabled(owner[0x58]))
            continue;
        u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0xa00));
        if (!entity || entity[0x731] != 0 || !IsEnabled(entity[0x58]))
            continue;
        using GetStateFn = s32 (*)(u8*);
        const s32 state = (*reinterpret_cast<GetStateFn**>(entity))[0x2c0 / 8](entity);
        bool matches;
        if (useGroup)
            matches = MatchesGroup_14082D8A0(filter, state);
        else if (filter == -1)
            matches = true;
        else if (filter == -2)
            matches = state != 1;
        else
            matches = filter == state;
        if (!matches || entity[0x730] != 0)
            continue;
        if (Value* instance = GetInstance_1407D9330(entity))
        {
            alignas(16) Value copy = *instance;
            PushObject_141065150(vm, &copy);
            sq_arrayappend_1410621F0(vm, -2);
        }
    }
    return 1;
}

// @decomp va=0x1408cbfe0 symbol=CountLinkedEntities_1408CBFE0 status=cleaned name=CountLinkedEntities subsys=client_entities
extern "C" DECOMP_NOINLINE int CountLinkedEntities_1408CBFE0(int team)
{
    int total = 0;
    int count = g_entities_1647d8ba8.count;
    for (int i = 0; i < count; ++i)
    {
        u8* owner = g_entities_1647d8ba8.items[i];
        if (owner[0x731] || !IsEnabled(owner[0x58]))
            continue;
        u8* entity = Resolve(*reinterpret_cast<u32*>(owner + 0xa00));
        if (!entity || entity[0x731] || !IsEnabled(entity[0x58]))
            continue;
        using GetTeam = int (*)(u8*);
        int number = (*reinterpret_cast<GetTeam**>(entity))[0x2c0 / 8](entity);
        if (team != -1 && !(team == -2 ? u8(number != 1) : u8(team == number)))
            continue;
        if (!entity[0x730])
            ++total;
    }
    return total;
}
