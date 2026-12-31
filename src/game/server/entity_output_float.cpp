// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "game/server/entity_output_variant.h"

namespace
{
using EntityOutput::Variant;
struct Output { void* methods; Variant value; };
struct Entity;
extern "C" void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
}

static FORCEINLINE Variant FloatValue(const Variant& value)
{
    Variant copy(value);
    copy.type = 1;
    return copy;
}

// @decomp va=0x140d85500 size=80 symbol=SetOutputFloat_140D85500 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetOutputFloat_140D85500(Output* __restrict output, float value, Entity* activator, Entity* caller)
{
    output->value.scalar = value;
    output->value.type = 1;
    Fire_140D0D140(output, FloatValue(output->value), activator, caller, 0.0f);
}
