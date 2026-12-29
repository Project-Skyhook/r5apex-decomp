// Source Engine: Sorts server aim target pointers by alignment predicate.
#include "tier0/platform.h"
#include <algorithm>
#include <intrin.h>
#include <math.h>

namespace ServerAim
{
struct Vec3 { float x, y, z; };
extern "C" float g_MinLength_163FEA524;

struct Target;
struct TargetVTable
{
    void* reserved[169];
    void (*Center)(Target*, Vec3*);
};

struct Target
{
    TargetVTable* vtable;
};

struct ByAlignment
{
    Vec3 origin, forward;

    FORCEINLINE float Score(Vec3 v) const
    {
        float x = v.x - origin.x;
        float y = v.y - origin.y;
        float z = v.z - origin.z;
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
        const __m128 minimum = _mm_load_ss(&g_MinLength_163FEA524);
        float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), minimum));
        return x * scale * forward.x + y * scale * forward.y + z * scale * forward.z;
    }

    FORCEINLINE bool operator()(Target* a, Target* b) const
    {
        Vec3 first, second;
        a->vtable->Center(a, &first);
        b->vtable->Center(b, &second);
        float x = Score(first);
        float y = Score(second);
        return x > y;
    }
};
}
using namespace ServerAim;
using AimPredicate = std::_Ref_fn<ByAlignment>;

// @decomp va=0x140fe3fb0 symbol=??$_Sort_unchecked@PEAPEAUTarget@ServerAim@@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YAXPEAPEAUTarget@ServerAim@@0_JU?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::SortTargetsByAlignment subsys=weapons_and_combat
template void std::_Sort_unchecked(Target**, Target**, ptrdiff_t, AimPredicate);
