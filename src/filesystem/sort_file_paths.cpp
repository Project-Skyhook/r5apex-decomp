// @decomp-flags /d2SSAOptimizer-
#include "tier1/utlvector.h"
#include <string.h>
#include "tier0/pointer_bits.h"

namespace
{
using Paths = CUtlVector<const char*>;
extern "C" int CompareFileNames(const char* const*, const char* const*);
extern "C" void Sort_1411BBEE0(void*, size_t, size_t, int (*)(const char* const*, const char* const*));
}

// @decomp va=0x1403979b0 symbol=SortPaths_1403979B0 status=cleaned name=SortPaths subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SortPaths_1403979B0(Paths* paths)
{
    if (paths->Count() <= 1)
        return;
    if (paths->Base())
        Sort_1411BBEE0(paths->Base(), paths->Count(), sizeof(const char*), CompareFileNames);
    else
    {
        for (int i = paths->Count() - 1; i >= 0; --i)
        {
            for (int j = 1; j <= i; ++j)
            {
                const char*& b = (*paths)[j];
                const char* right = PointerOps::ThroughCarry(b);
                paths = PointerOps::ThroughSimd(paths);
                const char*& a = (*paths)[j - 1];
                const char* left = a;
                if (strcmp(left, right) < 0)
                {
                    a = right;
                    b = left;
                }
            }
        }
    }
}
