// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Vertex
{
    byte pad[0x10];
    double* point;
};
extern "C" void* g_QHullTraceFile_14D4114A8;
extern "C" int PrintStream_1401DBCB0(void*, const char*, ...);
extern "C" void QHull_PrintFunc(const char*, ...);
extern "C" int qh_delaunay_14D410B20, g_QHullTraceLevel_14D410B54, qh_skipped_14D411B10, qh_dets_14D411888;
extern "C" double qh_tolerance_14D411220, qh_factor_14D410D08;
extern "C" double* qh_data_14D411600;
extern "C" double** qh_rows_14D411608;
extern "C" void QHullError_140588280(int, void*, void*);
extern "C" int qh_pointid_w3k(double*);
extern "C" double qh_determinate(double**, int, int*);
}

// @decomp va=0x14055ea90 symbol=SimplexArea_14055EA90 status=cleaned name=qh_facetarea_simplex subsys=physics
extern "C" DECOMP_NOINLINE double SimplexArea_14055EA90(int dim, double* origin, Set* vertices, Vertex* skip,
                                                       int top, double* normal, double* offset)
{
    double* data = qh_data_14D411600;
    double** rows = qh_rows_14D411608;
    int count = 0;

    if (vertices)
    {
        void** it = vertices->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v == skip)
                continue;
            double* base = origin;
            rows[count++] = data;
            double* point = v->point;
            double* p = point;
            double* n = normal;
            if (skip)
            {
                for (int d = dim; d--; )
                    *data++ = *point++ - *base++;
            }
            else
            {
                double distance = *offset;
                for (int d = dim; d--; )
                    distance += *n++ * *p++;
                if (distance < -qh_tolerance_14D411220)
                {
                    ++qh_skipped_14D411B10;
                    return 0;
                }
                double* normalIt = normal;
                for (int d = dim; d--; )
                    *data++ = *point++ - distance * *normalIt++ - *base++;
            }
        }
    }
    if (count != dim - 1)
    {
        QHull_PrintFunc("qhull internal error (qh_facetarea_simplex): #points %d != dim %d -1\n", count, dim);
        QHullError_140588280(5, nullptr, nullptr);
    }
    rows[count] = data;
    if (qh_delaunay_14D410B20)
    {
        for (int i = 0; i < dim - 1; ++i)
            rows[i][dim - 1] = 0;
        for (int d = dim; d--; )
            *data++ = 0;
        rows[dim - 1][dim - 1] = -1;
    }
    else
    {
        double* src = normal;
        for (int d = dim; d--; )
            *data++ = *src++;
    }
    ++qh_dets_14D411888;
    int nearzero;
    double area = qh_determinate(rows, dim, &nearzero);
    if (top)
        area = -area;
    area *= qh_factor_14D410D08;
    if (g_QHullTraceLevel_14D410B54 >= 4)
        PrintStream_1401DBCB0(g_QHullTraceFile_14D4114A8, "qh_facetarea_simplex: area=%2.2g for point p%d, toporient %d, nearzero? %d\n",
                   area, qh_pointid_w3k(origin), top, nearzero);
    return area;
}
