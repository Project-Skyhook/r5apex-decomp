// @decomp-flags /d2SSAOptimizer-
#include <stdint.h>
#include <intrin.h>
#include "tier0/platform.h"
namespace {
struct ListNode
{
    const char* name; // 0x00
    int32_t type;     // 0x08
    uint8_t pad_000c[0x4];
    void* pData;      // 0x10
    ListNode* next;   // 0x18
};

extern "C" int StrCmp_1411BE9F4(const char*, const char*);
}

static FORCEINLINE ListNode* Find(ListNode* p, const char* name)
{
    for (; p; p = p->next)
        if (!StrCmp_1411BE9F4(p->name, name))
            return p;
    return nullptr;
}

// @decomp va=0x140f84110 symbol=Server_FindUniqueNodeByType_140F84110 status=cleaned name=sub_140f84110 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE ListNode* Server_FindUniqueNodeByType_140F84110(ListNode* head, const char* name, int32_t type)
{
    ListNode* found = Find(head, name);
    _ReadWriteBarrier();
    if (found)
    {
        ListNode* dup = Find(found->next, name);
        _ReadWriteBarrier();
        if (!dup && found->type == type)
            return found;
    }
    return nullptr;
}
