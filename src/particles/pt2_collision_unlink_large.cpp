// Source Engine particles: UnlinkNode implementation.
#include "tier0/platform.h"

namespace
{
struct Link
{
    byte reserved[0xa0];
    Link* next;
    Link* previous;
    short listIndex;
};

struct LinkList
{
    byte reserved[0x20];
    Link* head;
};

extern "C" LinkList* g_Lists_169587418;
}

// @decomp va=0x140f6a260 symbol=UnlinkNode_140F6A260 status=cleaned name=UnlinkNode subsys=particles
extern "C" DECOMP_NOINLINE void UnlinkNode_140F6A260(Link* node)
{
    if (node->next)
        node->next->previous = node->previous;
    if (node->previous)
        node->previous->next = node->next;
    else if (node->listIndex >= 0)
    {
        LinkList& list = g_Lists_169587418[node->listIndex];
        if (list.head == node)
            list.head = node->next;
    }
    node->previous = nullptr;
    node->next = nullptr;
    node->listIndex = -1;
}
