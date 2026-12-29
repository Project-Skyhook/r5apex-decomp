#include "vscript/script_instance.h"

namespace ScriptEntCollect2
{
using namespace ScriptBinding;
struct EntityList
{
    u8** items;
    u8 reserved[16];
    int count;
};
extern "C" EntityList g_list_1427D1440;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void Append(VM* vm, u8* entity)
{
    Value* instance = [&]() -> Value* { u64 _ea; _addcarry_u64(0, reinterpret_cast<u64>(entity), 0, &_ea); return _ea ? GetInstance_140B5EB70(reinterpret_cast<u8*>(_ea)) : nullptr; }();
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
} // namespace ScriptEntCollect2

using namespace ScriptEntCollect2;

// @decomp va=0x140c802c0 symbol=SQ_CollectEntities_140C802C0 status=cleaned name=sub_140c802c0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_CollectEntities_140C802C0(VM* vm)
{
    NewArray_141062040(vm, 0);
    u8** items = g_list_1427D1440.count != 0 ? g_list_1427D1440.items : nullptr;
    for (int i = 0; i < g_list_1427D1440.count; ++i)
    {
        u8* entity = items[i];
        if (entity[0x499] == 0)
        {
            if (entity)
                Append(vm, entity);
        }
    }
    return Finish(vm, 1);
}
