// @decomp-flags /GA
#include "tier0/pointer_bits.h"
#include "vscript/script_numeric.h"

namespace
{
using ScriptNumeric::Value;

struct Delegate
{
    void* methods;
    u32 refs;
    byte reserved[0x1c];
    Value inner;
};
static_assert(offsetof(Delegate, inner) == 0x28, "Delegate value offset");

struct DelegateSource { Delegate* value; };

extern "C" void* g_DelegateMethods_1427B28D8;
extern "C" void RestoreBase_141094030(Delegate*, Delegate*, const void**, int);
extern "C" void DecodeValue_141097690(Value*, const Value*, const void**, int);
}

// @decomp va=0x1410941b0 symbol=RestoreDelegate_1410941B0 status=cleaned name=RestoreDelegate subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void RestoreDelegate_1410941B0(
    Delegate* self, DelegateSource source, const void** cursor, int category)
{
    Delegate* src = source.value;
    RestoreBase_141094030(self, src, cursor, category);
    self->methods = g_DelegateMethods_1427B28D8;
    DecodeValue_141097690(&self->inner, &PointerOps::ThroughSimd(src)->inner,
        PointerOps::ThroughSimd(cursor), _mm_cvtsi128_si32(_mm_cvtsi32_si128(category)));
    if (self->inner.type != 0x1000001u)
        --self->inner.object->refs;
    --self->refs;
}
