// Server AI remove navigation pointer.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct PointerVector
{
    void** elements;
    size_t capacity;
    size_t growSize;
    int count;

    FORCEINLINE int Find(void* const& key) const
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
            memmove(&elements[i], &elements[i + 1], move * sizeof(void*));
        --count;
    }
};
}

// @decomp va=0x140f363b0 symbol=RemoveNavigationPointer_140F363B0 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool RemoveNavigationPointer_140F363B0(PointerVector* vector, void* const& key)
{
    int index = vector->Find(key);
    if (index == -1)
        return false;
    vector->Remove(index);
    return true;
}

