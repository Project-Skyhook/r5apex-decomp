#include "vscript/script_instance.h"

namespace ScriptEntCollect1
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" EntityList g_list_14233FEF8;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    u64 _ea; _addcarry_u64(0, reinterpret_cast<u64>(entity), 0, &_ea);
    if (!_ea)
        return;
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
    Append_1410621F0(vm, -2);
}
} // namespace ScriptEntCollect1

using namespace ScriptEntCollect1;

// @decomp va=0x1408f03e0 symbol=SQ_CollectEntities_1408F03E0 status=cleaned name=sub_1408f03e0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_CollectEntities_1408F03E0(VM* vm)
{
    NewArray_141062040(vm, 0);
    u8** items = g_list_14233FEF8.count != 0 ? g_list_14233FEF8.items : nullptr;
    for (int i = 0; i < g_list_14233FEF8.count; ++i)
    {
        u8* entity = items[i];
        if (entity[0x730] == 0)
        {
            Append(vm, entity);
        }
    }
    return Finish(vm, 1);
}
