#include "tier0/platform.h"
#include <intrin.h>
#include "tier0/memalloc.h"

namespace
{
struct Node { void* value; Node* previous; Node* next; };
struct List
{
    Node* head;
    byte pad08[0x8];
    Node* end;
    byte pad18[0x8];
    void* storage;
};
extern "C" void Delete_14117FCF0(void*, size_t);
}

// @decomp va=0x1401f1010 symbol=Engine_FreeListPrefix status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE void Engine_FreeListPrefix(List* list)
{
    Node* head = list->head;
    if (head)
    {
        for (Node* current = head; current && current != list->end; current = list->head)
        {
            Node* next = current->next;
            MemAlloc_Get()->FreeImpl(current);
            list->head = next;
        }
        if (list->head && list->head == list->end)
            list->head->previous = nullptr;
    }
    Delete_14117FCF0(list->storage, 1);
}
