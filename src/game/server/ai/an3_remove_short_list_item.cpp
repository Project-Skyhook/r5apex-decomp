// Server AI remove short list item.
#include "tier0/platform.h"

namespace
{
struct ShortList
{
    unsigned short items[36];
    ptrdiff_t count;

    FORCEINLINE ptrdiff_t Find(const unsigned short& key) const
    {
        for (ptrdiff_t i = 0; i < count; ++i)
        {
            if (items[i] == key)
                return i;
        }
        return -1;
    }

    FORCEINLINE void FastRemove(ptrdiff_t i)
    {
        if (count > 0)
        {
            if (i != count - 1)
                items[i] = items[count - 1];
            --count;
        }
    }
};
}

// @decomp va=0x140f36200 symbol=RemoveShortListItem_140F36200 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool RemoveShortListItem_140F36200(ShortList* list, const unsigned short& key)
{
    ptrdiff_t index = list->Find(key);
    if (index == -1)
        return false;
    list->FastRemove(index);
    return true;
}
