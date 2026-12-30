#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Setting
{
    byte reserved[0x6c];
    int value;
};
using Predicate = bool (*)(void*);
using Callback = void (*)();
extern "C" Setting* g_Wait_141985C88;
extern "C" Setting* g_Timeout_141F075A8;
extern "C" Callback g_DrainCallbacks_1635A72A0[3];
extern "C" bool WaitForPredicate_14045BAC0(Predicate, void*, s64, s64);
}

// @decomp va=0x1403de300 symbol=RenderWait_1403DE300 status=cleaned name=RenderWait subsys=rendering
extern "C" DECOMP_NOINLINE void RenderWait_1403DE300(int skip, Predicate predicate, void* context)
{
    if (!g_Wait_141985C88->value)
    {
        _mm_pause();
        return;
    }
    if (!skip)
    {
        Callback* last = g_DrainCallbacks_1635A72A0 + 3;
        for (int i = 3; i; )
        {
            Callback fn = *--last;
            --i;
            if (fn)
                fn();
        }
    }

    while (!WaitForPredicate_14045BAC0(predicate, context, -1, g_Timeout_141F075A8->value ? -1LL : 0LL))
    {
        if (predicate(context))
            break;
        _mm_pause();
    }
}
