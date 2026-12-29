// Source Engine networksystem: ClearNetworkNodeList implementation.
#include "tier0/platform.h"

namespace
{
struct Node
{
    Node* next;
};

struct List
{
    Node* head;
    Node* tail;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
}

// @decomp va=0x1402da030 symbol=ClearNetworkNodeList_1402DA030 status=cleaned name=ClearNetworkNodeList subsys=network
extern "C" DECOMP_NOINLINE void ClearNetworkNodeList_1402DA030(List* list)
{
    Node* node = list->head;
    if (node)
    {
        do
        {
            auto* allocator = g_Allocator_14D40B538;
            Node* current = node;
            node = node->next;
            if (!allocator)
                g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
            allocator->methods->Free(allocator, current);
        } while (node);

        list->head = nullptr;
        list->tail = nullptr;
    }
}
