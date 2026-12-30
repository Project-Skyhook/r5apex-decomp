#pragma once

#include "tier0/platform.h"

namespace PhysicsSpace
{
struct Geometry {
    u8 pad00[0x20];
    Geometry* next;
    Geometry** pprev;
    Geometry* parent;
    u32 flags;
    u8 pad3c[0x34];
    u8* body;
};

static FORCEINLINE void MarkMoved(Geometry* g)
{
    if (g->body) {
        *reinterpret_cast<u64*>(g->body + 0x38) = 0;
    }
    for (Geometry* parent = g->parent; parent != nullptr; parent = g->parent) {
        if ((g->flags & 0x41u) == 0x41u) {
            break;
        }
        g->flags |= 0x43u;
        if (g->next) {
            g->next->pprev = g->pprev;
        }
        *g->pprev = g->next;
        Geometry** head = reinterpret_cast<Geometry**>(reinterpret_cast<u8*>(parent) + 0x2e98);
        g->next = *head;
        g->pprev = head;
        if (*head) {
            (*head)->pprev = &g->next;
        }
        *head = g;
        g = parent;
    }
    g->flags |= 0x43u;
}
}
