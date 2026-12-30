#include <intrin.h>
#include "tier0/memalloc.h"
// @decomp-flags /fp:strict
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct UserData;
struct State
{
    byte reserved[0x4288];
    UserData* head;
    byte pad[0x1a0];
    int context;
};
struct UserData
{
    void* methods;
    u32 refs;
    void* weakRef;
    int context;
    void* reserved;
    UserData* next;
    UserData* previous;
    State* state;
    void* delegate;
    unsigned size;
    void* typeTag;
    void* hook;
};
extern "C" u64 Bytes_14D4F3900[];
extern "C" u64 Total_14D4F38F8;
extern "C" void* UserDataMethods_1415B6288[];
}

// @decomp va=0x141061e60 symbol=NewUserData_141061E60 status=cleaned name=sq_newuserdata subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void* NewUserData_141061E60(VM* vm, unsigned size)
{
    State* state = reinterpret_cast<State*>(vm->shared);
    unsigned bytes = size + sizeof(UserData) + 7;
    Bytes_14D4F3900[state->context] += bytes;
    u64 dataBits;
    _addcarry_u64(0, reinterpret_cast<u64>(MemAlloc_Get()->AllocImpl(bytes)), 0, &dataBits);
    UserData* data = reinterpret_cast<UserData*>(dataBits);
    int context = state->context;
    Total_14D4F38F8 += bytes;
    data->refs = 0;
    data->weakRef = nullptr;
    data->context = context;
    data->methods = UserDataMethods_1415B6288;
    data->delegate = nullptr;
    data->typeTag = nullptr;
    data->next = nullptr;
    data->previous = nullptr;
    data->state = state;
    data->next = state->head;
    if (state->head)
        state->head->previous = data;
    state->head = data;
    data->size = size;
    data->hook = nullptr;
    _ReadWriteBarrier();
    ++data->refs;
    Value value;
    value.tag = 0xA000080;
    value.object = reinterpret_cast<RefCounted*>(data);
    u32 index = vm->top++;
    Value& slot = vm->stack[index];
    ++data->refs;
    ReplaceSlot(slot, value);
    if (--data->refs == 0)
        reinterpret_cast<RefCounted*>(data)->Release();
    return data + 1;
}
