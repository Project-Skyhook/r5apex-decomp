// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

// --- Merged from vphysics_ops_fpprecise.cpp ---
namespace ag_u0 {
// Source Engine: QHull geometry/facet/ridge helpers and damping utility compiled with /fp:precise.

struct QhVertex
{
    QhVertex* next;  // +0x00
    u8 pad08[0x08];
    double* point;   // +0x10
    void* neighbors; // +0x18
    u32 visitid;     // +0x20
    u32 id;          // +0x24
};

struct QhFacet
{
    QhFacet* next;     // +0x00
    double offset;     // +0x08
    u8 pad10[0x08];
    void* center;      // +0x18
    void* extra20;     // +0x20
    void* normal;      // +0x28
    u8 pad30[0x08];
    QhFacet* next38;   // +0x38
    void* vertices;    // +0x40
    void* ridges;      // +0x48
    void* neighbors;   // +0x50
    void* outsideset;  // +0x58
    void* coplanarset; // +0x60
    u32 visitid;       // +0x68
    u32 id;            // +0x6c
    u32 bits;          // +0x70
    u8 pad74[0x04];
}; // size 0x78

struct QhRidge
{
    void* p0; // +0x00
    void* p1; // +0x08
    void* p2; // +0x10
    u32 id;   // +0x18
    u32 pad1c;
}; // size 0x20

struct QhMem
{
    u8 pad00[0x80];
    s32 ridgeIndex; // +0x80
    u8 pad84[0x15c];
    s32 facetIndex; // +0x1e0
};

// QHull global state
extern s32 g_qhullDim;              // 0x14d410d30
extern s32 g_qhullRandomDist;       // 0x14d410c80
extern s32 g_qhullSeed;             // 0x14171d11c
extern double g_qhullRandomFactor;  // 0x14d410c88
extern s32 g_qhullTraceLevel;       // 0x14d410b54
extern void* g_qhullTraceFile;      // 0x14d4114a8
extern QhMem* g_qhullMem;           // 0x14d4116a8
extern void** g_qhullFreeList;      // 0x14d411698
extern s32 g_qhullNumFreeShort;     // 0x14d4116dc
extern s32 g_qhullNumFreeLong;      // 0x14d4116ec
extern s32 g_qhullFacetId;          // 0x14d411538
extern s32 g_qhullFacetTailId;      // 0x14d4114f4
extern QhFacet* g_qhullFacetTail;   // 0x14d4114f8
extern QhFacet* g_qhullFacetNext;   // 0x14d411558
extern s32 g_qhullPreMerge;         // 0x14d410b2c
extern s32 g_qhullAngleDist;        // 0x14d410ae8
extern double g_qhullMaxOutside;    // 0x14d410af0
extern double g_qhullDistRound;     // 0x14d4111a8
extern s32 g_qhullKeepMin;          // 0x14d410b80
extern double g_qhullDistMax;       // 0x14d411560
extern double g_qhullMaxOutside2;   // 0x14d4115a0
extern s32 g_qhullPreMerge2;        // 0x14d410bc8
extern s32 g_qhullMergeExact;       // 0x14d410c64
extern double g_qhullOneMerge;      // 0x14d4111b0
extern s32 g_qhullRidgeCount;       // 0x14d411ca8
extern s32 g_qhullRidgeId;          // 0x14d41153c
extern s32 g_qhullNormalSize;       // 0x14d4114b8
extern s32 g_qhullCenterSize;       // 0x14d4114bc
extern s32 g_qhullIsHullDimOne;     // 0x14d411550
extern s32 g_qhullKeepCoplanar;     // 0x14d410b5c
extern s32 g_qhullKeepNearInside;   // 0x14d410b60
extern QhFacet* g_qhullFacetList;   // 0x14d4114c8
extern double g_qhullMaxVertex;     // 0x14d411580
extern s32 g_qhullNumDist;          // 0x14d4117a0
extern QhVertex* g_qhullNewVertList;// 0x14d411520
extern QhFacet* g_qhullNewFacetList;// 0x14d4114e0
extern QhFacet* g_qhullVisibleList; // 0x14d4114e8
extern s32 g_qhullNumVisible;       // 0x14d4114f0
extern s32 g_qhullTotalVisible;     // 0x14d411588
extern s32 g_qhullStatNewVert;      // 0x14d411d00
extern s32 g_qhullStatMaxVert;      // 0x14d411d08
extern s32 g_qhullStatNewFacet;     // 0x14d411ae8
extern s32 g_qhullStatMaxFacet;     // 0x14d411af0

extern "C" {
    void speex_warning_int(void* fp, const char* fmt, ...);                                             // 0x1401dbcb0
    void* qh_memalloc(s32 size);                                                                        // 0x140572950
    void qh_memfree(void* p, s32 size);                                                                 // 0x140572b40
    void* QHull_Memset(void* dst, s32 val, size_t len);                                                 // 0x14119ffd0
    void* qh_setnew(s32 size);                                                                          // 0x1405841b0
    void qh_setfree(void** setp);                                                                       // 0x140584010
    void qh_setcompact(void* set);                                                                      // 0x140583d10
    void qh_removefacet(QhFacet* f);                                                                    // 0x14057da10
    void qh_detroundoff();                                                                              // 0x14055ffe0
    double QHull_Sqrt(double x);                                                                        // 0x1411ce2f8
    double* qh_voronoi_center(QhVertex* a, QhVertex* b, void* c, double* outDist);                      // 0x140567810
    s32 qh_pointid(void* pt);                                                                           // 0x14057d980
    void QHull_Strcpy(char* dst, const char* src);                                                      // 0x1401dbd00
    void QHull_PrintFunc(const char* fmt, ...);                                                         // 0x14058a1c0
    void** QHull_GetStderr();                                                                           // 0x1401b5a00
    s32 QHull_Vfprintf(void* stream, const char* fmt, size_t maxLen, const char* userFmt, void* loc, va_list ap); // 0x1411abf48
    double* qh_projectpoint(double* pt, QhFacet* f, double dist);                                       // 0x14055cfe0
    void qh_distplane(void* pt, QhFacet* f, double* out);                                               // 0x14055b4f0
    float Phys_GetScaleFactor(s32 mode);                                                                // 0x1405acfa0
}

// @decomp va=0x14055c8e0 symbol=QHull_GetAngle status=cleaned name=sub_14055c8e0 subsys=physics
extern "C" DECOMP_NOINLINE double QHull_GetAngle(double* v1, double* v2)
{
    double sum = 0.0;
    s32 k = g_qhullDim;
    while (k--)
        sum += *v1++ * *v2++;
    if (g_qhullRandomDist)
    {
        s32 s = g_qhullSeed;
        s = 16807 * (s % 127773) - 2836 * (s / 127773);
        g_qhullSeed = (s > 0) ? s : (s + 2147483647);
        double r = (double)g_qhullSeed * 2.0 / 2147483646.0 - 1.0;
        sum += r * g_qhullRandomFactor;
    }
    if (g_qhullTraceLevel >= 4)
        speex_warning_int(g_qhullTraceFile, "qh_getangle: %2.2g\n", sum);
    return sum;
}

// @decomp va=0x14057d7c0 symbol=QHull_NewFacet status=cleaned name=sub_14057d7c0 subsys=physics
extern "C" DECOMP_NOINLINE QhFacet* QHull_NewFacet()
{
    s32 idx = g_qhullMem->facetIndex;
    QhFacet* f = (QhFacet*)g_qhullFreeList[idx];
    if (f)
    {
        g_qhullNumFreeShort++;
        g_qhullFreeList[idx] = *(void**)g_qhullFreeList[idx];
    }
    else
    {
        f = (QhFacet*)qh_memalloc(0x78);
    }
    QHull_Memset(f, 0, 0x78);
    if (g_qhullFacetId == g_qhullFacetTailId)
        g_qhullFacetTail = f;
    f->id = g_qhullFacetId++;
    f->neighbors = qh_setnew(g_qhullDim);
    f->next = nullptr;
    if (g_qhullPreMerge && g_qhullAngleDist)
        f->offset = g_qhullMaxOutside;
    else
        f->offset = g_qhullDistRound;
    f->bits |= 0x41200u;
    if (g_qhullTraceLevel >= 4)
        speex_warning_int(g_qhullTraceFile, "qh_newfacet: created facet f%d\n", f->id);
    return f;
}

// @decomp va=0x140569130 symbol=QHull_GetDistanceBounds status=cleaned name=sub_140569130 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_GetDistanceBounds(void* unused, double* outMin, double* outMax)
{
    (void)unused;
    const double BIG = 8.988465674311579e+307;
    if (!g_qhullKeepMin && !(BIG > g_qhullDistMax))
    {
        *outMin = 0.0;
        *outMax = 0.0;
        return;
    }
    qh_detroundoff();
    double d = g_qhullMaxOutside2;
    if (g_qhullDistMax < BIG)
        d -= QHull_Sqrt((double)g_qhullDim) * g_qhullDistMax;
    *outMin += d;
    *outMax -= d;
    if (g_qhullPreMerge2 || g_qhullMergeExact)
    {
        *outMin += g_qhullOneMerge * 0.002;
        *outMax -= g_qhullOneMerge * 0.002;
    }
}

// @decomp va=0x140572510 symbol=QHull_PrintRidge status=cleaned name=sub_140572510 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_PrintRidge(void* fp, QhVertex* v1, QhVertex* v2, void* ctx)
{
    if (!fp)
        return;
    double dist;
    double* center = qh_voronoi_center(v1, v2, ctx, &dist);
    speex_warning_int(fp, "%d %d %d ", g_qhullDim + 2, qh_pointid(v1->point), qh_pointid(v2->point));
    for (s32 i = 0; i < g_qhullDim - 1; ++i)
        speex_warning_int(fp, "%6.16g ", center[i]);
    speex_warning_int(fp, "%6.16g ", dist);
    speex_warning_int(fp, "\n");
}

// @decomp va=0x14057d8b0 symbol=QHull_NewRidge status=cleaned name=sub_14057d8b0 subsys=physics
extern "C" DECOMP_NOINLINE QhRidge* QHull_NewRidge()
{
    s32 idx = g_qhullMem->ridgeIndex;
    void** slot = &g_qhullFreeList[idx];
    QhRidge* r = (QhRidge*)*slot;
    if (r)
    {
        g_qhullNumFreeShort++;
        *slot = *(void**)*slot;
    }
    else
    {
        r = (QhRidge*)qh_memalloc(0x20);
    }
    r->p0 = nullptr;
    r->p1 = nullptr;
    r->p2 = nullptr;
    *(u64*)&r->id = 0;
    g_qhullRidgeCount++;
    if (g_qhullRidgeId == 0xffffff)
        QHull_PrintFunc("qhull warning: more than %d ridges.  Id field overflows and two ridges\nmay have the same identifier.  Otherwise output ok.\n", g_qhullRidgeId);
    r->id = (r->id & ~0xffffffu) | (g_qhullRidgeId & 0xffffffu);
    g_qhullRidgeId++;
    if (g_qhullTraceLevel >= 4)
        speex_warning_int(g_qhullTraceFile, "qh_newridge: created ridge r%d\n", r->id & 0xffffffu);
    return r;
}

// @decomp va=0x14058a1c0 symbol=QHull_PrintFunc status=cleaned name=QHull_PrintFunc subsys=physics
extern "C" DECOMP_NOINLINE void QHull_PrintFunc(const char* fmt, ...)
{
    char buf[10000];
    QHull_Memset(buf, 0, 1000);
    QHull_Strcpy(buf, "ERROR: ");
    va_list args;
    va_start(args, fmt);
    void* stream = *QHull_GetStderr();
    QHull_Vfprintf((void*)((uintptr_t)stream | 1), buf, (size_t)-1, fmt, nullptr, args);
    va_end(args);
}

// @decomp va=0x14057bc90 symbol=QHull_DelFacet status=cleaned name=sub_14057bc90 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_DelFacet(QhFacet* facet)
{
    if (g_qhullTraceLevel >= 5)
        speex_warning_int(g_qhullTraceFile, "qh_delfacet: delete f%d\n", facet->id);

    if (facet == g_qhullFacetTail)
        g_qhullFacetTail = nullptr;
    if (facet == g_qhullFacetNext)
        g_qhullFacetNext = nullptr;

    qh_removefacet(facet);

    if (facet->center)
    {
        g_qhullNumFreeLong++;
        s32 idx = ((s32*)g_qhullMem)[g_qhullNormalSize];
        void** slot = &g_qhullFreeList[idx];
        *(void**)facet->center = *slot;
        *slot = facet->center;
    }

    if (g_qhullIsHullDimOne == 1)
    {
        if (facet->normal)
        {
            g_qhullNumFreeLong++;
            s32 idx = ((s32*)g_qhullMem)[g_qhullCenterSize];
            void** slot = &g_qhullFreeList[idx];
            *(void**)facet->normal = *slot;
            *slot = facet->normal;
        }
    }
    else
    {
        if (facet->normal)
        {
            g_qhullNumFreeLong++;
            s32 idx = ((s32*)g_qhullMem)[g_qhullNormalSize];
            void** slot = &g_qhullFreeList[idx];
            *(void**)facet->normal = *slot;
            *slot = facet->normal;
        }
    }

    qh_setfree(&facet->neighbors);
    if (facet->ridges)
        qh_setfree(&facet->ridges);
    qh_setfree(&facet->vertices);
    if (facet->outsideset)
        qh_setfree(&facet->outsideset);
    if (facet->coplanarset)
        qh_setfree(&facet->coplanarset);

    g_qhullNumFreeLong++;
    s32 fidx = g_qhullMem->facetIndex;
    void** slot = &g_qhullFreeList[fidx];
    *(void**)facet = *slot;
    *slot = facet;
}

// @decomp va=0x14056cbf0 symbol=QHull_PrintLine3Geom status=cleaned name=sub_14056cbf0 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_PrintLine3Geom(void* fp, double* p1, double* p2, QhFacet* facet, double dist, double* color)
{
    if (!fp)
        return;
    speex_warning_int(fp, "VECT 1 2 1 2 1 # f%d\n", facet->id);
    double* a = p1;
    double* b = p2;
    if (dist != 0.0)
    {
        a = qh_projectpoint(p1, facet, -dist);
        b = qh_projectpoint(p2, facet, -dist);
    }
    speex_warning_int(fp, "%8.4g %8.4g %8.4g\n%8.4g %8.4g %8.4g\n", a[0], a[1], 0.0, b[0], b[1], 0.0);
    if (dist != 0.0)
    {
        qh_memfree(a, g_qhullNormalSize);
        qh_memfree(b, g_qhullNormalSize);
    }
    speex_warning_int(fp, "%8.4g %8.4g %8.4g 1.0\n", color[0], color[1], color[2]);
}

// @decomp va=0x140583030 symbol=QHull_FilterCoplanarSets status=cleaned name=sub_140583030 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_FilterCoplanarSets()
{
    if (!g_qhullKeepCoplanar && !g_qhullKeepNearInside)
    {
        for (QhFacet* f = g_qhullFacetList; f && f->next38; f = f->next38)
        {
            if (f->coplanarset)
                qh_setfree(&f->coplanarset);
        }
        return;
    }
    if (g_qhullKeepCoplanar && g_qhullKeepNearInside)
        return;

    double thresh = g_qhullMaxVertex - g_qhullDistRound;
    if (8.988465674311579e+307 > g_qhullDistMax)
    {
        double e = QHull_Sqrt((double)g_qhullDim) * g_qhullDistMax;
        thresh = thresh - e - e;
    }

    s32 numDist = 0;
    for (QhFacet* f = g_qhullFacetList; f && f->next38; f = f->next38)
    {
        if (f->coplanarset)
        {
            void** p = (void**)f->coplanarset + 1;
            void* pt;
            while ((pt = *p++) != nullptr)
            {
                double dist;
                numDist++;
                qh_distplane(pt, f, &dist);
                if (thresh > dist)
                {
                    if (!g_qhullKeepNearInside)
                        p[-1] = nullptr;
                }
                else
                {
                    if (!g_qhullKeepCoplanar)
                        p[-1] = nullptr;
                }
            }
            qh_setcompact(f->coplanarset);
        }
    }
    g_qhullNumDist += numDist;
}

// @decomp va=0x140583760 symbol=QHull_ResetLists status=cleaned name=sub_140583760 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_ResetLists(s32 stats)
{
    QhVertex* v;
    QhFacet* f;
    s32 fcnt = 0;
    s32 vcnt = 0;
    if (stats)
    {
        for (v = g_qhullNewVertList; v && v->next; v = v->next)
            vcnt++;
        for (f = g_qhullNewFacetList; f && f->next38; f = f->next38)
            fcnt++;
        g_qhullStatNewVert += vcnt;
        if (g_qhullStatMaxVert < vcnt)
            g_qhullStatMaxVert = vcnt;
        g_qhullStatNewFacet += fcnt;
        if (g_qhullStatMaxFacet < fcnt)
            g_qhullStatMaxFacet = fcnt;
    }
    for (v = g_qhullNewVertList; v && v->next; v = v->next)
        v->id &= ~0x10000000u;
    g_qhullNewVertList = nullptr;
    for (f = g_qhullNewFacetList; f && f->next38; f = f->next38)
        f->bits &= ~0x200u;
    g_qhullNewFacetList = nullptr;
    for (f = g_qhullVisibleList; f && (f->bits & 0x400u); f = f->next38)
    {
        f->bits &= ~0x400u;
        f->extra20 = nullptr;
    }
    g_qhullVisibleList = nullptr;
    g_qhullNumVisible = 0;
    g_qhullTotalVisible = 0;
}

// @decomp va=0x1405ad1a0 symbol=Phys_ApplyDampingFactor status=cleaned name=sub_1405ad1a0 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_ApplyDampingFactor(float val, s32 mode, float* out)
{
    float factor = Phys_GetScaleFactor(mode);
    if (1.1920928955078125e-07f >= factor)
    {
        *out = val;
        return;
    }
    double dFactor = (double)factor;
    float fAbs = (float)fabs((double)val);
    double dFAbs = (double)fAbs;
    if (dFactor >= dFAbs || factor == 1.0f)
    {
        *out = 0.0f;
        return;
    }
    if (mode != 0)
    {
        *out = val;
        return;
    }
    *out = (float)((dFAbs - dFactor) / ((double)(1.0f - factor) * dFAbs)) * val;
}
} // namespace ag_u0

