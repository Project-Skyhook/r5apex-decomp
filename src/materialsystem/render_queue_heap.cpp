#include "tier0/platform.h"

namespace RenderQueue
{
struct Job
{
    byte reserved[16];
    int page;
    unsigned offset;
};
struct Queue
{
    byte reserved[12];
    int first;
    byte storage[0x85e];
    u16 count;
};

struct Less
{
    Queue* queue;

    bool operator()(const Job* a, const Job* b) const
    {
        if (a->page != b->page)
        {
            int left = a->page - queue->first;
            if (left < 0)
                left += queue->count;
            int right = b->page - queue->first;
            if (right < 0)
                right += queue->count;
            return static_cast<unsigned>(left) < static_cast<unsigned>(right);
        }
        return a->offset < b->offset;
    }
};
}
using namespace RenderQueue;

static FORCEINLINE void SiftJob(Job** jobs, ptrdiff_t& hole, ptrdiff_t count, Job*& value, Less less)
{
    // Move the hole to a leaf, then sift the replacement up to its final position.
    const ptrdiff_t top = hole;
    const ptrdiff_t last = (count - 1) >> 1;
    ptrdiff_t child = hole;
    while (child < last)
    {
        child = child * 2 + 2;
        if (less(jobs[child], jobs[child - 1]))
            --child;
        jobs[hole] = jobs[child];
        hole = child;
    }
    if (child == last && !(count & 1))
    {
        jobs[hole] = jobs[count - 1];
        hole = count - 1;
    }

    ptrdiff_t parent = (hole - 1) >> 1;
    while (top < hole && less(jobs[parent], value))
    {
        jobs[hole] = jobs[parent];
        hole = parent;
        parent = (parent - 1) >> 1;
    }
    jobs[hole] = value;
}

// @decomp va=0x140443400 symbol=RenderQueue_PopHeapHole status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void RenderQueue_PopHeapHole(Job** jobs, ptrdiff_t hole, ptrdiff_t count, Job*&& value, Less less)
{
    SiftJob(jobs, hole, count, value, less);
}

// @decomp va=0x140443280 symbol=RenderQueue_MakeHeap status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void RenderQueue_MakeHeap(Job** jobs, Job** end, Less less)
{
    ptrdiff_t count = end - jobs;
    for (ptrdiff_t parent = count >> 1; parent > 0;)
    {
        --parent;
        Job* value = jobs[parent];
        ptrdiff_t hole = parent;
        SiftJob(jobs, hole, count, value, less);
    }
}
