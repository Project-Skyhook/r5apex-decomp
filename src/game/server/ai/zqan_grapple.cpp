#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct NPC;
struct Entry { NPC* entity; unsigned serial; byte pad[36]; };
extern "C" Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    NPC* get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& e = g_Entries_14241F1A8[u16(value)];
        return e.serial == (value >> 16) ? e.entity : nullptr;
    }
    NPC* resolve() const
    {
        if (unsigned(_mm_cvtsi128_si32(_mm_cvtsi32_si128(value))) == ~0u)
            return nullptr;
        Entry& e = g_Entries_14241F1A8[u16(value)];
        NPC* entity = e.serial == (value >> 16) ? e.entity : nullptr;
        _ReadWriteBarrier();
        return entity;
    }
    bool hasEntity() const
    {
        if (value == ~0u)
            return false;
        Entry& e = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return e.serial == (value >> 16) && e.entity;
    }
};
struct NPC
{
    struct Methods
    {
        void* prefix[0x380 / 8];
        bool (*IsGrapple)(NPC*);
    }* methods;
    byte beforeFlags[0x230 - 8];
    unsigned entityFlags;
    byte beforeChild[0x314 - 0x234];
    Handle child, sibling;
    byte beforeOwner[0x3a0 - 0x31c];
    Handle owner;
    byte beforeGround[0x3c4 - 0x3a4];
    Handle ground;
    byte beforeState[0x499 - 0x3c8];
    byte lifeState;
    byte reserved[0x5978 - 0x49a];
    void* previous;
    void* current;
    void* pending;
    u64 taskTime;
    u64 taskState;
    byte pad[16];
    int task;
    u16 status;
    byte active, completed, failed, interrupted, paused;
    byte beforeIdeal[0x5a84 - 0x59bb];
    int idealState;
    byte beforeConditions[0x5bfc - 0x5a88];
    int flags;
    byte beforeBlocked[0x63fe - 0x5c00];
    bool autoMovementBlocked;
    byte beforeGrappled[0x65fd - 0x63ff];
    bool grappled, grappleEndFloating;
    byte unused;
    int grappleRestoreMoveType;
};
extern "C" void SetMoveType_140CFA4A0(NPC*, int, int);
extern "C" bool CheckGrapple_140F9EC30(NPC*, NPC*, bool);
extern "C" bool Interruptible_140ED66E0(NPC*);

static FORCEINLINE void ClearSchedule(NPC* npc)
{
    npc->taskState = 0;
    npc->active = 0;
    npc->completed = 0;
    npc->failed = 0;
    npc->interrupted = 1;
    _ReadWriteBarrier();
    npc->previous = npc->current;
    npc->taskTime = 0;
    npc->current = nullptr;
    npc->task = 0;
    npc->status = 0;
    npc->paused = 0;
    npc->autoMovementBlocked = false;
}
}


// @decomp va=0x140ec15e0 symbol=UpdateGrapple_140EC15E0 status=cleaned name=UpdateGrapple subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateGrapple_140EC15E0(NPC* npc)
{
    if (!npc->grappled)
        return;
    for (NPC* child = npc->child.resolve(); child; child = child->sibling.resolve())
    {
        if (child->methods->IsGrapple(child) && CheckGrapple_140F9EC30(npc, child->owner.get(), false))
            return;
    }
    npc->grappled = false;
    npc->grappleEndFloating = npc->grappleRestoreMoveType == 3 && !npc->ground.hasEntity();
    if (npc->idealState == 4)
    {
        npc->idealState = 3;
        if (!(npc->flags & 0xc00) && Interruptible_140ED66E0(npc))
            ClearSchedule(npc);
    }
    if (!npc->lifeState && !(npc->entityFlags & 1))
        SetMoveType_140CFA4A0(npc, npc->grappleRestoreMoveType, 0);
    else
        SetMoveType_140CFA4A0(npc, 0, 0);
}


