// Material TLS flag accessors and state queries
#include "tier0/platform.h"
#include <intrin.h>
#include <cstddef>

namespace MaterialState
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
    float color[3];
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

using namespace MaterialState;

// @decomp va=0x1403ad2e0 symbol=Material_vfunc_33 status=cleaned name=CMaterial::vfunc_33 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_vfunc_33(Material* self)
{
    return (Prepared(self)->flags2 >> 5) & 1;
}

// @decomp va=0x1403ad330 symbol=Material_vfunc_34 status=cleaned name=CMaterial::vfunc_34 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_vfunc_34(Material* self)
{
    return (Prepared(self)->flags2 >> 6) & 1;
}

// @decomp va=0x1403ad380 symbol=Material_vfunc_35 status=cleaned name=CMaterial::vfunc_35 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_vfunc_35(Material* self)
{
    return (Prepared(self)->flags2 >> 7) & 1;
}

// @decomp va=0x1403ad3d0 symbol=Material_vfunc_36 status=cleaned name=CMaterial::vfunc_36 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_vfunc_36(Material* self)
{
    return (Prepared(self)->flags2 >> 14) & 1;
}

// @decomp va=0x1403ad420 symbol=Material_vfunc_37 status=cleaned name=CMaterial::vfunc_37 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_vfunc_37(Material* self)
{
    return (Prepared(self)->flags2 >> 15) & 1;
}

// @decomp va=0x1403ad470 symbol=Material_vfunc_38 status=cleaned name=CMaterial::vfunc_38 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool Material_vfunc_38(Material* self)
{
    return (Prepared(self)->flags2 >> 18) & 1;
}

// @decomp va=0x1403ad680 symbol=Material_vfunc_87 status=cleaned name=CMaterial::vfunc_87 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE float Material_vfunc_87(Material* self)
{
    return Prepared(self)->scalar;
}
