// @decomp-flags /fp:precise
// Qhull: projects degenerate input dimensions or lifts points to a paraboloid for Delaunay.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
        void* slots[3];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" int qh_IStracing, qh_hull_dim, qh_normal_size, qh_flag_14D410B80;
static FORCEINLINE void* Allocate(unsigned size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}
}

extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" void* qh_memalloc(int);
extern "C" void qh_memfree(void*, int);
extern "C" int qh_fprintf(void*, const char*, ...);
extern "C" void* qh_ferr;
extern "C" int qh_input_14D410D34, qh_count_14D410D38, qh_DELAUNAY, qh_inf_14D410AF8, qh_free_14D410D48;
extern "C" double *qh_lower_14D411188, *qh_upper_14D411180, *qh_points_14D410D40;
extern "C" void qh_projectpoints(signed char*, int, double*, int, int, double*, int);
extern "C" void qh_setdelaunay(int, int, double*);

// @decomp va=0x140560440 symbol=qh_projectinput status=cleaned name=qh_projectinput subsys=physics
extern "C" DECOMP_NOINLINE void qh_projectinput()
{
    int dim = qh_input_14D410D34;
    int count = qh_count_14D410D38;
    double maxheight = 0;
    int bytes = qh_input_14D410D34 + 1;
    signed char* project = static_cast<signed char*>(qh_memalloc(_mm_cvtsi128_si32(_mm_cvtsi32_si128(bytes))));
    memset(project, 0, bytes);
    int i;
    for (i = 0; i < qh_input_14D410D34; ++i)
        if (qh_lower_14D411188[i] == 0 && qh_upper_14D411180[i] == 0)
        {
            project[i] = -1;
            --dim;
        }
    if (qh_DELAUNAY)
    {
        ++dim;
        project[i] = 1;
        if (qh_inf_14D410AF8)
            ++count;
    }
    if (dim != qh_hull_dim)
    {
        qh_fprintf(qh_ferr, "qhull internal error (qh_projectinput): dimension after projection %d != hull_dim %d\n", dim, qh_hull_dim);
        QHullError_140588280(5, nullptr, nullptr);
    }
    double* p = static_cast<double*>(Allocate(count*dim*8));
    if (!p)
    {
        qh_fprintf(qh_ferr, "qhull error: insufficient memory to project %d points\n", qh_count_14D410D38);
        QHullError_140588280(4, nullptr, nullptr);
    }
    qh_projectpoints(project, qh_input_14D410D34+1, qh_points_14D410D40, qh_count_14D410D38, qh_input_14D410D34, p, dim);
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_projectinput: updating lower and upper_bound\n");
    qh_projectpoints(project, qh_input_14D410D34+1, qh_lower_14D411188, 1, qh_input_14D410D34+1, qh_lower_14D411188, dim+1);
    qh_projectpoints(project, qh_input_14D410D34+1, qh_upper_14D411180, 1, qh_input_14D410D34+1, qh_upper_14D411180, dim+1);
    qh_memfree(project, qh_input_14D410D34+1);
    if (qh_free_14D410D48)
    {
        double* old = qh_points_14D410D40;
        if (old)
        {
            if (!g_Allocator_14D40B538)
                g_Allocator_14D40B538 = CreateAllocator_140462930();
            g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, old);
        }
    }
    qh_points_14D410D40 = p;
    qh_free_14D410D48 = 1;
    if (qh_DELAUNAY)
    {
        if (qh_inf_14D410AF8)
        {
            double* infinity = p + qh_hull_dim * qh_count_14D410D38;
            for (i = qh_hull_dim-1; i--;)
                infinity[i] = 0;
            for (int n = qh_count_14D410D38; n--;)
            {
                double height = 0;
                for (i = qh_hull_dim-1; i--;)
                {
                    height += *p * *p;
                    infinity[i] += *p++;
                }
                *p++ = height;
                maxheight = height > maxheight ? height : maxheight;
            }
            for (i = qh_hull_dim-1; i--;)
                *p++ /= qh_count_14D410D38;
            *p = maxheight * 1.1;
            ++qh_count_14D410D38;
            if (qh_IStracing)
                qh_fprintf(qh_ferr, "qh_projectinput: projected points to paraboloid for Delaunay\n");
        }
        else
            qh_setdelaunay(qh_hull_dim, qh_count_14D410D38, p);
    }
}


