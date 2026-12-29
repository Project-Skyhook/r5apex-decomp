// Source Engine filesystem: VisitedPaths_CheckAndAdd implementation.
#include "tier0/platform.h"

namespace
{
struct VisitedPaths
{
    int* ids;
    size_t capacity;
    ptrdiff_t growth;
    int count;
};

extern "C" void UtlMemGrow_1401e9c50(VisitedPaths*, ptrdiff_t);
}

// @decomp va=0x14037dcf0 symbol=VisitedPaths_CheckAndAdd_14037DCF0 status=cleaned name=VisitedPaths_CheckAndAdd subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool VisitedPaths_CheckAndAdd_14037DCF0(VisitedPaths* paths, const int* id)
{
    const int count = paths->count;
    int found = 0;
    if (count > 0)
    {
        const int value = *id;
        ptrdiff_t length = count;
        ptrdiff_t visited = 0;
        const int* current = paths->ids;
        do
        {
            if (*current == value)
                goto match;
            ++found;
            ++visited;
            ++current;
        } while (visited < length);
    }
append:
    ptrdiff_t extra = static_cast<ptrdiff_t>(static_cast<int>(count) + 1) - paths->capacity;
    int oldCount = count;
    if (extra > 0)
    {
        UtlMemGrow_1401e9c50(paths, extra);
        oldCount = paths->count;
    }
    int* items = paths->ids;
    paths->count = oldCount + 1;
    items[count] = *id;
    return false;
match:
    if (found == -1)
        goto append;
    return true;
}
