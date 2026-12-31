// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"
namespace
{
struct ParentNode
{
    uint8_t pad_0000[0x38];
    struct ListNode* m_pDirtyHead; // 0x38
    int32_t m_nDirtyCount;         // 0x40
    int32_t reserved;
    int32_t m_nLockDepth;          // 0x48
};

struct ChildLink
{
    uint8_t pad_0000[0x8];
    struct ListNode* m_pChild;     // 0x8
    ChildLink* m_pNext;            // 0x10
};

struct ItemOwner
{
    uint8_t pad_0000[0x2e98];
    struct AttachedItem* m_pListHead; // 0x2e98
};

struct AttachedItem
{
    uint8_t pad_0000[0x20];
    AttachedItem* m_pNext;         // 0x20
    AttachedItem** m_ppPrevNext;   // 0x28
    ItemOwner* m_pOwner;           // 0x30
    uint32_t m_flags;              // 0x38
};

struct ListNode
{
    ParentNode* m_pParent;         // 0x00
    uint8_t pad_0008[0x20];
    ListNode* m_pNextDirty;        // 0x28
    uint8_t pad_0030[0x8];
    ListNode* m_pSubHead;          // 0x38
    uint32_t m_flags;              // 0x40
    uint8_t pad_0044[0x4];
    ChildLink* m_pChildren;        // 0x48
    uint8_t pad_0050[0x70];
    ListNode* m_pPrevDirty;        // 0xc0
    uint8_t pad_00c8[0x8];
    AttachedItem** m_ppItems;      // 0xd0
    uint32_t m_nItems;             // 0xd8
    uint8_t pad00dc[0x10];
    float m_flWeight;              // 0xec
};
} // namespace

// @decomp va=0x140aa6540 symbol=Combat_DirtyNodePropagate_140AA6540 linkage=internal status=cleaned name=Combat_DirtyNodePropagate subsys=weapons_and_combat
static DECOMP_NOINLINE void Combat_DirtyNodePropagate_140AA6540(
    ListNode* self)
{
    ListNode* head = self->m_pParent->m_pDirtyHead;
    if (!head)
    {
        self->m_pParent->m_pDirtyHead = self;
        self->m_pPrevDirty = nullptr;
        self->m_pNextDirty = nullptr;
    }
    else
    {
        self->m_pPrevDirty = head;
        head->m_pNextDirty = self;
        self->m_pNextDirty = nullptr;
        self->m_pParent->m_pDirtyHead = self;
    }

    self->m_flags &= ~4u;
    ++self->m_pParent->m_nDirtyCount;
    self->m_pSubHead = nullptr;

    for (ChildLink* link = self->m_pChildren; link != nullptr; link = link->m_pNext)
    {
        ListNode* child = link->m_pChild;
        if (child && (child->m_flags & 4u))
            Combat_DirtyNodePropagate_140AA6540(child);
    }

    for (uint32_t i = 0; i < self->m_nItems; ++i)
    {
        AttachedItem* item = self->m_ppItems[i];
        ItemOwner* owner = item->m_pOwner;
        if (owner && !(item->m_flags & 0x40u))
        {
            if (item->m_pNext)
                item->m_pNext->m_ppPrevNext = item->m_ppPrevNext;
            *item->m_ppPrevNext = item->m_pNext;

            AttachedItem** listHead = &owner->m_pListHead;
            item->m_pNext = *listHead;
            item->m_ppPrevNext = listHead;
            if (*listHead)
                (*listHead)->m_ppPrevNext = &item->m_pNext;
            *listHead = item;
        }
        item->m_flags |= 0x40u;
    }
}

struct PhysicsSlot
{
    uint8_t pad_0000[0x70];
    ListNode* m_pInst;
};
struct PhysicsEnvironment
{
    uint8_t pad_0000[0x10];
    ParentNode* m_pParent;
    uint8_t pad_0018[0x10];
    s32 m_nSlotCount;
    s32 pad_2c;
    PhysicsSlot* m_slots[600];
};
extern "C" PhysicsEnvironment* g_PhysEnv_1417242E8;

static FORCEINLINE void ActivateSlot(PhysicsEnvironment* env, ListNode* inst, u32 flags)
{
    ParentNode* world = inst->m_pParent;
    if ((flags & 4) && world != env->m_pParent && world->m_nDirtyCount < 600 && (flags & 0x20) == 0)
    {
        ++world->m_nLockDepth;
        Combat_DirtyNodePropagate_140AA6540(inst);
        --inst->m_pParent->m_nLockDepth;
        inst->m_flWeight = 1.0f;
    }
}

extern "C" PhysicsEnvironment* g_pPhysMgr_14172C018;

static FORCEINLINE void StepActiveSlots(PhysicsEnvironment* env)
{
    const auto n = [](s32 x, s32 y) { return x < y ? x : y; }(env->m_nSlotCount, 600);
    for (s32 i = 0; i < n; ++i)
    {
        ListNode* inst = env->m_slots[i]->m_pInst;
        u32 flags = inst->m_flags;
        u32 inactive = ~(flags >> 2);
        _ReadWriteBarrier();
        if (!(inactive & 1))
        {
            ActivateSlot(env, inst, flags);
            inst->m_flWeight = 1.0f;
        }
        else
            env->m_slots[i] = nullptr;
    }
}

// @decomp va=0x140a85160 symbol=StepPhysicsSlots_140A85160 status=cleaned name=StepPhysicsSlots subsys=weapons_and_combat
extern "C" void StepPhysicsSlots_140A85160()
{
    StepActiveSlots(g_PhysEnv_1417242E8);
}

// @decomp va=0x140f60260 symbol=PhysMgr_WakeActiveSlots_140F60260 status=cleaned subsys=particles
extern "C" void PhysMgr_WakeActiveSlots_140F60260()
{
    StepActiveSlots(g_pPhysMgr_14172C018);
}
