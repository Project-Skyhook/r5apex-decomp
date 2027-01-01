#include "tier0/platform.h"
#include "tier0/pointer_bits.h"

namespace
{
struct ListNode
{
    const char* name;
    s32 type;
    void* pData;
    ListNode* next;
};
extern "C" int StrCmp_1411BE9F4(const char*, const char*);

static FORCEINLINE ListNode* FindNode(ListNode* node, const char* name)
{
    for (; node; node = node->next)
        if (!StrCmp_1411BE9F4(node->name, name))
            return node;
    return nullptr;
}
}

// @decomp va=0x140f84080 symbol=Server_FindUniqueNodeData_140F84080 status=cleaned name=Server_FindUniqueNodeData subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void* Server_FindUniqueNodeData_140F84080(ListNode* head, const char* name)
{
    ListNode* found = PointerOps::ThroughCarry(FindNode(head, name));
    if (found)
    {
        const auto* duplicate = PointerOps::ThroughCarry(FindNode(found->next, name));
        if (!duplicate && found->type == 2)
            return found->pData;
    }
    return nullptr;
}
