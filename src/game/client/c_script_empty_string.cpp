#include "vscript/script_instance.h"

namespace ClientStringResult
{
using namespace ScriptBinding;
struct String : RefCounted
{
    byte data[0x18];
    SharedState* shared;
};
extern "C" String* Intern_140B34C60(void*, const char*, int);

// @decomp va=0x1407ad4f0 symbol=GetEmptyString_1407AD4F0 status=cleaned name=GetEmptyString subsys=client_entities
extern "C" DECOMP_NOINLINE int GetEmptyString_1407AD4F0(VM* vm)
{
    SharedState* shared = vm->shared;
    void* table = *reinterpret_cast<void**>(shared->pad + 0x4048);
    String* str = Intern_140B34C60(table, "", -1);
    Value result;
    result.object = str;
    result.tag = 0x08000010;
    volatile String* interned = str;
    interned->shared = shared;
    _addcarry_u32(0, str->refs, 1, &str->refs);
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    ++str->refs;
    ReplaceSlot(slot, result);
    if (--str->refs == 0)
        str->Release();
    return Finish(vm, 1);
}
}
