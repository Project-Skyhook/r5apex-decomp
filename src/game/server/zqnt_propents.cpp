#include <intrin.h>
#include "vscript/script_instance.h"

namespace PropEntityArray
{
using namespace ScriptBinding;

struct Entry
{
    byte* entity;
    u32 serial;
    byte pad[36];
};
extern Entry entities_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = entities_14241F1A8[index()];
        return slot.serial == _mm_cvtsi128_si32(_mm_cvtsi32_si128(value >> 16)) ? slot.entity : nullptr;
    }
};
struct Link
{
    int id;
    Handle handle;
};
struct Prop
{
    byte pad[0x12f8];
    int count;
    Link* links;
};

extern Value null_142348B20;

extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_140B5EB70(u8*);
extern "C" int SetMember_141064490(VM*);
}
using namespace PropEntityArray;

// @decomp va=0x140df9060 symbol=GetPropEntities_140DF9060 status=cleaned name=GetPropEntities subsys=server_and_world
extern "C" DECOMP_NOINLINE int GetPropEntities_140DF9060(Prop* prop, VM* vm)
{
    NewArray_141062040(vm, prop->count);
    for (int i = 0; i < prop->count; ++i)
    {
        Link* link = i >= 0 && i < prop->count ? prop->links + i : nullptr;
        byte* entity = Handle{link->handle.value}.Get();
        Value key;
        key.tag = 0x05000002;
        key.object = nullptr;
        key.integer = i;
        u32 keySlot = vm->top++;
        ReplaceSlot(vm->stack[keySlot], key);
        if (entity)
        {
            Value* instance = GetInstance_140B5EB70(entity);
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
        }
        else
        {
            const u32 index = vm->top++;
            Value& slot = vm->stack[index];
            if (null_142348B20.type & 0x08000000)
                ++null_142348B20.object->refs;
            ReplaceSlot(slot, null_142348B20);
        }
        SetMember_141064490(vm);
    }
    return 1;
}
