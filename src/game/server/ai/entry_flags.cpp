// Server AI entry active flag clearing loop.
#include "tier0/platform.h"
#include <utility>
namespace
{
struct Entry
{
    u8 pad[0x25];
    bool flag;
};

struct Group
{
    Entry** entries;
};
template<unsigned... I>
static FORCEINLINE void ClearEntryFlags(Group* group, std::integer_sequence<unsigned, I...>)
{
    int cleared[] = { (group->entries[I]->flag = false, 0)... };
    (void)cleared;
}
}

// @decomp va=0x140f320d0 symbol=AI_ClearEntryFlags_140F320D0 status=cleaned name=AI_ClearEntryFlags subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ClearEntryFlags_140F320D0(Group* group)
{
    if (!group->entries)
        return;
    ClearEntryFlags(group, std::make_integer_sequence<unsigned, 50>{});
}
