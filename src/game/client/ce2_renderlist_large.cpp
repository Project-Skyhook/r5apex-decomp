// @decomp-ltcg
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: AddToRenderList.
// ---------------------------------------------------------------------------

namespace Breakable
{
constexpr u16 Invalid = 0xffff;
struct Panel
{
    signed char x, y, side, edge, style;
    u16 prev, next;
};

struct List
{
    Panel *nodes;
    s64 capacity, growth;
    u16 head, tail, free, count, total, last;

    FORCEINLINE bool Valid(u16 i)
    {
        return i < (u16)capacity && i <= last && (nodes[i].prev != i || nodes[i].next == i);
    }

    DECOMP_NOINLINE void Unlink(u16 i)
    {
        if (!Valid(i) || nodes[i].prev == i)
            return;
        Panel& node = nodes[i];
        if (node.prev == Invalid)
            head = node.next;
        else
            nodes[node.prev].next = node.next;
        if (node.next == Invalid)
            tail = node.prev;
        else
            nodes[node.next].prev = node.prev;
        node.prev = node.next = i;
        --count;
    }

    FORCEINLINE void Remove(u16 i)
    {
        Unlink(i);
        nodes[i].next = free;
        free = i;
    }
};
struct Surface
{
    byte pad[0xa58];
    List panels;
    byte pad2[0xc88 - 0xa58 - sizeof(List)];
    byte bits[16][16];
};
struct Random
{
    struct Functions
    {
        void *pad[3];
        int (*Next)(Random*, int, int);
    } *vt;
};
extern "C" Random *g_Random_14D415020;
extern "C" u16 InsertAfter_14069AD70(List*, u16);
extern "C" u16 Allocate_1406B3510(List*);

static FORCEINLINE u16 AddToTail(List& list)
{
    u16 i = Allocate_1406B3510(&list);
    if (i == Invalid)
        return Invalid;
    list.Unlink(i);
    Panel& node = list.nodes[i];
    node.next = Invalid;
    u16 previous = list.tail;
    node.prev = previous;
    list.tail = i;
    if (previous == Invalid)
        list.head = i;
    else
        list.nodes[previous].next = i;
    ++list.count;
    return i;
}

static FORCEINLINE u16 FindPanel(Surface *surface, int x, int y, int side)
{
    for (u16 i = surface->panels.head; i != Invalid; i = surface->panels.nodes[i].next)
    {
        Panel& panel = surface->panels.nodes[i];
        if (panel.side == side && panel.x == x && panel.y == y)
            return i;
    }
    return Invalid;
}

static FORCEINLINE u16 FindTexture(Surface *surface, int edge, int style)
{
    for (u16 i = surface->panels.head; i != Invalid; i = surface->panels.nodes[i].next)
    {
        Panel& panel = surface->panels.nodes[i];
        if (panel.style == style && panel.edge == edge)
            return i;
    }
    return Invalid;
}

// @decomp va=0x14063a220 symbol=AddToRenderList_14063A220 status=cleaned name=AddToRenderList subsys=client_entities
extern "C" void AddToRenderList_14063A220(Surface *surface, int x, int y, int side, int edge, int forced)
{
    int old = FindPanel(surface, x, y, side);
    List& list = surface->panels;
    int style;
    if (list.Valid(old))
    {
        style = surface->panels.nodes[old].style;
        list.Remove(old);
    }
    else
        style = g_Random_14D415020->vt->Next(g_Random_14D415020, 0, 2);
    if (forced != -1)
        style = forced;
    if (edge == -1)
        return;

    u16 previous = FindTexture(surface, edge, style);
    u16 index = list.Valid(previous) ? InsertAfter_14069AD70(&list, previous) : AddToTail(list);
    list.nodes[index].y = (char)y;
    list.nodes[index].x = (char)x;
    list.nodes[index].edge = (char)edge;
    list.nodes[index].side = (char)side;
    list.nodes[index].style = (char)style;
    surface->bits[x][y] &= 0xf0;
    surface->bits[x][y] |= (byte)(style << 2);
}
}
