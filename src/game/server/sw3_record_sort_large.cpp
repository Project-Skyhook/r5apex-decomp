// Server stable sort records.
#include "tier0/platform.h"

namespace ServerRecords
{
struct ByPriority {};
struct Record { int id, priority; void* data; };
struct Buffer { Record* data; s64 capacity; };
extern void InsertionSort_140D87900(Record*, Record*);
extern void BufferedSort_140D87D80(Record*, Record*, s64, Buffer&, ByPriority);
extern void Merge_140D88130(Record*, Record*, Record*, s64, s64, Buffer&, ByPriority);
}
using namespace ServerRecords;

// @decomp va=0x140d879d0 symbol=StableSortRecords status=cleaned name=StableSortRecords subsys=server_and_world
extern "C" DECOMP_NOINLINE void StableSortRecords(Record* first, Record* last, s64 count, Buffer& buffer, ByPriority pred)
{
    if (count <= 32)
    {
        InsertionSort_140D87900(first, last);
        return;
    }
    s64 left = (count >> 1) + (count & 1);
    Record* mid = first + left;
    if (left <= buffer.capacity)
    {
        BufferedSort_140D87D80(first, mid, left, buffer, pred);
        BufferedSort_140D87D80(mid, last, count - left, buffer, pred);
    }
    else
    {
        StableSortRecords(first, mid, left, buffer, pred);
        StableSortRecords(mid, last, count - left, buffer, pred);
    }
    Merge_140D88130(first, mid, last, left, count - left, buffer, pred);
}
