// Source Engine vphysics / qhull: set size query utility.
#include "tier0/platform.h"

namespace
{
struct setelem_t
{
    union
    {
        void* p;
        s32 i;
    };
};

struct setT
{
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

extern "C" void QHull_PrintFunc_14058a1c0(const char* fmt, ...);
extern "C" void qh_setprint_140584480(void* fp, const char* string, setT* set);
extern "C" void qh_errexit_140588280(s32 exitcode, void* facet, void* ridge);
extern "C" void* g_qh_ferr_14d4116d0;
} // namespace

// @decomp va=0x1405845c0 symbol=qh_setsize status=cleaned name=sub_1405845c0 subsys=physics
extern "C" DECOMP_NOINLINE s32 qh_setsize(setT* set)
{
    if (!set)
        return 0;
    s32 maxsize = set->maxsize;
    s32 siz = set->e[maxsize].i;
    if (siz)
    {
        --siz;
        if (siz > maxsize)
        {
            QHull_PrintFunc_14058a1c0("qhull internal error (qh_setsize): current set size %d is greater than maximum size %d\n", siz, maxsize);
            qh_setprint_140584480(g_qh_ferr_14d4116d0, "set: ", set);
            qh_errexit_140588280(5, nullptr, nullptr);
        }
    }
    else
    {
        siz = maxsize;
    }
    return siz;
}
