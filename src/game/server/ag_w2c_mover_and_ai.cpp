// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// Server script mover yaw control, priority heaps, AI difficulty lookup, and active entity enumeration.

#include "tier0/platform.h"
#include <intrin.h>

namespace AgW2CMoverAndAI
{

struct Vector
{
    float x, y, z;
};

struct CScriptMover
{
    u8 pad00[0x230];
    u32 m_iEFlags;          // +0x230
    u8 pad234[0x21c];
    Vector m_absOrigin;     // +0x450
    u8 pad45C[0xf64];
    s32 m_nMoveMode;        // +0x13c0
    u8 pad13C4[0x4];
    Vector m_vecGoalPos;    // +0x13c8
    u8 pad13D4[0x1c];
    float m_flGoalYaw;      // +0x13f0
    u8 pad13F4[0x4];
    u8 m_bLockYaw;          // +0x13f8
    u8 pad13F9[0x1d3];
    u8 m_bPhysicsMovement;  // +0x15cc
};

struct CGlobalVars
{
    u8 pad00[0x10];
    float curtime; // +0x10
    u8 pad14[0x64];
    u8* pEdicts;   // +0x78
};

struct HeapNode
{
    u8 pad00[0x10];
    float priority; // +0x10
};

struct PointerHeap
{
    HeapNode** data; // +0x00
    u8 pad08[0x04];
    s32 count;       // +0x0c
};

struct TimedSlot
{
    s32 value;
    float expireTime;
};

struct SlotHolder
{
    u8 pad00[0x100];
    TimedSlot slots[2];
};

struct PathNode
{
    u8 pad00[0xf8];
    s32 heapIdx;
};

struct PathHeapEntry
{
    PathNode* node;
    float cost;
    u32 pad0C;
};

struct DifficultyOwner
{
    u8 pad00[0x5a6c];
    s32 m_iDifficulty; // +0x5a6c
    u8 pad5A70[0xd0];
    s32 m_iType;       // +0x5b40
};

struct DifficultyWrapper
{
    u8 pad00[0x08];
    DifficultyOwner* owner; // +0x08
    u8 pad10[0x0c];
    float overrideVal;      // +0x1c
};

struct CEntity
{
    u8 pad00[0x230];
    u32 m_iEFlags;       // +0x230
    u8 pad234[0x265];
    u8 m_bDormant;       // +0x499
};

struct IEntEnum
{
    bool (**vtable)(IEntEnum*, CEntity*);
    CEntity* result;
};

extern "C"
{
    extern CGlobalVars* gpGlobals_14D4EC368;
    void CalcAbsOrigin_140D00790(void* ent);
    void Warning_1408DDB70(const char* fmt, ...);
    Vector* Entity_GetOrigin_140B38600(CScriptMover* ent);
    float AngleFromDir_1402FE780(const __m128* dir);
    struct EntityRefHolder { void** vtable; };
    struct HandleObj { u8 pad00[0x08]; u32 id; };
    EntityRefHolder* GetEntityRef_140B5E5F0(void* obj);
    Vector* CalcRelativeOffset_140C1C150(Vector* out, HandleObj* parent, const Vector* target);

    extern PathHeapEntry g_PathHeap_16953AED0[];
    extern u8* g_pNpcTypeTable_165E4B850;

    extern void* g_FindMatchingVtbl_1415103E8;
    extern CEntity** g_pEntList_1657894A8;
    extern s32 g_nEntListCount_1657894C0;
}

static DECOMP_FORCEINLINE float ComputeYawDeg(float dy, float dx)
{
    if (dy == 0.0f && dx == 0.0f)
        return 0.0f;
    __m128 vy = _mm_set_ss(dy);
    __m128 vx = _mm_set_ss(dx);
    __m128 dir = _mm_shuffle_ps(vy, vx, 0);
    float yaw = AngleFromDir_1402FE780(&dir) * 6.2831854820251465f * 57.2957763671875f;
    if (yaw < 0.0f)
        yaw += 360.0f;
    return yaw;
}

// @decomp va=0x140c1f6f0 symbol=CScriptMover_MoveToPos_140C1F6F0 status=cleaned name=sub_140c1f6f0 subsys=server_and_world
// Sets a physics-movement script mover goal position and updates its target yaw unless yaw is locked.
extern "C" DECOMP_NOINLINE void CScriptMover_MoveToPos_140C1F6F0(CScriptMover* self, const Vector* target)
{
    if (!self->m_bPhysicsMovement)
    {
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    if (self->m_iEFlags & 1)
    {
        Warning_1408DDB70("Trying to move a script_mover marked for deletion\n");
        return;
    }

    self->m_nMoveMode = 0;
    *reinterpret_cast<u32*>(&self->m_vecGoalPos.x) = *reinterpret_cast<const u32*>(&target->x);
    *reinterpret_cast<u32*>(&self->m_vecGoalPos.y) = *reinterpret_cast<const u32*>(&target->y);
    *reinterpret_cast<u32*>(&self->m_vecGoalPos.z) = *reinterpret_cast<const u32*>(&target->z);
    _ReadWriteBarrier();
    if (!self->m_bLockYaw)
    {
        Vector* cur = Entity_GetOrigin_140B38600(self);
        float dy = target->y - cur->y;
        float dx = target->x - cur->x;
        self->m_flGoalYaw = ComputeYawDeg(dy, dx);
    }
}

// @decomp va=0x140c1fb40 symbol=CScriptMover_ClearYawLock_140C1FB40 status=cleaned name=sub_140c1fb40 subsys=server_and_world
// Unlocks yaw on a physics-movement script mover and recomputes target yaw toward its current goal.
extern "C" DECOMP_NOINLINE void CScriptMover_ClearYawLock_140C1FB40(CScriptMover* self)
{
    if (!self->m_bPhysicsMovement)
    {
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }

    self->m_bLockYaw = 0;
    if (self->m_nMoveMode == 0)
    {
        if (u8(self->m_iEFlags >> 11) & 1)
            CalcAbsOrigin_140D00790(self);
        float dy = self->m_vecGoalPos.y - self->m_absOrigin.y;
        float dx = self->m_vecGoalPos.x - self->m_absOrigin.x;
        self->m_flGoalYaw = ComputeYawDeg(dy, dx);
    }
}

// @decomp va=0x140ca75d0 symbol=MinHeap_UpdateKey_140CA75D0 status=cleaned name=sub_140ca75d0 subsys=server_and_world
// Sifts an existing node upward in a min-heap after its priority decreases.
extern "C" DECOMP_NOINLINE void MinHeap_UpdateKey_140CA75D0(PointerHeap* heap, HeapNode* target)
{
    s32 idx = 0;
    s32 n = heap->count;
    if (n <= 0)
        return;

    while (idx < n)
    {
        if (heap->data[idx] == target)
        {
            s32 parent = (idx - 1) / 2;
            while (idx > 0 && heap->data[parent]->priority > target->priority)
            {
                heap->data[idx] = heap->data[parent];
                idx = parent;
                parent = (parent - 1) / 2;
            }
            heap->data[idx] = target;
            return;
        }
        idx++;
    }
}

// @decomp va=0x140ca6510 symbol=CAI_HasActiveSlotInRange_140CA6510 status=cleaned name=sub_140ca6510 subsys=server_and_world
// Returns true if either timed AI slot has not expired and holds a value within [minVal, maxVal].
extern "C" DECOMP_NOINLINE bool CAI_HasActiveSlotInRange_140CA6510(SlotHolder* self, s32 minVal, s32 maxVal)
{
    float curtime = gpGlobals_14D4EC368->curtime;
    for (s64 i = 0; i < 2; i++)
    {
        if (self->slots[i].expireTime > curtime && minVal <= self->slots[i].value && self->slots[i].value <= maxVal)
            return true;
    }
    return false;
}

// @decomp va=0x140d63cc0 symbol=PathHeap_SiftUp_140D63CC0 status=cleaned name=sub_140d63cc0 subsys=server_and_world
// Inserts or promotes a pathfinding node upward in the 1-indexed binary min-heap.
extern "C" DECOMP_NOINLINE void PathHeap_SiftUp_140D63CC0(s32 idx, PathNode* node, float cost)
{
    PathHeapEntry* cur = &g_PathHeap_16953AED0[idx];
    while (idx > 1)
    {
        s32 parent = idx / 2;
        PathHeapEntry* par = &g_PathHeap_16953AED0[parent];
        if (cost >= par->cost)
            break;
        *cur = *par;
        cur->node->heapIdx = idx;
        cur = par;
        idx = parent;
    }
    cur->cost = cost;
    cur->node = node;
    node->heapIdx = idx;
}

// @decomp va=0x140ca3140 symbol=CAI_GetDifficultyFloat_140CA3140 status=cleaned name=sub_140ca3140 subsys=server_and_world
// Returns an override float or the NPC table value corresponding to the clamped difficulty level.
extern "C" DECOMP_NOINLINE float CAI_GetDifficultyFloat_140CA3140(DifficultyWrapper* self)
{
    if (self->overrideVal < 0.0f)
    {
        DifficultyOwner* owner = self->owner;
        s32 diff = owner->m_iDifficulty;
        if (diff < 1)
            diff = 1;
        else if (diff > 3)
            diff = 3;

        s32 offset;
        switch (diff)
        {
        case 1:
            offset = 0xa1c;
            break;
        case 2:
            offset = 0xa20;
            break;
        case 3:
            offset = 0xa24;
            break;
        default:
            offset = 0xa1c;
            break;
        }

        u8* entry = g_pNpcTypeTable_165E4B850 + static_cast<s64>(owner->m_iType) * 0x1e10;
        return *reinterpret_cast<float*>(entry + offset);
    }
    return self->overrideVal;
}

// @decomp va=0x140cb4dd0 symbol=FindFirstActiveEntity_140CB4DD0 status=cleaned name=sub_140cb4dd0 subsys=server_and_world
// Iterates the active non-dormant entity list and returns the first match accepted by the enumerator.
extern "C" DECOMP_NOINLINE CEntity* FindFirstActiveEntity_140CB4DD0()
{
    IEntEnum enumerator;
    enumerator.vtable = reinterpret_cast<bool (**)(IEntEnum*, CEntity*)>(&g_FindMatchingVtbl_1415103E8);
    enumerator.result = nullptr;

    s32 count = g_nEntListCount_1657894C0;
    CEntity** list = (count > 0) ? g_pEntList_1657894A8 : nullptr;
    for (s32 i = 0; i < count; i++)
    {
        CEntity* ent = list[i];
        if ((ent->m_iEFlags & 1) == 0 && ent->m_bDormant == 0)
        {
            if (!enumerator.vtable[0](&enumerator, ent))
                break;
        }
        count = g_nEntListCount_1657894C0;
    }
    return enumerator.result;
}

static DECOMP_FORCEINLINE HandleObj* UnwrapRef(void* p)
{
    EntityRefHolder* holder = GetEntityRef_140B5E5F0(p);
    return reinterpret_cast<HandleObj* (*)(EntityRefHolder*)>(holder->vtable[0x258 / 8])(holder);
}

// @decomp va=0x140c1f7f0 symbol=CScriptMover_MoveToRelative_140C1F7F0 status=cleaned name=sub_140c1f7f0 subsys=server_and_world
// Sets a script mover goal position relative to an optional parent entity.
extern "C" DECOMP_NOINLINE void CScriptMover_MoveToRelative_140C1F7F0(CScriptMover* self, const Vector* target, void* parentArg)
{
    if (!self->m_bPhysicsMovement)
    {
        Warning_1408DDB70("This function is only valid with physics-movement scriptmovers.\n");
        return;
    }
    if (self->m_iEFlags & 1)
    {
        Warning_1408DDB70("Trying to move a script_mover marked for deletion\n");
        return;
    }

    HandleObj* parent = parentArg ? UnwrapRef(parentArg) : nullptr;
    if (parent)
    {
        self->m_nMoveMode = 1;
        *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x13c4) = parent->id;
        Vector tmp;
        Vector* rel = CalcRelativeOffset_140C1C150(&tmp, parent, target);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.x) = *reinterpret_cast<const u32*>(&rel->x);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.y) = *reinterpret_cast<const u32*>(&rel->y);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.z) = *reinterpret_cast<const u32*>(&rel->z);
    }
    else
    {
        self->m_nMoveMode = 0;
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.x) = *reinterpret_cast<const u32*>(&target->x);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.y) = *reinterpret_cast<const u32*>(&target->y);
        *reinterpret_cast<u32*>(&self->m_vecGoalPos.z) = *reinterpret_cast<const u32*>(&target->z);
    }
}

} // namespace AgW2CMoverAndAI
