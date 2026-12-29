// Physics (QHull): qh_printpointid — prints point IDs from a QHull point set.
#include "tier0/platform.h"

namespace
{
struct PointSet
{
    int maxsize;
    union Slot { double* point; int size; } e[1];
};
extern "C"
{
    extern double* qh_interior_point;
    extern double* qh_first_point;
    extern int qh_num_points;
    extern int qh_hull_dim;
    extern PointSet* qh_other_points;
    int qh_fprintf(void*, const char*, ...);
}

static FORCEINLINE int FindPoint(PointSet* set, double* point)
{
    int size = set->e[set->maxsize].size;
    size = size ? size - 1 : set->maxsize;
    if (size > set->maxsize)
        return -1;
    auto* it = set->e;
    for (int i = 0; i < size; ++i)
        if ((it++)->point == point)
            return i;
    return -1;
}

static FORCEINLINE int PointId(double* point)
{
    if (!point)
        return -3;
    if (point == qh_interior_point)
        return -2;
    if (point >= qh_first_point && point < qh_first_point + qh_num_points * qh_hull_dim)
        return static_cast<int>(point - qh_first_point) / qh_hull_dim;
    int i = FindPoint(qh_other_points, point);
    return i == -1 ? -1 : qh_num_points + i;
}
}

// @decomp va=0x140560220 symbol=qh_printpointid status=cleaned name=qh_printpointid subsys=physics
extern "C" DECOMP_NOINLINE void qh_printpointid(void* file, const char* label, PointSet* set)
{
    if (label)
    {
        qh_fprintf(file, "%s", label);
        if (set)
        {
            auto* it = set->e;
            double* point;
            while ((point = (it++)->point) != nullptr)
                qh_fprintf(file, " p%d", PointId(point));
        }
    }
    else if (set)
    {
        auto* it = set->e;
        double* point;
        while ((point = (it++)->point) != nullptr)
            qh_fprintf(file, " %d", PointId(point));
    }
    qh_fprintf(file, "\n");
}
