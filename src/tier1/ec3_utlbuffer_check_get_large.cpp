#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);
};
}
// @decomp va=0x14047e850 symbol=CheckGet_14047E850 status=matched name=sub_14047e850 subsys=engine_core
extern "C" DECOMP_NOINLINE bool CheckGet_14047E850(Buffer* b, ptrdiff_t size)
{
    if (b->error & 2)
        return false;
    if (b->maxPut < b->get + size)
    {
        b->error |= 2;
        return false;
    }
    if (b->get < b->offset || b->capacity < b->get - b->offset + size)
    {
        if (!b->getOverflow(b, size))
        {
            b->error |= 2;
            return false;
        }
    }
    return true;
}

