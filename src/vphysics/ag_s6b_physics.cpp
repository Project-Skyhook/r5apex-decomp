// Source Engine: Physics subsystem case-insensitive hash map lookup.
#include "tier0/platform.h"

// =============================================================================
// 0x140597a00: Case-insensitive string hash map lookup (130 B)
// =============================================================================
struct HashVal_597a00
{
    struct Vtbl
    {
        void* pad[0x30 / 8];
        const char* (*GetName)(HashVal_597a00*); // +0x30
    }* vtbl;
};

struct HashNode_597a00
{
    u32 hash;              // +0x00
    u32 pad04;
    HashVal_597a00* val;   // +0x08
    u64 pad10;
    HashNode_597a00* next; // +0x18
};

struct HashMap_597a00
{
    HashNode_597a00** buckets; // +0x00
};

extern "C" {
    u32 HashString_472550(const char* name);             // 0x140472550
    s32 V_stricmp_466d30(const char* a, const char* b);  // 0x140466d30
}

// Finds an entry in the 256-bucket hash map by case-insensitive key name.
// @decomp va=0x140597a00 symbol=PhysHashMap_Find status=cleaned name=sub_140597a00 subsys=physics
extern "C" DECOMP_NOINLINE HashVal_597a00* PhysHashMap_Find(const HashMap_597a00* map, const char* key)
{
    u32 hash = HashString_472550(key);
    HashNode_597a00* node = map->buckets[hash & 0xff];
    while (node)
    {
        if (node->hash == hash && V_stricmp_466d30(key, node->val->vtbl->GetName(node->val)) == 0)
            break;
        node = node->next;
    }
    if (!node || node == (HashNode_597a00*)-1)
        return nullptr;
    return node->val;
}
