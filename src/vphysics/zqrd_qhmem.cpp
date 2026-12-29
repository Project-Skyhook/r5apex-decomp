// Physics (QHull): qh_memalloc — allocates a block from the QHull quick-memory pool or heap.
#include "tier0/platform.h"

namespace
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C"
{
    extern int qhmem_BUFsize, qhmem_BUFinit;
    extern int qhmem_LASTsize, qhmem_ALIGNmask;
    extern void* * qhmem_freelists;
    extern int* qhmem_indextable;
    extern int* qhmem_sizetable;
    extern byte* qhmem_curbuffer;
    extern byte* qhmem_freemem;
    extern int qhmem_freesize;
    extern int qhmem_IStracing;
    extern int qhmem_cntquick, qhmem_cntshort, qhmem_cntlong, qhmem_curlong;
    extern int qhmem_totshort, qhmem_totlong, qhmem_maxlong;
    void QHull_PrintFunc(const char*, ...);
    void qh_errexit(int, void*, void*);
}

static FORCEINLINE byte* Allocate(size_t size)
{
    auto* result = static_cast<byte*>(VectorAllocatorInstance()->Alloc(size));
    if (!result)
    {
        QHull_PrintFunc("qhull error (qh_memalloc): insufficient memory\n");
        qh_errexit(4, nullptr, nullptr);
    }
    return result;
}
}

// @decomp va=0x140572950 symbol=qh_memalloc status=cleaned name=qh_memalloc subsys=physics
extern "C" DECOMP_NOINLINE void* qh_memalloc(int size)
{
    if (static_cast<unsigned>(size) <= static_cast<unsigned>(qhmem_LASTsize))
    {
        int index = qhmem_indextable[size];
        auto* head = &qhmem_freelists[index];
        void* item = *head;
        if (item)
        {
            ++qhmem_cntquick;
            *head = *static_cast<void**>(*head);
            return item;
        }
        int bytes = qhmem_sizetable[index];
        ++qhmem_cntshort;
        if (bytes > qhmem_freesize)
        {
            int block = !qhmem_curbuffer ? qhmem_BUFinit : qhmem_BUFsize;
            qhmem_totshort += block;
            byte* data = Allocate(static_cast<unsigned>(block));
            *reinterpret_cast<byte**>(data) = qhmem_curbuffer;
            qhmem_curbuffer = data;
            int offset = (8 + qhmem_ALIGNmask) & ~qhmem_ALIGNmask;
            qhmem_freemem = data + offset;
            qhmem_freesize = block - offset;
        }
        byte* result = qhmem_freemem;
        qhmem_freemem += bytes;
        qhmem_freesize -= bytes;
        return result;
    }

    if (!qhmem_indextable)
    {
        QHull_PrintFunc("qhull internal error (qh_memalloc): qhmem has not been initialized.\n");
        qh_errexit(5, nullptr, nullptr);
    }
    ++qhmem_cntlong;
    ++qhmem_curlong;
    qhmem_totlong += size;
    if (qhmem_maxlong < qhmem_totlong)
        qhmem_maxlong = qhmem_totlong;
    byte* result = Allocate(static_cast<unsigned>(size));
    if (qhmem_IStracing >= 5)
        QHull_PrintFunc("qh_memalloc long: %d bytes at %p\n", size, result);
    return result;
}
