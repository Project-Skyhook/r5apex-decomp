// Source Engine: Physics qhull diagnostics, memory size registration, facet selection, and unique vector scaling.
#include "tier0/platform.h"

// =============================================================================
// 0x140570cb0 qh_printridge / 0x140581390 qh_furthestnext
// =============================================================================
struct QhullFacet
{
    f64 furthestdist;   // +0x00
    u8 pad08[0x30];
    QhullFacet* next;   // +0x38
    u8 pad40[0x18];
    void* outsideset;   // +0x58
    u8 pad60[0x0c];
    s32 id;             // +0x6c
};

struct QhullRidge
{
    void* vertices;     // +0x00
    QhullFacet* top;    // +0x08
    QhullFacet* bottom; // +0x10
    u32 flags;          // +0x18
};

extern QhullFacet* g_QhullFacetList; // 0x14d4114c8
extern QhullFacet* g_QhullFacetTail; // 0x14d4114d8
extern s32 g_QhullTrace;             // 0x14d410b54
extern void* g_QhullErrFile;         // 0x14d4114a8
extern "C" void __fastcall qh_removefacet(QhullFacet* f); // 0x14057da10
extern "C" void __fastcall qh_prependfacet(QhullFacet* f, QhullFacet** list); // 0x1405833f0
extern "C" void __cdecl qh_log(void* fp, const char* fmt, ...); // 0x1401dbcb0
extern "C" void __fastcall qh_printvertexlist(void* fp, const char* msg, void* verts); // 0x1405713a0

// @decomp va=0x140570cb0 symbol=qh_printridge status=cleaned name=qh_printridge subsys=physics
extern "C" DECOMP_NOINLINE void qh_printridge(void* fp, const QhullRidge* ridge)
{
    if (!fp)
        return;

    qh_log(fp, "     - r%d", ridge->flags & 0xffffff);
    if (ridge->flags & 0x2000000)
        qh_log(fp, " tested");
    if (ridge->flags & 0x4000000)
        qh_log(fp, " nonconvex");
    qh_log(fp, "\n");
    qh_printvertexlist(fp, "           vertices:", ridge->vertices);
    if (ridge->top && ridge->bottom)
        qh_log(fp, "           between f%d and f%d\n", ridge->top->id, ridge->bottom->id);
}

// @decomp va=0x140581390 symbol=qh_furthestnext status=cleaned name=qh_furthestnext subsys=physics
extern "C" DECOMP_NOINLINE void qh_furthestnext(void)
{
    QhullFacet* maxfacet = nullptr;
    f64 maxdist = -1.7976931348623157e+308;
    for (QhullFacet* facet = g_QhullFacetList; facet && facet->next; facet = facet->next)
    {
        if (facet->outsideset && facet->furthestdist > maxdist)
        {
            maxfacet = facet;
            maxdist = facet->furthestdist;
        }
    }
    if (maxfacet)
    {
        qh_removefacet(maxfacet);
        qh_prependfacet(maxfacet, &g_QhullFacetTail);
        if (g_QhullTrace >= 1)
            qh_log(g_QhullErrFile, "qh_furthestnext: made f%d next facet (dist %.2g)\n", maxfacet->id, maxdist);
    }
}

// =============================================================================
// 0x140572bf0 QHull_MemSize
// =============================================================================
extern s32 g_qh_mem_setup;       // 0x14d411690
extern s32 g_qh_mem_align;       // 0x14d411694
extern s32 g_qh_mem_num_sizes;   // 0x14d411688
extern s32 g_qh_mem_max_sizes;   // 0x14d41168c
extern s32* g_qh_mem_size_table; // 0x14d4116a0
extern "C" void __cdecl QHull_PrintError(const char* fmt, ...); // 0x14058a1c0
extern "C" __declspec(noreturn) void __cdecl QHull_ErrExit(s32 code, void* a, void* b); // 0x140588280

// @decomp va=0x140572bf0 symbol=QHull_MemSize status=cleaned name=QHull_MemSize subsys=physics
extern "C" DECOMP_NOINLINE void QHull_MemSize(s32 size)
{
    if (g_qh_mem_setup)
    {
        QHull_PrintError("qhull error (qh_memsize): called after qhmem_setup\n");
        QHull_ErrExit(5, nullptr, nullptr);
    }
    size = (size + g_qh_mem_align) & ~g_qh_mem_align;
    s32 i = g_qh_mem_num_sizes;
    while (i)
    {
        --i;
        if (g_qh_mem_size_table[i] == size)
            return;
    }
    if (g_qh_mem_num_sizes < g_qh_mem_max_sizes)
    {
        g_qh_mem_size_table[g_qh_mem_num_sizes++] = size;
        return;
    }
    QHull_PrintError("qhull warning (memsize): free list table has room for only %d sizes\n", g_qh_mem_max_sizes);
}

// =============================================================================
// 0x140588c50 Phys_ScaleUniqueVec3
// =============================================================================
struct Vec3Array
{
    s32 alloc;   // +0x00
    s32 count;   // +0x04
    f32** items; // +0x08
};

extern "C" void __fastcall Vec3Array_Grow(Vec3Array* arr); // 0x1405897a0

// @decomp va=0x140588c50 symbol=Phys_ScaleUniqueVec3 status=cleaned name=Phys_ScaleUniqueVec3 subsys=physics
extern "C" DECOMP_NOINLINE void Phys_ScaleUniqueVec3(f32* v, f32 scale, Vec3Array* seen)
{
    s32 i = 0;
    for (; i < seen->count; ++i)
    {
        if (seen->items[i] == v)
            break;
    }
    if (i == seen->count)
    {
        if (seen->count >= seen->alloc)
            Vec3Array_Grow(seen);
        seen->items[seen->count++] = v;
        v[0] = scale * v[0];
        v[1] = scale * v[1];
        v[2] = scale * v[2];
    }
}
