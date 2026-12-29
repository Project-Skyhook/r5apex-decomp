// @decomp-flags /d2SSAOptimizer-
// Source Engine: Copies updated property data between prev/next buffers and fires change notifications.
#include "tier0/platform.h"
#include <string.h>

extern "C" void Notify_140297B30(int, int, int, void*, const void*, const void*, void*);

// @decomp va=0x140297be0 symbol=ApplyDataChange_140297BE0 status=cleaned name=ApplyDataChange_140297BE0 subsys=engine_core
extern "C" DECOMP_NOINLINE void ApplyDataChange_140297BE0(int id, size_t size, int kind, void* dst, const void* next, const void* prev, void* context)
{
    if (prev)
    {
        if (prev == next)
        {
            Notify_140297B30(1, id, kind, dst, next, prev, context);
        }
        else if (next)
        {
            Notify_140297B30(2, id, kind, dst, next, prev, context);
            memcpy(dst, next, size);
            Notify_140297B30(4, id, kind, dst, next, prev, context);
        }
        else
        {
            Notify_140297B30(8, id, kind, dst, next, prev, context);
        }
    }
    else if (next)
    {
        memcpy(dst, next, size);
        Notify_140297B30(16, id, kind, dst, next, prev, context);
    }
}
