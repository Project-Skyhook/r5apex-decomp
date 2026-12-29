// Physics (QHull): initializes QHull quick-memory pool sizes and allocators.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" int qh_IStracing, qh_hull_dim, qh_normal_size, qh_flag_14D410B80;
extern "C" int qhmem_trace, qhmem_MAXsizes, qhmem_BUFsize, qhmem_BUFinit, qhmem_ALIGNmask;
extern "C" int qhmem_numsizes, qhmem_LASTsize;
extern "C" int* qhmem_sizetable;
extern "C" int* qhmem_indextable;
extern "C" void** qhmem_freelists;
extern "C" void QHullPrint_14058a1c0(const char*, ...);
extern "C" __declspec(noreturn) void QHullError_140588280(int, void*, void*);
extern "C" void MemSize_140572BF0(int);
extern "C" int CompareSizes_140572940(const void*, const void*);
extern "C" void SortSizes_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));

static FORCEINLINE void* Allocate(unsigned size)
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    return g_Allocator_14D40B538->methods->Alloc(g_Allocator_14D40B538, size);
}
}

// @decomp va=0x140566770 symbol=InitQHullMemory_140566770 status=cleaned name=InitQHullMemory subsys=physics
extern "C" DECOMP_NOINLINE void InitQHullMemory_140566770()
{
    qhmem_trace = qh_IStracing;
    qhmem_MAXsizes = 18;
    qhmem_BUFsize = 65536;
    qhmem_BUFinit = 131072;
    qhmem_ALIGNmask = 7;
    int* sizes = static_cast<int*>(Allocate(18 * sizeof(int)));
    memset(sizes, 0, 18 * sizeof(int));
    qhmem_sizetable = sizes;
    void** lists = static_cast<void**>(Allocate(18 * sizeof(void*)));
    memset(lists, 0, 18 * sizeof(void*));
    qhmem_freelists = lists;
    if (!qhmem_sizetable || !qhmem_freelists)
    {
        QHullPrint_14058a1c0("qhull error (qh_meminit): insufficient memory\n");
        QHullError_140588280(4, nullptr, nullptr);
    }
    if (qhmem_trace >= 1)
        QHullPrint_14058a1c0("qh_meminitbuffers: memory initialized with alignment %d\n", 8);
    MemSize_140572BF0(40);
    if (qh_flag_14D410B80)
    {
        MemSize_140572BF0(32);
        MemSize_140572BF0(32);
    }
    MemSize_140572BF0(120);
    MemSize_140572BF0(24);
    int bytes = qh_hull_dim * 8 + 8;
    MemSize_140572BF0(bytes);
    MemSize_140572BF0(qh_normal_size);
    MemSize_140572BF0(bytes + 8);
    SortSizes_1411BBEE0(qhmem_sizetable, qhmem_numsizes, sizeof(int), CompareSizes_140572940);
    qhmem_LASTsize = qhmem_sizetable[qhmem_numsizes - 1];
    if (qhmem_LASTsize >= qhmem_BUFsize || qhmem_LASTsize >= qhmem_BUFinit)
    {
        QHullPrint_14058a1c0("qhull error (qh_memsetup): largest mem size %d is >= buffer size %d or initial buffer size %d\n",
                             qhmem_LASTsize, qhmem_BUFsize, qhmem_BUFinit);
        QHullError_140588280(4, nullptr, nullptr);
    }
    qhmem_indextable = static_cast<int*>(Allocate((qhmem_LASTsize + 1) * sizeof(int)));
    if (!qhmem_indextable)
    {
        QHullPrint_14058a1c0("qhull error (qh_memsetup): insufficient memory\n");
        QHullError_140588280(4, nullptr, nullptr);
    }
    for (int i = qhmem_LASTsize + 1; i; )
    {
        --i;
        qhmem_indextable[i] = i;
    }
    int index = 0;
    for (int i = 0; i <= qhmem_LASTsize; ++i)
    {
        if (qhmem_indextable[i] <= qhmem_sizetable[index])
            qhmem_indextable[i] = index;
        else
            qhmem_indextable[i] = ++index;
    }
}
