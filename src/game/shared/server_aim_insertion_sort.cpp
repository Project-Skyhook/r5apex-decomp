// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>
#include <intrin.h>

namespace ServerAim
{
struct Vec3
{
    float x, y, z;
    FORCEINLINE Vec3 operator-(const Vec3& o) const { return { x - o.x, y - o.y, z - o.z }; }
};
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
    static FORCEINLINE void Norm(const Vec3& v, Vec3& out)
    {
        float sx = v.x * v.x, sy = v.y * v.y, sz = v.z * v.z;
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sx + sy + sz)));
        float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(len), _mm_load_ss(&g_MinLength_163FEA524)));
        out.x = v.x * inv;
        out.y = v.y * inv;
        out.z = v.z * inv;
    }
    static FORCEINLINE float Dot(const Vec3& a, const Vec3& b)
    {
        return a.x * _mm_cvtss_f32(_mm_set_ss(b.x)) + a.y * b.y + a.z * b.z;
    }
    FORCEINLINE bool operator()(Target* a, Target* b) const
    {
        Vec3 first, second, na, nb;
        a->vtable->Center(a, &first);
        b->vtable->Center(b, &second);
        na = first - origin;
        Norm(na, na);
        nb = second - origin;
        Norm(nb, nb);
        float sa = Dot(na, forward);
        float sb = Dot(nb, forward);
        return sa > sb;
    }
};
}
using namespace ServerAim;
using AimPredicate = std::_Ref_fn<ByAlignment>;

// @decomp va=0x140fe5d90 symbol=??$_Insertion_sort_unchecked@PEAPEAUTarget@ServerAim@@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YAXPEAPEAUTarget@ServerAim@@0U?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::Insertion_sort_unchecked subsys=weapons_and_combat
template void std::_Insertion_sort_unchecked(Target**, Target**, AimPredicate);
