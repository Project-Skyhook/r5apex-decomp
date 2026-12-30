#include "tier0/platform.h"

namespace
{
struct Client;

struct Panel
{
    struct Methods
    {
        void* slots[36];
        void (*Solve)(Panel*);
    }* methods;
    byte pad[0x38];
    Client* client;
    int frame;
    byte reserved[0x4c];
    Panel* parent;
    byte pad2[16];
    Panel* next;
    Panel* child;
};

// @decomp va=0x140546560 symbol=TraversePanels_140546560 status=cleaned name=TraversePanels subsys=physics
extern "C" DECOMP_NOINLINE void TraversePanels_140546560(Panel* p, Panel** pre, size_t& __restrict n,
    Panel** post, size_t& __restrict m, size_t capacity, int frame)
{
    if (p->frame == frame)
        return;
    p->frame = frame;
    if (p->parent)
        TraversePanels_140546560(p->parent, pre, n, post, m, capacity, frame);
    if (n >= capacity)
        return;
    pre[n++] = p;
    for (Panel* child = p->child; child; child = child->next)
        TraversePanels_140546560(child, pre, n, post, m, capacity, frame);
    post[m++] = p;
}
}
