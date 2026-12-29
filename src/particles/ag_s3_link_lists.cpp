// Entity link-list membership check across paged bucket entities.
#include "tier0/platform.h"

struct EntInfoSlot
{
    void* m_pEntity;
    u32 m_nSerialNumber;
    u32 m_nPad;
    u8 m_rest[0x20];
};
static_assert(sizeof(EntInfoSlot) == 0x30, "EntInfoSlot size");

extern "C" EntInfoSlot g_EntList_14241F1A8[];

struct LinkBucketNode
{
    u8 pad_00[0xb14];
    u32 m_nNext[256];       // +0xb14
    u32 m_hEnt[256];        // +0xf14
};

struct LinkManager
{
    u8 pad_00[0xb80];
    u32 m_hBuckets[1];      // +0xb80
};

extern "C" LinkManager* g_pLinkManager_14D4ECEF8;

static FORCEINLINE void* ResolveEnt(u32 handle)
{
    if (handle == 0xFFFFFFFFu)
        return nullptr;
    EntInfoSlot* slot = &g_EntList_14241F1A8[static_cast<u16>(handle)];
    if (slot->m_nSerialNumber != (handle >> 16))
        return nullptr;
    return slot->m_pEntity;
}

// @decomp va=0x140b61670 symbol=Entity_ContainsInLinkList_140B61670 status=cleaned name=Entity_ContainsInLinkList subsys=particles
extern "C" DECOMP_NOINLINE bool Entity_ContainsInLinkList_140B61670(u8* self, void* target)
{
    u32 cur = *reinterpret_cast<u32*>(self + 0xac0);
    while (cur != 0x3fffu)
    {
        u32 slotIdx = cur & 0xffu;
        u32 bucketHandle = g_pLinkManager_14D4ECEF8->m_hBuckets[cur >> 8];
        auto* bucket = static_cast<LinkBucketNode*>(ResolveEnt(bucketHandle));
        void* ent = bucket ? ResolveEnt(bucket->m_hEnt[slotIdx]) : nullptr;
        if (ent == target)
            return true;
        auto* nextBucket = static_cast<LinkBucketNode*>(ResolveEnt(bucketHandle));
        if (!nextBucket)
            break;
        cur = nextBucket->m_nNext[slotIdx];
    }
    return false;
}
