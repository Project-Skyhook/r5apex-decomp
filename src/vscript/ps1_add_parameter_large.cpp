// Source Engine vscript: AddParameter implementation.
#include <new>
#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    RefCounted* ref;


};
struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr(const Object& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ObjectPtr(const ObjectPtr& other)
    {
        static_cast<Object&>(*this) = other;
        if (type & 0x08000000u)
            ++ref->refs;
    }
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};
struct State
{
    byte pad[0x1928];
    struct Local { int slot; byte data[28]; } locals[256];
    byte pad2[0x4330 - 0x3928];
    int stackSize;
    byte pad3[0x43c8 - 0x4334];
    int context;
    ObjectPtr* params;
    u32 count;
    u32 capacity;
};
extern "C" void PushLocal_141085F60(State*, const Object*, void*);
extern "C" ObjectPtr* Resize_14108D990(ObjectPtr*, u32, u32, int);
extern "C" int RecordLocal_141088040(State*, const Object*, void*, int);
}

// @decomp va=0x141086220 symbol=AddParameter_141086220 status=cleaned name=AddParameter subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void AddParameter_141086220(State* state, const Object* name, void* info)
{
    PushLocal_141085F60(state, name, info);
    {
        ObjectPtr value(*name);
        if (state->capacity <= state->count)
        {
            u32 size = state->count * 2;
            u32 requested = size ? size : 4;
            state->params = Resize_14108D990(state->params, state->capacity * sizeof(ObjectPtr),
                                             requested * sizeof(ObjectPtr), state->context);
            state->capacity = requested;
        }
        new (&state->params[state->count++]) ObjectPtr(value);
    }
    int index = RecordLocal_141088040(state, name, info, 0);
    state->locals[index].slot = state->stackSize - 1;
}
