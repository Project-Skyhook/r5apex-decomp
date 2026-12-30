#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct MaterialBindingTable
{
    u8    pad_00[0x10];
    void* ptr10;
    u8    pad_18[0x18];
    void** ptr30;
    void** ptr38;
};

struct alignas(16) Vec16Block
{
    __m128 v[3];
};

struct MaterialGlue
{
    void*         vtbl;
    u8            pad_08[0x08];
    u64           guid10;
    u8            pad_18[0x40];
    MaterialBindingTable* bindings;
    u8            pad_60[0x30];
    Vec16Block    block90;
};

struct MaterialGlueInfo
{
    Vec16Block block00;
    u32   f30;
    u32   pad_34;
    void* p38;
    void* slots[6];
    u64   reserved[3];
    u64   q88;
};

}

// @decomp va=0x1403b41a0 symbol=CMaterialGlue_vfunc_4 status=cleaned name=CMaterialGlue::vfunc_4 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int CMaterialGlue_vfunc_4(MaterialGlue* self, MaterialGlueInfo* out)
{
    out->block00 = self->block90;
    out->f30 = 0;
    out->p38 = self->bindings->ptr10;
    memset(out->slots, 0, sizeof(out->slots));
    out->slots[0] = *self->bindings->ptr38;
    out->slots[1] = *self->bindings->ptr30;
    memset(out->reserved, 0, sizeof(out->reserved));
    out->q88 = 0;
    return 1;
}
