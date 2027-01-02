#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Node { Node* next; Node* previous; };
struct List { Node root; Node* tail; void* reserved; volatile int count; };
extern "C" List g_List_1641E4960;
}

// @decomp va=0x140467000 symbol=Engine_ValidateChain status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool Engine_ValidateChain()
{
    auto& list = g_List_1641E4960;
    Node* node = list.root.next;
    bool valid = true;
    int count = 0;
    if (!list.count && node != list.tail)
        valid = false;

    for (; node != &list.root; node = node->next)
        ++count;

    if (count - 1 != list.count)
        valid = false;
    return valid;
}
