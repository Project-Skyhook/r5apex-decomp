// Remove a panel index from its vector.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct IndexVector
{
    int* elements;
    size_t capacity;
    size_t growSize;
    int count;

    FORCEINLINE int Find(int const& key) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (elements[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void Remove(int i)
    {
        ptrdiff_t move = count - i - 1;
        if (move > 0)
            memmove(&elements[i], &elements[i + 1], move * sizeof(int));
        --count;
    }
};
}

// @decomp va=0x1404b61f0 symbol=RemovePanelIndex_1404B61F0 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool RemovePanelIndex_1404B61F0(IndexVector* vector, int const& key)
{
    int index = vector->Find(key);
    if (index == -1)
        return false;
    vector->Remove(index);
    return true;
}
