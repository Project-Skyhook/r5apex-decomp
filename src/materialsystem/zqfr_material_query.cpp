// Material system: material flag, filter mode, indexed, and color query helpers.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstddef>

namespace MaterialLookup
{
struct MaterialThreadState
{
    u8 reserved[0x20];
    int contextIndex;
};

struct Context
{
    u32 flags;
    u32 flags2;
    volatile float color[3];
    float scalar;
    float reserved;
    float tint[3];
};

struct Material
{
    u8 reserved[0x26];
    u8 state;
    u8 reserved2[0x19];
    Context* contexts[2];
};

extern "C" void Prepare_1403AD7E0(Material*, void*, int, int);

static FORCEINLINE Context* Current(Material* self)
{
    auto* slots = reinterpret_cast<u64*>(__readgsqword(0x58));
    u64 offset = _mm_cvtsi128_si64(_mm_cvtsi64_si128(offsetof(MaterialThreadState, contextIndex)));
    u64 table = slots[0];
    int index = *reinterpret_cast<int*>(offset + table);
    return static_cast<volatile Material*>(self)->contexts[index];
}

static FORCEINLINE Context* Prepared(Material* self)
{
    if (!(self->state & 0x18))
        Prepare_1403AD7E0(self, nullptr, 0, 0);
    return Current(self);
}

}

using namespace MaterialLookup;

// @decomp va=0x1403ad0a0 symbol=Material_Query_1403AD0A0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AD0A0(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags >> 4) & 1;
}

// @decomp va=0x1403ae630 symbol=Material_Query_1403AE630 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE630(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return flags & 1;
}

// @decomp va=0x1403ae680 symbol=Material_Query_1403AE680 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE680(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags >> 16) & 1;
}

// @decomp va=0x1403ae950 symbol=Material_Query_1403AE950 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE950(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags & 10) != 0;
}

// @decomp va=0x1403aea10 symbol=Material_Query_1403AEA10 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AEA10(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return (flags >> 2) & 1;
}

// @decomp va=0x1403aeac0 symbol=Material_Query_1403AEAC0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AEAC0(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags : 0;
    return !(flags & 0x40000);
}

// @decomp va=0x1403aeb20 symbol=Material_Query_1403AEB20 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AEB20(Material* self)
{
    Context* context = Prepared(self);
    unsigned flags = context ? context->flags2 : 0;
    return (flags >> 1) & 1;
}

// @decomp va=0x1403ae910 symbol=Material_Query_1403AE910 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AE910(Material* self)
{
    Context* context = Current(self);
    unsigned flags = context ? context->flags : 0;
    return !(flags & 0x8000000);
}

// @decomp va=0x1403ad2a0 symbol=Material_Query_1403AD2A0 status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_Query_1403AD2A0(Material* self, unsigned mask)
{
    Context* context = Current(self);
    unsigned flags = context ? context->flags : 0;
    return (flags & mask) != 0;
}

// @decomp va=0x1403ae9b0 symbol=Material_QueryIndexed status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_QueryIndexed(Material* self, int index)
{
    if (!(self->state & 0x18))
        Prepare_1403AD7E0(self, nullptr, 0, 0);
    Context* context = self->contexts[index];
    unsigned flags = context ? context->flags : 0;
    return (flags & 10) != 0;
}

// @decomp va=0x1403aea70 symbol=Material_FilterMode status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE unsigned Material_FilterMode(Material* self, unsigned mask)
{
    if (!(self->state & 0x18))
        Prepare_1403AD7E0(self, nullptr, 0, 0);
    Context* context = self->contexts[0];
    unsigned flags = context ? context->flags : 0;
    return (1u << (flags & 15)) & mask;
}

// @decomp va=0x1403ad6d0 symbol=Material_ReadColor status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_ReadColor(Material* self, float* result)
{
    Context* context = Prepared(self);
    result[0] = context->color[0];
    result[1] = context->color[1];
    result[2] = context->color[2];
}

// @decomp va=0x1403ad730 symbol=Material_ReadTintedColor status=cleaned subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void Material_ReadTintedColor(Material* self, float* result)
{
    Context* context = Prepared(self);
    result[0] = context->color[0] * context->tint[0];
    result[1] = context->color[1] * context->tint[1];
    result[2] = context->color[2] * context->tint[2];
}
