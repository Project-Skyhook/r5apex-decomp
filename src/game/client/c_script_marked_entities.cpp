#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
struct HandleList
{
    u32* items;
    byte pad08[0x10];
    int count;
};
struct Entity
{
    byte pad00[0xccc];
    u32 flags;
};
struct Slot
{
    Entity* entity;
    u32 serial;
    byte pad0c[0x14];
};
extern "C" HandleList g_Handles_164C68C80;
extern "C" Slot g_Entities_141F33F58[];
extern "C" Value* GetInstance_1407D9330(Entity*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" void Append_1410621F0(VM*, int);
}

// @decomp va=0x1408eba50 symbol=SQ_CollectMarked_1408EBA50 status=cleaned name=SQ_CollectMarked subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_CollectMarked_1408EBA50(VM* vm)
{
    NewArray_141062040(vm, 0);
    for (int i = 0; i < g_Handles_164C68C80.count; ++i)
    {
        const u32 handle = g_Handles_164C68C80.items[i];
        if (handle == ~0u)
            continue;
        const Slot& slot = g_Entities_141F33F58[static_cast<u16>(handle)];
        if (slot.serial != handle >> 16)
            continue;
        Entity* entity = slot.entity;
        if (!entity || !entity->flags || !(static_cast<u8>(entity->flags >> 5) & 1))
            continue;
        Value value = *GetInstance_1407D9330(entity);
        RefCounted* object = value.object;
        const u32 refs = value.type & 0x08000000;
        if (refs)
            ++object->refs;
        const u32 index = vm->top++;
        u64 address;
        _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
        Value& dst = *reinterpret_cast<Value*>(address);
        if (refs)
            ++object->refs;
        ReplaceSlot(dst, value);
        if (refs)
        {
            _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
            if (!object->refs)
                object->Release();
        }
        Append_1410621F0(vm, -2);
    }
    return Finish(vm, 1);
}
