// Qhull: finds extreme minimum and maximum input points along each dimension.
#include <float.h>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
extern "C" Set* SetTemp_140584640(int);
extern "C" __declspec(noalias) void SetLarger_1405840D0(Set**);

__forceinline void Append(Set*& result, void* facet)
{
    if (!facet)
        return;
    int* size;
    if (!result || !*(size = reinterpret_cast<int*>(&result->entries[result->capacity])))
    {
        SetLarger_1405840D0(&result);
        size = reinterpret_cast<int*>(&result->entries[result->capacity]);
    }
    void** slot = result->entries + *size - 1;
    *slot = facet;
    ++*size;
    slot[1] = nullptr;
}

extern "C"
{
    extern int qh_hull_dim, qh_IStracing, qh_scale_14D410CB8, qh_zero_14D4115D0, qh_zeroall_14D411168, qh_count_14D4115D4;
    extern double qh_min_14D411570, qh_MAXabs_coord, qh_width_14D4111C8, qh_sum_14D4111C0, qh_max_14D411580;
    extern double qh_minlast_14D4111F0, qh_maxlast_14D4111B8;
    extern double *qh_good_14D410B38, *qh_nearzero_14D411200;
    extern void* qh_ferr;
    void PrintPoints_140560220(void*, const char*, Set*);
}
}

// @decomp va=0x14055f740 symbol=qh_maxmin status=cleaned name=qh_maxmin subsys=physics
extern "C" DECOMP_NOINLINE Set* qh_maxmin(double* points, int count, int dim)
{
    if (qh_zeroall_14D411168)
        qh_zero_14D4115D0 = 1;
    qh_min_14D411570 = 0;
    qh_MAXabs_coord = 0;
    qh_width_14D4111C8 = -DBL_MAX;
    qh_sum_14D4111C0 = 0;
    qh_max_14D411580 = 0;
    qh_count_14D4115D4 = 0;
    Set* result = SetTemp_140584640(2 * dim);
    for (int k = 0; k < dim; ++k)
    {
        double *high, *low;
        if (points == qh_good_14D410B38) low = high = points + dim;
        else low = high = points;
        for (double* p = points; p < points + qh_hull_dim * count; p += qh_hull_dim)
        {
            if (p == qh_good_14D410B38)
                continue;
            if (p[k] > high[k])
                high = p;
            else if (p[k] < low[k])
                low = p;
        }
        if (k == dim - 1)
        {
            qh_minlast_14D4111F0 = low[k];
            qh_maxlast_14D4111B8 = high[k];
        }
        double size;
        if (qh_scale_14D410CB8 && k == dim - 1)
            size = qh_width_14D4111C8;
        else
        {
            size = -low[k] > high[k] ? -low[k] : high[k];
            if (qh_good_14D410B38)
            {
                double v = qh_good_14D410B38[k];
                double magnitude = -v;
                if (!(-v > v)) magnitude = v;
                size = magnitude > size ? magnitude : size;
            }
            double width = high[k] - low[k];
            if (width > qh_width_14D4111C8)
                qh_width_14D4111C8 = width;
        }
        if (size > qh_MAXabs_coord)
            qh_MAXabs_coord = size;
        qh_sum_14D4111C0 += size;
        Append(result, high);
        Append(result, low);
        qh_nearzero_14D411200[k] = qh_sum_14D4111C0 * 80.0 * DBL_EPSILON;
    }
    if (qh_IStracing >= 1)
        PrintPoints_140560220(qh_ferr, "qh_maxmin: found the max and min points (by dim):", result);
    return result;
}

