// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Source Engine: Typed variant equality comparison helper.
#include "tier0/platform.h"
#include <string.h>

struct VariantVal
{
    union
    {
        u64 u64Val;
        s32 i32Val;
        f32 f[4];
        const char* strVal;
    };
    s32 type; // +0x10
};

// @decomp va=0x140219390 symbol=Variant_Equal status=cleaned name=Variant_Equal subsys=engine_core
extern "C" DECOMP_NOINLINE bool Variant_Equal(const VariantVal* a, const VariantVal* b)
{
    switch (a->type)
    {
    case 7:
        return a->u64Val == b->u64Val;
    case 0:
    case 8:
        return a->i32Val == b->i32Val;
    case 1:
    case 9:
        return a->f[0] == b->f[0];
    case 2:
        return a->f[0] == b->f[0] && a->f[1] == b->f[1] && a->f[2] == b->f[2];
    case 6:
        return a->f[0] == b->f[0] && a->f[1] == b->f[1] && a->f[2] == b->f[2] && a->f[3] == b->f[3];
    case 3:
        return a->f[0] == b->f[0] && a->f[1] == b->f[1];
    case 4:
    {
        if (!a->strVal)
            return b->strVal == 0;
        if (!b->strVal)
            return false;
        return strcmp(a->strVal, b->strVal) == 0;
    }
    case 5:
    case 10:
        return false;
    default:
        return false;
    }
}
