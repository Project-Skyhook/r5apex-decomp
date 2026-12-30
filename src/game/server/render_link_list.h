#pragma once
#include "tier0/platform.h"

namespace ServerRenderLinks
{
struct RendRec
{
    u8 data[24];
};

struct RendBlock
{
    RendBlock* next;
    ptrdiff_t count;
    RendRec recs[1];
};

struct RendIter
{
    RendBlock* block;
    ptrdiff_t index;
};

struct RendNode
{
    void* link;
    RendNode* next; // +0x08
    RendNode* prev; // +0x10
};

struct RendList
{
    u8 pad00[0x18];
    RendNode* head; // +0x18
    RendNode* tail; // +0x20
    RendNode* freeHead;
    s64 count;      // +0x30
    u8 pad38[0x08];
    RendIter it;  // +0x40
};

static_assert(sizeof(RendRec) == sizeof(RendNode), "Render list slot stride");
extern "C" RendList g_RendList_165c559c0;

static DECOMP_NOINLINE bool IsAfter_1402A0980(void*, const RendRec* r, const RendIter& it)
{
    RendBlock* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count)
        return false;
    const RendRec* first = b->recs;
    if (r >= first && r < first + b->count)
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    for (b = b->next; b; b = b->next)
    {
        const RendRec* bf = b->recs;
        if (r >= bf && r < bf + b->count)
            return true;
    }
    return false;
}

static FORCEINLINE void Unlink(RendNode* node)
{
    if (!node || IsAfter_1402A0980(&g_RendList_165c559c0, reinterpret_cast<RendRec*>(node), g_RendList_165c559c0.it))
        return;
    if (node->next == node)
        return;
    RendNode* prev = node->prev;
    if (node->next)
        node->next->prev = prev;
    else
        g_RendList_165c559c0.head = prev;
    if (node->prev)
        node->prev->next = node->next;
    else
        g_RendList_165c559c0.tail = node->next;
    node->prev = node;
    node->next = node;
    --g_RendList_165c559c0.count;
}
}
