// Server AI reset navigation links.
#include "tier0/platform.h"

namespace
{
struct Link
{
    void* item;
    Link* next;
    void* previous;
};
struct LinkList
{
    float time;
    int type;
    int index;
    void* cache;
    Link* first;
};
extern "C" void FreeLink_14117FCF0(Link*, size_t);
}

// @decomp va=0x140f2a220 symbol=ResetNavigationLinks_140F2A220 status=cleaned subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void ResetNavigationLinks_140F2A220(LinkList* list, Link* head, float time, int type, int index)
{
    while (list->first)
    {
        Link* link = list->first;
        list->first = link->next;
        FreeLink_14117FCF0(link, sizeof(Link));
    }
    list->time = time;
    list->first = head;
    list->index = index;
    list->cache = nullptr;
    list->type = type;
}
