#include "vscript/script_numeric.h"
#include "mathlib/vector.h"

namespace
{
struct VectorSlot
{
    u32 type;
    float x;
    union
    {
        ScriptNumeric::RefCounted* object;
        struct { float y, z; };
    };
};
static_assert(sizeof(VectorSlot) == sizeof(ScriptNumeric::Value), "Script value size");
}

// @decomp va=0x141068ab0 symbol=SQ_SetVector_141068AB0 status=cleaned name=SQ_SetVector subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQ_SetVector_141068AB0(VectorSlot* slot, const Vector& value)
{
    u32 oldType = slot->type;
    float x = value.x, y = value.y, z = value.z;
    slot->type = 0x40000;
    if (oldType & 0x08000000)
    {
        auto* old = slot->object;
        // Capture the old reference before replacing the value.
        _ReadBarrier();
        slot->x = x;
        slot->y = y;
        slot->z = z;
        if (--old->refs == 0)
            old->Release();
    }
    else
    {
        slot->x = x;
        slot->y = y;
        slot->z = z;
    }
}
