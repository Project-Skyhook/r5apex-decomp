#include "vscript/script_instance.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: GetUiValue.
// ---------------------------------------------------------------------------

namespace ClientUiValue
{
using namespace ScriptBinding;
extern "C" Value g_UiValue_14D46CDE0;

// @decomp va=0x1407a73a0 symbol=GetUiValue_1407A73A0 status=cleaned name=GetUiValue subsys=client_entities
extern "C" DECOMP_NOINLINE int GetUiValue_1407A73A0(VM* vm)
{
    Value value = g_UiValue_14D46CDE0;
    if (g_UiValue_14D46CDE0.type & 0x08000000)
        ++g_UiValue_14D46CDE0.object->refs;
    const u32 index = vm->top++;
    u64 address;
    _addcarry_u64(0, u64(index) * sizeof(Value), reinterpret_cast<u64>(vm->stack), &address);
    Value& slot = *reinterpret_cast<Value*>(address);
    if (value.type & 0x08000000)
        ++value.object->refs;
    ReplaceSlot(slot, value);
    if ((value.type & 0x08000000) && --value.object->refs == 0)
        value.object->Release();
    return Finish(vm, 1);
}
}
