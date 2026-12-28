// @decomp-flags /d2SSAOptimizer-
#include "tier0/platform.h"

namespace
{
struct SignatureArguments
{
    s32* values;
    s64 capacity, growth;
    s32 count;
};

struct Signature
{
    u8 reserved[0x3c];
    s32 result;
    SignatureArguments args;
};
}
extern "C" void ReserveArguments_140317430(SignatureArguments*, s32);
extern "C" void GrowArguments_1401E9C50(SignatureArguments*, s64);

// @decomp va=0x140317360 symbol=InitNetworkSignature_140317360 status=cleaned name=sub_140317360 subsys=network
extern "C" DECOMP_NOINLINE void InitNetworkSignature_140317360(Signature* self)
{
    SignatureArguments* args = &self->args;
    self->result = 6;
    self->args.growth = 1;
    ReserveArguments_140317430(args, 1);
    s64 index = args->count;
    s64 delta = static_cast<s32>(index + 1) - args->capacity;
    s32 count = static_cast<s32>(index);
    if (delta > 0)
    {
        GrowArguments_1401E9C50(args, delta);
        count = args->count;
    }
    args->count = count + 1;
    args->values[index] = 0x22;
}
