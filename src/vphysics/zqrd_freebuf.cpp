// Physics (QHull): qh_freebuffers — releases QHull temporary heap buffers.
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
    extern int qh_IStracing, qh_hull_dim, qh_input_dim;
    extern void* qh_ferr;
    int qh_fprintf(void*, const char*, ...);
    void qh_memfree(void*, int);
    extern int qhmem_LASTsize, qhmem_cntquickfree;
    extern int* qhmem_indextable;
    extern void** qhmem_freelists;
    extern void* qh_buffer_14D411200;
    extern __declspec(align(16)) void* qh_buffers_14D411170[2];
    extern __declspec(align(16)) void* qh_buffers_14D411180[2];
    extern __declspec(align(16)) void* qh_scratch_14D411600[2];
    extern int* qh_set_14D4115F0;
    extern int* qh_set_14D4115F8;
    extern int* qh_set_14D411670;
    extern void* qh_buffer_14D411610;
    extern void* qh_buffer_14D411620;
    extern void* qh_buffer_14D411628;
    extern void* qh_buffer_14D410D20;
    extern void* qh_buffer_14D410D18;
    extern void* qh_first_point;
    extern int qh_POINTSmalloc;
    extern void* qh_input_points;
    extern int qh_INPUTmalloc;
}

static FORCEINLINE void FreeSet(int*& set)
{
    if (set)
    {
        int bytes = *set * 8 + 16;
        if (bytes <= qhmem_LASTsize)
        {
            ++qhmem_cntquickfree;
            void** slot = &qhmem_freelists[qhmem_indextable[bytes]];
            *reinterpret_cast<void**>(set) = *slot;
            *slot = set;
        }
        else
            qh_memfree(set, bytes);
        set = nullptr;
    }
}

static FORCEINLINE void FreeBuffer(void*& buffer)
{
    if (void* ptr = buffer)
    {
        VectorAllocatorInstance()->Free(ptr);
        buffer = nullptr;
    }
}
}

// @decomp va=0x140561aa0 symbol=qh_freebuffers status=cleaned name=qh_freebuffers subsys=physics
extern "C" DECOMP_NOINLINE void qh_freebuffers()
{
    if (qh_IStracing >= 5)
        qh_fprintf(qh_ferr, "qh_freebuffers: freeing up global memory buffers\n");
    qh_memfree(qh_buffer_14D411200, qh_hull_dim * 8);
    qh_memfree(qh_buffers_14D411170[1], (qh_input_dim + 1) * 8);
    qh_memfree(qh_buffers_14D411170[0], (qh_input_dim + 1) * 8);
    qh_memfree(qh_buffers_14D411180[1], (qh_input_dim + 1) * 8);
    qh_memfree(qh_buffers_14D411180[0], (qh_input_dim + 1) * 8);
    qh_memfree(qh_scratch_14D411600[0], qh_hull_dim * (qh_hull_dim + 1) * 8);
    qh_memfree(qh_scratch_14D411600[1], (qh_hull_dim + 1) * 8);
    qh_buffers_14D411170[0] = nullptr;
    qh_buffers_14D411170[1] = nullptr;
    qh_buffer_14D411200 = nullptr;
    qh_buffers_14D411180[0] = nullptr;
    qh_buffers_14D411180[1] = nullptr;
    qh_scratch_14D411600[0] = nullptr;
    qh_scratch_14D411600[1] = nullptr;
    FreeSet(qh_set_14D4115F0);
    FreeSet(qh_set_14D4115F8);
    FreeSet(qh_set_14D411670);
    FreeBuffer(qh_buffer_14D411610);
    FreeBuffer(qh_buffer_14D411620);
    FreeBuffer(qh_buffer_14D411628);
    FreeBuffer(qh_buffer_14D410D20);
    if (void* p = qh_buffer_14D410D18)
        VectorAllocatorInstance()->Free(p);
    qh_buffer_14D410D18 = nullptr;
    qh_buffer_14D411610 = nullptr;
    qh_buffer_14D411628 = nullptr;
    qh_buffer_14D410D20 = nullptr;
    qh_buffer_14D411620 = nullptr;
    void* firstPoint = qh_first_point;
    if (firstPoint && qh_POINTSmalloc)
    {
        VectorAllocatorInstance()->Free(firstPoint);
        qh_first_point = nullptr;
    }
    void* inputPoints = qh_input_points;
    if (inputPoints && qh_INPUTmalloc)
    {
        VectorAllocatorInstance()->Free(inputPoints);
        qh_input_points = nullptr;
    }
    if (qh_IStracing >= 5)
        qh_fprintf(qh_ferr, "qh_freebuffers: finished\n");
}
