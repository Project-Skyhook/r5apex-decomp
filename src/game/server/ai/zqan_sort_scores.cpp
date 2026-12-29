// Server AI navigation: sorts candidate navigation scores.
#include "tier0/platform.h"
#include <utility>

namespace
{
struct Score
{
    void* item;
    float value;
    unsigned reserved;
};
struct Vector
{
    Score* data;
    byte pad[0x10];
    int size;
};

FORCEINLINE int CompareScores(const Score* lhs, const Score* rhs)
{
    return lhs->value - rhs->value >= 0.0f ? -1 : 1;
}
extern "C" int CompareNavigationScores_140EFE870(const void*, const void*);
extern "C" void SortRecords_1411BBEE0(void*, size_t, size_t, int (*)(const void*, const void*));
}

// @decomp va=0x140f36610 symbol=SortNavigationScores_140F36610 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void SortNavigationScores_140F36610(Vector* vector)
{
    int size = vector->size;
    if (size <= 1)
        return;

    if (vector->data)
    {
        SortRecords_1411BBEE0(vector->data, size, sizeof(Score), CompareNavigationScores_140EFE870);
        return;
    }

    for (int end = size - 1; end >= 0; --end)
    {
        for (int i = 1; i <= end; ++i)
        {
            Score* data = vector->data;
            if (CompareScores(data + i, data + i - 1) < 0)
            {
                std::swap(data[i - 1], data[i]);
            }
        }
    }
}