// --- Merged from vphysics_ops_fpprecise_2.cpp ---
namespace ag_u1 {
// Source Engine: QHull precision restart helper compiled with /fp:precise.

extern "C" {
    void speex_warning_int(void* fp, const char* fmt, const char* msg); // 0x1401dbcb0
    __declspec(noreturn) void QHull_LongJmp(void* env, s32 val);        // 0x14119e7d0
}

extern s32 g_QHullFlagA;     // 0x14d411548
extern s32 g_QHullFlagB;     // 0x14d410bc0
extern s32 g_QHullFlagC;     // 0x14d410b78
extern double g_QHullDist;   // 0x14d411560
extern s32 g_QHullPrintFlag; // 0x14d410b54
extern void* g_QHullStream;  // 0x14d4114a8
extern u8 g_QHullJmpBuf[];   // 0x14d411370

// @decomp va=0x14055a8b0 symbol=QHull_PrecisionRestart status=cleaned name=sub_14055a8b0 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_PrecisionRestart(const char* reason)
{
    if (g_QHullFlagA && !g_QHullFlagB && !g_QHullFlagC && g_QHullDist < 8.988465674311579e+307)
    {
        if (g_QHullPrintFlag)
            speex_warning_int(g_QHullStream, "qh_precision: qhull restart because of %s\n", reason);
        QHull_LongJmp(g_QHullJmpBuf, 3);
    }
}
} // namespace ag_u1

// --- Merged from vphysics_ops_fpprecise_3.cpp ---
namespace ag_u2 {
// Physics helper compiled with precise floating-point semantics.


typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" {
    extern u8 g_VarPoolBase_w3f_pp[];
}

// @decomp va=0x140587930 size=72 status=cleaned symbol=VarPool_CompareDefault_w3f
extern "C" DECOMP_NOINLINE s32 VarPool_CompareDefault_w3f(s32 idx) {
    s64 i = idx;
    u8 type = *reinterpret_cast<u8*>(g_VarPoolBase_w3f_pp + 0xe74 + i);
    return (static_cast<signed char>(type) > 5 &&
        *reinterpret_cast<double*>(g_VarPoolBase_w3f_pp + i * 8) ==
        *reinterpret_cast<double*>(g_VarPoolBase_w3f_pp + 0xff8 + static_cast<s64>(type) * 8))
        || (static_cast<signed char>(type) < 5 &&
        *reinterpret_cast<u32*>(g_VarPoolBase_w3f_pp + i * 8) ==
        *reinterpret_cast<u32*>(g_VarPoolBase_w3f_pp + 0xff8 + static_cast<s64>(type) * 8));
}
} // namespace ag_u2
