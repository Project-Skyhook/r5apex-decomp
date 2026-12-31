// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <algorithm>
#include <intrin.h>

namespace ClientAim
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
    void* reserved[79];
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
        return a.x * b.x + a.y * b.y + a.z * b.z;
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
using namespace ClientAim;
using AimPredicate = std::_Ref_fn<ByAlignment>;

// @decomp va=0x140a1f520 symbol=??$_Make_heap_unchecked@PEAPEAUTarget@ClientAim@@U?$_Ref_fn@UByAlignment@ClientAim@@@std@@@std@@YAXPEAPEAUTarget@ClientAim@@0U?$_Ref_fn@UByAlignment@ClientAim@@@0@@Z status=cleaned name=ClientAim::Make_heap_unchecked subsys=weapons_and_combat
// @decomp va=0x140a1e620 symbol=??$_Partition_by_median_guess_unchecked@PEAPEAUTarget@ClientAim@@U?$_Ref_fn@UByAlignment@ClientAim@@@std@@@std@@YA?AU?$pair@PEAPEAUTarget@ClientAim@@PEAPEAU12@@0@PEAPEAUTarget@ClientAim@@0U?$_Ref_fn@UByAlignment@ClientAim@@@0@@Z status=cleaned name=ClientAim::Partition_by_median_guess_unchecked subsys=weapons_and_combat
// @decomp va=0x140a22410 symbol=??$_Pop_heap_hole_by_index@PEAPEAUTarget@ClientAim@@PEAU12@U?$_Ref_fn@UByAlignment@ClientAim@@@std@@@std@@YAXPEAPEAUTarget@ClientAim@@_J1$$QEAPEAU12@U?$_Ref_fn@UByAlignment@ClientAim@@@0@@Z status=cleaned name=ClientAim::Pop_heap_hole_by_index subsys=weapons_and_combat
// @decomp va=0x140a1dbb0 symbol=??$_Sort_unchecked@PEAPEAUTarget@ClientAim@@U?$_Ref_fn@UByAlignment@ClientAim@@@std@@@std@@YAXPEAPEAUTarget@ClientAim@@0_JU?$_Ref_fn@UByAlignment@ClientAim@@@0@@Z status=cleaned name=ClientAim::SortTargetsByAlignment subsys=weapons_and_combat
// @decomp va=0x140a1f370 symbol=??$?RAEAPEAUTarget@ClientAim@@AEAPEAU01@@?$_Ref_fn@UByAlignment@ClientAim@@@std@@QEAA_NAEAPEAUTarget@ClientAim@@0@Z status=cleaned name=ClientAim::RefFnByAlignmentCall subsys=weapons_and_combat
// @decomp va=0x140a22c60 symbol=??$_Med3_unchecked@PEAPEAUTarget@ClientAim@@U?$_Ref_fn@UByAlignment@ClientAim@@@std@@@std@@YAXPEAPEAUTarget@ClientAim@@00U?$_Ref_fn@UByAlignment@ClientAim@@@0@@Z status=cleaned name=ClientAim::Med3_unchecked subsys=weapons_and_combat
// @decomp va=0x140a22cf0 symbol=??$_Push_heap_by_index@PEAPEAUTarget@ClientAim@@PEAU12@U?$_Ref_fn@UByAlignment@ClientAim@@@std@@@std@@YAXPEAPEAUTarget@ClientAim@@_J1$$QEAPEAU12@U?$_Ref_fn@UByAlignment@ClientAim@@@0@@Z status=cleaned name=ClientAim::Push_heap_by_index subsys=weapons_and_combat
template void std::_Sort_unchecked(Target**, Target**, ptrdiff_t, AimPredicate);
