// Server append chain.
#include "tier0/platform.h"

namespace
{
struct Node
{
    Node* freeNext;
    u64 data;
    int id;
    byte reserved[12];
    unsigned flags;
    Node* next;
    Node* previous;

    FORCEINLINE void Link(Node* other)
    {
        if (next)
            next->previous = nullptr;
        next = other;
        if (other)
        {
            if (other->previous)
                other->previous->next = nullptr;
            next->previous = this;
        }
    }

    FORCEINLINE Node* Tail()
    {
        Node* tail = this;
        while (tail->next)
            tail = tail->next;
        return tail;
    }
};
extern "C" Node* g_Free_1423A4440;
extern "C" int g_Count_1423A442C;
}

// @decomp va=0x140cbcc10 symbol=AppendChain_140CBCC10 status=cleaned name=AppendChain subsys=server_and_world
extern "C" DECOMP_NOINLINE void AppendChain_140CBCC10(Node* head, Node* other)
{
    Node* tail = head->Tail();
    tail->flags &= ~8u;
    if (tail->id != -1 && tail->id == other->id)
    {
        Node* next = other->next;
        if (other->next)
            other->next->previous = other->previous;
        if (other->previous)
            other->previous->next = other->next;
        --g_Count_1423A442C;
        other->freeNext = g_Free_1423A4440;
        g_Free_1423A4440 = other;
        tail->Link(next);
    }
    else
    {
        tail->Link(other);
    }
    tail->Tail()->flags |= 8;
}
