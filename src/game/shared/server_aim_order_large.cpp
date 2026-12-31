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
using namespace ServerAim;
using AimPredicate = std::_Ref_fn<ByAlignment>;

// @decomp va=0x140fe5ad0 symbol=??$_Make_heap_unchecked@PEAPEAUTarget@ServerAim@@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YAXPEAPEAUTarget@ServerAim@@0U?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::Make_heap_unchecked subsys=weapons_and_combat
// @decomp va=0x140fe4bd0 symbol=??$_Partition_by_median_guess_unchecked@PEAPEAUTarget@ServerAim@@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YA?AU?$pair@PEAPEAUTarget@ServerAim@@PEAPEAU12@@0@PEAPEAUTarget@ServerAim@@0U?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::Partition_by_median_guess_unchecked subsys=weapons_and_combat
// @decomp va=0x140fe8780 symbol=??$_Pop_heap_hole_by_index@PEAPEAUTarget@ServerAim@@PEAU12@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YAXPEAPEAUTarget@ServerAim@@_J1$$QEAPEAU12@U?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::Pop_heap_hole_by_index subsys=weapons_and_combat
// @decomp va=0x140fe3fb0 symbol=??$_Sort_unchecked@PEAPEAUTarget@ServerAim@@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YAXPEAPEAUTarget@ServerAim@@0_JU?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::SortTargetsByAlignment subsys=weapons_and_combat
// @decomp va=0x140fe5920 symbol=??$?RAEAPEAUTarget@ServerAim@@AEAPEAU01@@?$_Ref_fn@UByAlignment@ServerAim@@@std@@QEAA_NAEAPEAUTarget@ServerAim@@0@Z status=cleaned name=ServerAim::RefFnByAlignmentCall subsys=weapons_and_combat
// @decomp va=0x140fe9130 symbol=??$_Med3_unchecked@PEAPEAUTarget@ServerAim@@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YAXPEAPEAUTarget@ServerAim@@00U?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::Med3_unchecked subsys=weapons_and_combat
// @decomp va=0x140fe91c0 symbol=??$_Push_heap_by_index@PEAPEAUTarget@ServerAim@@PEAU12@U?$_Ref_fn@UByAlignment@ServerAim@@@std@@@std@@YAXPEAPEAUTarget@ServerAim@@_J1$$QEAPEAU12@U?$_Ref_fn@UByAlignment@ServerAim@@@0@@Z status=cleaned name=ServerAim::Push_heap_by_index subsys=weapons_and_combat
template void std::_Sort_unchecked(Target**, Target**, ptrdiff_t, AimPredicate);
