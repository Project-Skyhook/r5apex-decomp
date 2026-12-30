#include "vscript/script_reference_flag.h"
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
struct ScriptInstance
{
    byte pad[0x40];
    int count;
    u32 reserved;
    Value slots[1];
};

static FORCEINLINE void ClearSlot(Value& slot)
{
    const ReferenceFlag previous(slot.type);
    slot.tag = 0x01000001;
    if (previous)
    {
        RefCounted* old = slot.object;
        slot.object = nullptr;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = nullptr;
}
}

// @decomp va=0x140b36690 symbol=SQStructInstance_Finalize status=cleaned name=SQStructInstance::Finalize subsys=vscript
extern "C" DECOMP_NOINLINE void SQStructInstance_Finalize(ScriptInstance* self)
{
    for (int i = 0; i < self->count; ++i)
        ClearSlot(self->slots[i]);
}
