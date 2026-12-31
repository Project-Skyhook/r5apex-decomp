#include "tier0/pointer_bits.h"
#include "tier0/index_bits.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct WeakReference
{
    u8 reserved[0x28];
    u32 type;
    u32 offset;
    void* object;
};
struct Instance;
struct State
{
    u8 reserved[0x4288];
    Instance* head;
};
struct Class : RefCounted
{
    u8 reserved[0x60 - sizeof(RefCounted)];
    u32 fieldCount;
};
struct Instance
{
    const void* methods;
    int refs;
    WeakReference* weak;
    u8 reserved[0x10];
    Instance* next;
    Instance* previous;
    State* state;
    RefCounted* members;
    Class* parent;
    u8 padding[0x18];
    Value values[];
};
static_assert(offsetof(Instance, values) == 0x68, "First instance field");
static_assert(offsetof(Class, fieldCount) == 0x60, "Class field count");

static FORCEINLINE void ReleaseMembers(RefCounted*& members)
{
    if (members)
    {
        if (--members->refs == 0)
            members->Release();
        members = nullptr;
    }
}

extern "C" void* InstanceMethods_1415B6378[];
extern "C" const void* RefCountedVtable_1414D5BC0[];
}

// @decomp va=0x1410686b0 symbol=DestroyInstance_1410686B0 status=cleaned name=DestroyInstance subsys=audio_and_miles
extern "C" DECOMP_NOINLINE void DestroyInstance_1410686B0(Instance* instance)
{
    instance->methods = InstanceMethods_1415B6378;
    if (instance->refs >= 0)
    {
        Instance* previous = instance->previous;
        State* state = PointerOps::ThroughCarry(instance->state);
        Instance* next = instance->next;
        if (previous)
            previous->next = next;
        else
            state->head = next;
        if (instance->next)
            instance->next->previous = instance->previous;
        instance->next = nullptr;
        instance->previous = nullptr;
    }

    if (instance->parent)
    {
        u64 count = instance->parent->fieldCount;
        if (--instance->parent->refs == 0)
            instance->parent->Release();
        instance->parent = nullptr;
        if (u32(count))
        {
            u64 remaining = count;
            Value* slot = PointerOps::ThroughCarry(instance->values);
            do
            {
                u32 previousType = IndexOps::ThroughCarry(slot->type & 0x08000000);
                slot->tag = 0x01000001;
                if (previousType)
                {
                    RefCounted* object = slot->object;
                    slot->object = nullptr;
                    if (--object->refs == 0)
                        object->Release();
                }
                else
                {
                    slot->object = nullptr;
                }
                ++slot;
            } while (--remaining);
        }
        ReleaseMembers(instance->members);
        instance->members = nullptr;
    }

    // The first value also exists on instances whose class has already been detached.
    if ((instance->values[0].type & 0x08000000) && --instance->values[0].object->refs == 0)
        PointerOps::ThroughSimd(instance->values)[0].object->Release();
    instance->methods = RefCountedVtable_1414D5BC0;
    if (instance->weak)
    {
        instance->weak->type = 0x01000001;
        instance->weak->offset = 0;
        instance->weak->object = nullptr;
    }
}
