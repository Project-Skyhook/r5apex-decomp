#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Hint;
union HintSearchState
{
    void* pointer;
    float distance;
};
struct HintCriteria
{
    byte pad[0x20];
    unsigned flags;
};
struct HintList
{
    Hint** elements;
    ptrdiff_t capacity;
    ptrdiff_t growSize;
    int count;
};
extern "C" int g_hintCount_1427C12D8;
extern "C" Hint** g_hints_1427C12C0;
extern "C" bool CheckHintCriteria_140EFD8C0(Hint*, void*, HintCriteria*, const void*, void*, float*, bool);
extern "C" void GrowHintList_1401EE690(HintList*, int);
}

// @decomp va=0x140efb810 symbol=CollectMatchingHints_140EFB810 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int CollectMatchingHints_140EFB810(HintSearchState state, const void* origin, HintCriteria* criteria, HintList* matches)
{
    int hintCount = g_hintCount_1427C12D8;
    if (hintCount == 0)
        return 0;

    bool restore = (criteria->flags >> 1) & 1;
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(origin), &address);
    origin = reinterpret_cast<const void*>(address);
    criteria->flags &= ~2u;
    const ptrdiff_t count = hintCount;
    if (hintCount > 0)
    {
        ptrdiff_t i = 0;
        do
        {
            Hint* hint = g_hints_1427C12C0[i];
            if (CheckHintCriteria_140EFD8C0(hint, nullptr, criteria, origin, nullptr, &state.distance, false))
            {
                ptrdiff_t index = matches->count;
                GrowHintList_1401EE690(matches, 1);
                matches->elements[index] = hint;
            }
            ++i;
        } while (i < count);
    }
    if (restore)
        criteria->flags |= 2;
    return matches->count;
}
