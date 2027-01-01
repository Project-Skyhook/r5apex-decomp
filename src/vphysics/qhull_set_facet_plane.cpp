// Build a facet plane from its vertices, using elimination for nearly singular simplices.
#include <cstddef>
#include <cstring>
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <math.h>
#include <float.h>
namespace HullPlane
{
struct Vertex
{
    byte padding[16];
    double* point;
    byte padding2[12];
    unsigned id;
};
struct Set
{
    int capacity, pad;
    Vertex* slots[];
};
struct Facet
{
    double furthest, maxOutside, offset, *normal;
    byte pad[32];
    Set *vertices, *ridges;
    byte pad2[28];
    int id;
    unsigned flags;
};
static_assert(offsetof(Facet, vertices) == 0x40 && offsetof(Facet, flags) == 0x70, "Facet layout");
static_assert(offsetof(Vertex, id) == 0x24, "Vertex identifier");
struct Block
{
    Block* next;
};
extern "C"
{
    extern int normalBytes_14D4114B8, planes_14D411C70, quick_14D4116DC, *indices_14D4116A8;
    extern Block** free_14D411698;
    extern int trace_14D410B54, furthest_14D411554, merges_14D411C90, random_14D410C80, seed_14171D11C;
    extern Facet* traceFacet_14D4114F8;
    extern double *buffer_14D411600, **rows_14D411608, randomScale_14D410C90, randomOffset_14D410C98;
    extern int delaunay_14D410B20, upper_14D410CF4, precision_14D410C68, traceLevel_14D410CD8,
        savedRandom_14D411658;
    extern int force_14D410B2C, done_14D4115B4, formats_14D410BF0[28], tests_14D4118B8, num_14D411AF8;
    extern double roundoff_14D411190, joggle_14D411560, sum_14D411B00, max_14D411B08, maxOutside_14D411570,
        traceDist_14D410CE8;
    extern void *err_14D4114A8, *out_14D4114A0;
    extern double *interior_14D4114B0, *first_14D410D40;
    extern int count_14D410D38, dim_14D410D30;
    struct Points
    {
        int capacity, pad;
        double* slots[];
    };
    extern Points* other_14D4115F0;
    int Print_1401DBCB0(void*, const char*, ...);

    double* Alloc_140572950(int);
    void Summary_14055A920(void*);
    void SetDet_14055D7F0(int, double**, double*, int, double*, double*, int*);
    void SetGauss_14055DEE0(int, double**, double*, int, double*, double*, int*);
    int Orient_14055FF60(Facet*);
    void Error_14058A1C0(const char*, ...);
    void PrintFacet_14056E130(void*, Facet*);
    void PrintRidges_14056E9B0(void*, Facet*);
    void PrintNeighbors_14056FFC0(void*, int, Facet*, Facet*);
    void Dist_14055B4F0(double*, Facet*, double*);
}
static DECOMP_NOINLINE int PointId_14057D980(double* p)
{
    if (!p)
        return -3;
    if (p == interior_14D4114B0)
        return -2;
    u64 delta = reinterpret_cast<u64>(p) - reinterpret_cast<u64>(first_14D410D40);
    if (delta < u64(count_14D410D38) * dim_14D410D30 * sizeof(double))
        return int(delta / sizeof(double)) / dim_14D410D30;
    Points* set = other_14D4115F0;
    if (!set)
        return -1;
    int capacity = set->capacity;
    if (capacity < 0)
        return -1;
    int size;
    memcpy(&size, &set->slots[capacity], sizeof(size));
    if (size < 0 || (size && size - 1 > capacity))
        return -1;
    int n = size ? size - 1 : capacity;
    double** it = set->slots;
    for (int i = 0; i < n; ++i)
        if (*it++ == p)
            return count_14D410D38 + i;
    return -1;
}
static FORCEINLINE void Trace(Facet* b, const char* label)
{
    if (err_14D4114A8)
    {
        if (b)
        {
            Error_14058A1C0("%s FACET:\n", label);
            void* fp = err_14D4114A8;
            PrintFacet_14056E130(fp, b);
            if (b->ridges)
                PrintRidges_14056E9B0(fp, b);
        }
        if (out_14D4114A0 && force_14D410B2C && b && !done_14D4115B4 && !trace_14D410B54)
        {
            Error_14058A1C0("ERRONEOUS and NEIGHBORING FACETS to output\n");
            for (int i = 0; i < 28; ++i)
                PrintNeighbors_14056FFC0(out_14D4114A0, formats_14D410BF0[i], b, nullptr);
        }
    }
}

static FORCEINLINE double Scale(int& seed)
{
    int x = int(unsigned(seed) * 16807u - unsigned(seed / 127773) * 2147483647u);
    if (x > 0)
        seed = x;
    else
        seed = x + 2147483647;
    return double(seed) * randomScale_14D410C90 + randomOffset_14D410C98;
}
// @decomp va=0x14055d090 symbol=HullPlane_14055D090 status=cleaned name=qh_setfacetplane subsys=physics
extern "C" DECOMP_NOINLINE void HullPlane_14055D090(Facet* f)
{
    Vertex* anchor = f->vertices->slots[0];
    double* first;
    int oldTrace = 0;
    {
        int nearZero;

        nearZero = 0;
        int bytes = normalBytes_14D4114B8;
        first = anchor->point;
        ++planes_14D411C70;
        if (!f->normal)
        {
            Block** list = free_14D411698 + indices_14D4116A8[bytes];
            f->normal = reinterpret_cast<double*>(*list);
            if (f->normal)
            {
                ++quick_14D4116DC;
                *list = (*list)->next;
            }
            else
                f->normal = Alloc_140572950(bytes);
        }
        if (f == traceFacet_14D4114F8)
        {
            oldTrace = trace_14D410B54;
            trace_14D410B54 = 5;
            Error_14058A1C0("qh_setfacetplane: facet f%d created.\n", f->id);
            Error_14058A1C0("  Last point added to hull was p%d.", furthest_14D411554);
            if (merges_14D411C90)
                Print_1401DBCB0(err_14D4114A8, "  Last merge was #%d.", merges_14D411C90);
            Error_14058A1C0("\n\nCurrent summary is:\n");
            Summary_14055A920(err_14D4114A8);
        }
        if (dim_14D410D30 <= 4)
        {
            int row = 0;
            if (random_14D410C80)
            {
                double* data = buffer_14D411600;
                if (f->vertices)
                {
                    Vertex** it = f->vertices->slots;
                    if (*it)
                    {
                        int seed = seed_14171D11C;
                        while (Vertex* v = *it)
                        {
                            ++it;
                            rows_14D411608[row++] = data;

                            double* p = v->point;
                            int k = dim_14D410D30;
                            if (k)
                            {
                                for (; k--;)
                                {
                                    *data++ = *p++ * Scale(seed);
                                }
                                seed_14171D11C = seed;
                            }
                        }
                    }
                }
            }
            else if (f->vertices)
            {
                Vertex** it = f->vertices->slots;
                while (Vertex* v = *it)
                {
                    ++it;
                    rows_14D411608[row++] = v->point;
                }
            }
            SetDet_14055D7F0(dim_14D410D30, rows_14D411608, first, (f->flags >> 11) & 1, f->normal, &f->offset,
                             &nearZero);
        }
        // Form the difference matrix relative to the first vertex.
        if (dim_14D410D30 > 4 || nearZero)
        {
            int row = 0;
            double* data = buffer_14D411600;
            if (f->vertices)
            {
                Vertex** it = f->vertices->slots;
                while (Vertex* v = *it)
                {
                    ++it;
                    if (v->point == first)
                        continue;
                    rows_14D411608[row++] = data;
                    double *p = v->point, *q = first;
                    for (int k = dim_14D410D30; k--;)
                        *data++ = *p++ - *q++;
                }
            }
            rows_14D411608[row] = data;
            if (random_14D410C80)
            {
                data = buffer_14D411600;
                if (dim_14D410D30 - 1)
                {
                    int seed = seed_14171D11C;
                    for (int i = dim_14D410D30 - 1; i--;)
                    {
                        int k = dim_14D410D30;
                        if (k)
                        {
                            do
                            {
                                *data *= Scale(seed);
                                ++data;
                            } while (--k);
                            seed_14171D11C = seed;
                        }
                    }
                }
            }
            SetGauss_14055DEE0(dim_14D410D30, rows_14D411608, first, (f->flags >> 11) & 1, f->normal,
                               &f->offset, &nearZero);
            if (nearZero && Orient_14055FF60(f) && trace_14D410B54)
                Print_1401DBCB0(
                    err_14D4114A8,
                    "qh_setfacetplane: flipped orientation after testing interior_point during p%d\n",
                    furthest_14D411554);
        }
        f->flags &= ~0x10000u;
        if (delaunay_14D410B20)
        {
            if (upper_14D410CF4)
            {
                if (f->normal[dim_14D410D30 - 1] >= 2.0 * roundoff_14D411190)
                    f->flags |= 0x10000;
            }
            else if (f->normal[dim_14D410D30 - 1] > -2.0 * roundoff_14D411190)
                f->flags |= 0x10000;
        }
    }
    // Measure the actual distances without perturbing the input coordinates.
    if (precision_14D410C68 || trace_14D410B54 || traceLevel_14D410CD8 || joggle_14D411560 < DBL_MAX)
    {
        double d;
        savedRandom_14D411658 = random_14D410C80;
        random_14D410C80 = 0;
        if (f->vertices)
        {
            Vertex** it = f->vertices->slots;
            while (Vertex* v = *it)
            {
                ++it;
                if (v->point == first)
                    continue;
                ++tests_14D4118B8;
                Dist_14055B4F0(v->point, f, &d);
                d = fabs(d);
                ++num_14D411AF8;
                sum_14D411B00 += d;
                if (d > max_14D411B08)
                {
                    max_14D411B08 = d;
                    if (!(d > maxOutside_14D411570))
                        continue;
                    maxOutside_14D411570 = d;
                    if (!(d > traceDist_14D410CE8))
                        continue;
                }
                else if (!(-d > traceDist_14D410CE8))
                    continue;
                Error_14058A1C0("qh_setfacetplane: ====== vertex p%d (v%d) increases max_outside to %2.2g for "
                                "new facet f%d last p%d\n",
                                PointId_14057D980(v->point), v->id & 0xffffff, d, f->id, furthest_14D411554);
                Trace(f, "DISTANT");
            }
        }
        random_14D410C80 = savedRandom_14D411658;
        if (trace_14D410B54 >= 3)
        {
            Error_14058A1C0("qh_setfacetplane: f%d offset %2.2g normal: ", f->id, f->offset);
            for (int i = 0; i < dim_14D410D30; ++i)
                Error_14058A1C0("%2.2g ", f->normal[i]);
            Error_14058A1C0("\n");
        }
    }
    if (f == traceFacet_14D4114F8)
        trace_14D410B54 = oldTrace;
}
} // namespace HullPlane
