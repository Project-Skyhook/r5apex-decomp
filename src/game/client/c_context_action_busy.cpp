#include "tier0/platform.h"
#include <xmmintrin.h>
#include <cstring>

namespace
{
struct ContextHandle
{
    alignas(8) byte descriptor[0x10];
    s32 refCount;
};

struct ContextActor
{
    u8 pad00[0x80];
    ContextHandle* handle;
    u8 pad88[0x1764 - 0x88];
    s32 current;
};

extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void NotifyContext_14105A1A0(void*, const void*, s32);
extern "C" void* g_ContextActionMgr_14D4D9700;
extern "C" const char* g_ContextNames_14131AF90[];
}

// @decomp va=0x1407d25f0 symbol=ContextAction_SetBusy status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void ContextAction_SetBusy(ContextActor* self)
{
    const s32 current = self->current;
    if (current != 0)
    {
        return Warning_1408DDB70("ContextAction_SetBusy: Already in the middle of a context action: %s\n", g_ContextNames_14131AF90[static_cast<s64>(current)]);
    }
    void* manager = g_ContextActionMgr_14D4D9700;
    if (manager)
    {
        ContextHandle* handle = self->handle;
        if (handle)
        {
            __m128 source;
            memcpy(&source, handle->descriptor, sizeof(source));
            alignas(16) __m128 temporary;
            ++handle->refCount;
            temporary = source;
            NotifyContext_14105A1A0(manager, &temporary, 6);
            --handle->refCount;
        }
    }
    self->current = 1;
}
