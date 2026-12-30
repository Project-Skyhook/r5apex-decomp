#include "tier0/pointer_bits.h"
#include "game/client/entity_root_parent.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
extern "C" void NewArray_141062040(VM*, int);
extern "C" Value* GetInstance_1407D9330(u8*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE void PushChild(VM* vm, const Value& source)
{
    Value local = source;
    u32 isRef = local.type & 0x08000000u;
    RefCounted* object = local.object;
    if (isRef)
        ++object->refs;
    u32 top = vm->top;
    vm->top = top + 1;
    Value& slot = vm->stack[top];
    if (isRef)
        ++object->refs;
    ReplaceSlot(slot, local);
    if (isRef && --object->refs == 0)
        object->Release();
}
}

// @decomp va=0x140611820 symbol=GetChildChain_140611820 status=cleaned name=GetChildChain subsys=client_entities
extern "C" DECOMP_NOINLINE int GetChildChain_140611820(u8* __restrict self, VM* __restrict vm)
{
    NewArray_141062040(vm, 0);
    u8* entity = ResolveClientHandle(*reinterpret_cast<u32*>(self + 0x80c));
    while (entity)
    {
        PushChild(vm, *GetInstance_1407D9330(PointerOps::ThroughCarry(entity)));
        Append_1410621F0(vm, -2);
        entity = ResolveClientHandle(*reinterpret_cast<u32*>(entity + 0x810));
    }
    return 1;
}
