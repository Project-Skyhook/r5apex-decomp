// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include "vscript/script_diagnostics.h"
#include "vscript/script_numeric.h"
#include "vscript/native_calls.h"

namespace ScriptNumeric
{
extern "C" Vector* SlerpVector_140BFC100(Vector*, const Vector*, const Vector*, float);

namespace
{
struct VectorSlot
{
    u32 type;
    Vector value;
};
static_assert(sizeof(VectorSlot) == sizeof(Value), "Vector arguments occupy one slot");

static FORCEINLINE const Vector* ReadVector(const Value& arg)
{
    return arg.type == 0x40000 ? &reinterpret_cast<const VectorSlot&>(arg).value : nullptr;
}
}

static FORCEINLINE int SlerpImpl(VM* vm)
{
    const Vector* from = ReadVector(vm->args[1]);
    if (!from)
    {
        DevWarning_8ddb70("Not a vector.");
        return -1;
    }

    const Vector* to = ReadVector(vm->args[2]);
    if (!to)
    {
        DevWarning_8ddb70("Not a vector.");
        return -1;
    }
    else
    {
        // The binding requires a numeric interpolation fraction.
        const Value& arg = vm->args[3];
        float percent;
        if (arg.type & 0x4000000)
            percent = arg.type == 0x5000002 ? float(arg.integer) : arg.number;

        Vector output;
        if (percent <= 0.0f)
            output = *from;
        else
            SlerpVector_140BFC100(&output, from, to, percent);

        VectorSlot result = {0x40000, {output.x, output.y, output.z}};
        PushValue(vm, reinterpret_cast<const Value&>(result));
        return 1;
    }
}

// @decomp va=0x1408f1ff0 symbol=Script_SlerpVector status=cleaned name=Script_SlerpVector subsys=client_entities
extern "C" int Script_SlerpVector(VM* vm)
{
    int count = SlerpImpl(vm);
    if (!vm->shared->hasError)
        return count;
    ScriptNative::PopPendingError(vm->shared->errorHandler, vm);
    return -1;
}
}
