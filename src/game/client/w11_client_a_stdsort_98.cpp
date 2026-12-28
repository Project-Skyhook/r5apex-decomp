#include "tier0/platform.h"
#include <algorithm>
#include <xmmintrin.h>

namespace Elem98_W11ClientA
{

struct Elem98
{
    u32 a[4];
    float m10[4];
    u32 b[30];

    Elem98& operator=(const Elem98& o)
    {
        for (int i = 0; i < 4; ++i)
            a[i] = o.a[i];
        _mm_storeu_ps(m10, _mm_loadu_ps(o.m10));
        for (int i = 0; i < 30; ++i)
            b[i] = o.b[i];
        return *this;
    }
};

// @decomp va=0x1406bbd80 symbol=??$_Pop_heap_hole_by_index@PEAUElem98@Elem98_W11ClientA@@U12@P6A_NAEBU12@0@Z@std@@YAXPEAUElem98@Elem98_W11ClientA@@_J1$$QEAU12@P6A_NAEBU12@3@Z@Z status=matched name=sub_1406bbd80 subsys=client_entities

static void InstantiateElem98(Elem98* p0, Elem98* p1, bool (*cmp)(const Elem98&, const Elem98&))
{
    std::sort(p0, p1, cmp);
}

} // namespace Elem98_W11ClientA

void* g_W11Elem98Keep = (void*)&Elem98_W11ClientA::InstantiateElem98;
