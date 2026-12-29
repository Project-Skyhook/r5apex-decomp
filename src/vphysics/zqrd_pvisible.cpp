#include "tier0/platform.h"

namespace
{
struct Set
{
    int capacity, pad;
    void* entries[1];
};
struct Facet
{
    byte pad[0x20];
    Facet* cycle;
    byte pad2[0x10];
    Facet* next;
    Set* vertices;
    Set* ridges;
    Set* neighbors;
    Set* outside;
    Set* coplanar;
    unsigned visit;
    int id;
    unsigned flags;
};

struct Vertex
{
    byte pad[0x10];
    double* point;
};
extern "C" int qh_IStracing, qh_onlymax_14D410BB4, qh_numoutside_14D411530;
extern "C" unsigned qh_facets_14D411538;
extern "C" double qh_maxplane_14D411578, qh_outside_14D410AF0;
extern "C" int qh_interior_14D410B60, qh_keep_14D410D2C, qh_coplanar_14D410B5C;
extern "C" Facet* qh_visible_14D4114E8;
extern "C" Facet* qh_newfacet_14D4114E0;
extern "C" Set* qh_deleted_14D4115F8;
extern "C" int SetSize_1405845C0(Set*);
extern "C" void PartitionPoint_14055A440(double*, Facet*);
extern "C" void PartitionCoplanar_14055A190(double*, Facet*, double*);
extern "C" __declspec(noreturn) void CycleError_140581430(Facet*);
extern "C" void* qh_ferr;
extern "C" int qh_fprintf(void*, const char*, ...);
}

// @decomp va=0x14055a6c0 symbol=qh_partitionvisible status=matched name=qh_partitionvisible subsys=physics
extern "C" DECOMP_NOINLINE void qh_partitionvisible(int, int* __restrict outside)
{
    int coplanar = 0;
    if (qh_onlymax_14D410BB4 && qh_maxplane_14D411578 > qh_outside_14D410AF0)
        qh_outside_14D410AF0 = qh_maxplane_14D411578;
    *outside = 0;
    for (Facet* f = qh_visible_14D4114E8; f && (f->flags & 0x400); f = f->next)
    {
        if (!f->outside && !f->coplanar)
            continue;
        Facet* replacement = f->cycle;
        unsigned count = 0;
        while (replacement && (replacement->flags & 0x400))
        {
            replacement = replacement->cycle;
            if (count++ > qh_facets_14D411538)
                CycleError_140581430(f);
        }
        if (!replacement)
            replacement = qh_newfacet_14D4114E0;
        if (f->outside)
        {
            int n = SetSize_1405845C0(f->outside);
            qh_numoutside_14D411530 -= n;
            *outside += n;
            if (f->outside)
            {
                void** it = f->outside->entries;
                while (double* point = static_cast<double*>(*it))
                {
                    ++it;
                    PartitionPoint_14055A440(point, replacement);
                }
            }
        }
        if (f->coplanar && (qh_coplanar_14D410B5C + qh_interior_14D410B60 + qh_keep_14D410D2C))
        {
            coplanar += SetSize_1405845C0(f->coplanar);
            if (f->coplanar)
            {
                void** it = f->coplanar->entries;
                while (double* point = static_cast<double*>(*it))
                {
                    ++it;
                    PartitionCoplanar_14055A190(point, replacement, nullptr);
                }
            }
        }
    }
    if (qh_deleted_14D4115F8)
    {
        void** it = qh_deleted_14D4115F8->entries;
        while (Vertex* v = static_cast<Vertex*>(*it))
        {
            ++it;
            if (v->point)
                PartitionCoplanar_14055A190(v->point, qh_newfacet_14D4114E0, nullptr);
        }
    }
    if (qh_IStracing >= 1)
        qh_fprintf(qh_ferr, "qh_partitionvisible: partitioned %d points from outsidesets and %d points from coplanarsets\n", *outside, coplanar);
}


