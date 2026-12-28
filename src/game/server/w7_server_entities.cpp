// @decomp-flags /fp:precise
// Server entity state setters, network handle helpers, and world math utilities.

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <intrin.h>
#include <math.h>

struct CEntInfo
{
    void* m_pEntity;        // +0x00
    u32 m_SerialNumber;     // +0x08
    u32 m_Pad0c;            // +0x0c
    void* m_pPrev;          // +0x10
    void* m_pNext;          // +0x18
    void* m_pClassName;     // +0x20
    void* m_pTargetName;    // +0x28
}; // size 0x30

struct CServerEntityListEntry
{
    u8 pad_00[0x28];
    void* m_pField28;       // +0x28
    void* m_pField30;       // +0x30
}; // size 0x30

struct CEdictChangeInfo
{
    u8 pad_00[0x40];
    volatile short m_Flags[1]; // +0x40
};

struct CGlobalVarsServer
{
    u8 pad_00[0x10];
    f32 curtime;            // +0x10
    u8 pad_14[0x64];
    CEdictChangeInfo* m_pEdictFlags; // +0x78
};

struct CBaseEntityNet
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
};

extern "C" CGlobalVarsServer* g_pGlobalsServer;
extern "C" CEntInfo g_ServerEntInfo[];
extern "C" CServerEntityListEntry g_ServerEntInfoBase[];
extern "C" void Script_RaiseError(const char* fmt, ...);

FORCEINLINE void NetworkStateChanged_Inline(CBaseEntityNet* ent)
{
    s16 idx = ent->m_nEdictIndex;
    if (idx != -1)
    {
        _InterlockedOr16(&g_pGlobalsServer->m_pEdictFlags->m_Flags[idx], 0x200);
    }
}

FORCEINLINE void* ResolveServerEHandle(u32 handle)
{
    if (handle == 0xffffffffu)
        return NULL;
    u32 idx = handle & 0xffffu;
    u32 serial = handle >> 16;
    CEntInfo* info = &g_ServerEntInfo[idx];
    if (info->m_SerialNumber != serial)
        return NULL;
    return info->m_pEntity;
}

template <typename T>
FORCEINLINE void SetNetFloatRef(CBaseEntityNet* ent, f32* slot, const f32& val)
{
    if (*(const u32*)slot != *(const u32*)&val)
    {
        NetworkStateChanged_Inline(ent);
        *slot = val;
    }
}

struct CScriptNetData_Global
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0xb26];
    f32 m_flValues[1];      // +0xb80
};

struct CScriptNetData_PlayerGlobal
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0xb2e];
    f32 m_flValues[1];      // +0xb88
};

struct CScriptNetData_TitanSoul
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0xae6];
    f32 m_flValues[1];      // +0xb40
};

struct CScriptNetData_DeathBox
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0xade];
    f32 m_flValues[1];      // +0xb38
};

struct CEntityHandleBitSet
{
    u8 pad_00[0x3a0];
    u32 m_hTarget;          // +0x3a0
};

struct CTimedSlotEntry
{
    s32 m_nId;              // +0x00
    f32 m_flExpireTime;     // +0x04
};

struct CTimedSlotTable
{
    u8 pad_00[0x100];
    CTimedSlotEntry m_Slots[2]; // +0x100
};

// @decomp va=0x140ca4660 symbol=TimedSlotTable_Assign status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void TimedSlotTable_Assign(CTimedSlotTable* self, s32 id, f32 duration)
{
    CGlobalVarsServer* gv = g_pGlobalsServer;
    for (s32 i = 0; i < 2; ++i)
    {
        if (gv->curtime > self->m_Slots[i].m_flExpireTime)
        {
            self->m_Slots[i].m_nId = id;
            self->m_Slots[i].m_flExpireTime = duration + gv->curtime;
            return;
        }
    }
}

struct CPoolSlotEntry
{
    u8 pad_00[0x34];
    u8 m_bUsed;             // +0x34
    u8 pad_35[0x03];
}; // size 0x38

struct CPoolSlotRef
{
    u8 pad_00[0x10];
    s32 m_nIndex;           // +0x10
};

extern "C" CPoolSlotEntry g_PoolSlots[10];

// @decomp va=0x140ca76e0 symbol=PoolSlot_GetOrAlloc status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE CPoolSlotEntry* PoolSlot_GetOrAlloc(CPoolSlotRef* self)
{
    if (self->m_nIndex != -1)
        return &g_PoolSlots[self->m_nIndex];
    for (s32 i = 0; i < 10; ++i)
    {
        if (!g_PoolSlots[i].m_bUsed)
        {
            g_PoolSlots[i].m_bUsed = 1;
            self->m_nIndex = i;
            return &g_PoolSlots[i];
        }
    }
    return NULL;
}

struct CRepeatTimer
{
    s32 m_nStep;            // +0x00
    s32 m_nRemaining;       // +0x04
    u8 pad_08[0x04];
    s32 m_nMaxSteps;        // +0x0c
    f32 m_flNextTime;       // +0x10
    f32 m_flInterval;       // +0x14
    u8 pad_18[0x0c];
    u8 m_bActive;           // +0x24
    u8 m_bSyncToCurtime;    // +0x25
};

extern "C" void RepeatTimer_Reset(CRepeatTimer* self, s32 a, s32 b);

// @decomp va=0x140cb73d0 symbol=RepeatTimer_Advance status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void RepeatTimer_Advance(CRepeatTimer* self)
{
    self->m_nRemaining--;
    if (self->m_nStep >= self->m_nMaxSteps - 1)
        self->m_nStep = -1;
    if (self->m_bSyncToCurtime)
    {
        f32 t = self->m_flNextTime;
        f32 now = g_pGlobalsServer->curtime;
        self->m_flNextTime = (t > now) ? t : now;
        self->m_bSyncToCurtime = 0;
    }
    self->m_nStep++;
    self->m_flNextTime += self->m_flInterval;
    if (self->m_nRemaining <= 0)
        RepeatTimer_Reset(self, 0, 0);
    else
        self->m_bActive = 0;
}

struct CLinkedPoolNode
{
    CLinkedPoolNode* m_pFreeNext; // +0x00
    u8 pad_08[0x20];
    CLinkedPoolNode* m_pNext;     // +0x28
    CLinkedPoolNode* m_pPrev;     // +0x30
};

extern "C" s32 g_nLinkedPoolCount;
extern "C" CLinkedPoolNode* g_pLinkedPoolFreeList;

// @decomp va=0x140cbcbb0 symbol=LinkedPool_FreeChain status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void LinkedPool_FreeChain(CLinkedPoolNode* head)
{
    while (head)
    {
        CLinkedPoolNode* node = head;
        head = node->m_pNext;
        if (head)
            head->m_pPrev = node->m_pPrev;
        if (node->m_pPrev)
            node->m_pPrev->m_pNext = node->m_pNext;
        g_nLinkedPoolCount--;
        node->m_pFreeNext = g_pLinkedPoolFreeList;
        g_pLinkedPoolFreeList = node;
    }
}

struct COffhandHolder
{
    u8 pad_00[0x16b4];
    u32 m_hOffhandWeapons[6]; // +0x16b4
};

extern "C" void Player_ClearOffhandSlot(COffhandHolder* self, s32 slot);

struct CVariantParam
{
    u8 pad_00[0x10];
    s32 m_nIntVal;          // +0x10
    u8 pad_14[0x10];
    s32 m_nType;            // +0x24
};

struct CEntityAlphaNet
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0x89];
    u8 m_nAlpha;            // +0xe3
};

// @decomp va=0x140cfba30 symbol=Entity_SetRenderAlphaVariant status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetRenderAlphaVariant(CEntityAlphaNet* self, CVariantParam* var)
{
    s32 alpha;
    if (var->m_nType == 5)
    {
        alpha = var->m_nIntVal;
        if (alpha < 0)
            alpha = 0;
        else if (alpha > 255)
            alpha = 255;
    }
    else
    {
        alpha = 0;
    }
    if (self->m_nAlpha != (u8)alpha)
    {
        NetworkStateChanged_Inline((CBaseEntityNet*)self);
        self->m_nAlpha = (u8)alpha;
    }
}

struct CUsableEntityNet
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0x5ce];
    s32 m_nUsablePriority;  // +0x628
};

// @decomp va=0x140d08560 symbol=Entity_SetUsablePriority status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void Entity_SetUsablePriority(CUsableEntityNet* self, s32 priority)
{
    if (priority < 0 || priority > 4)
    {
        Script_RaiseError("Usable priority not in range 0 to %i", 4);
        return;
    }
    if (self->m_nUsablePriority != priority)
    {
        NetworkStateChanged_Inline((CBaseEntityNet*)self);
        self->m_nUsablePriority = priority;
    }
}

struct CLevelProgressNet
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0xa5e];
    s32 m_nCurrent;         // +0xab8
    s32 m_nMax;             // +0xabc
};

extern "C" void LevelProgress_UpdateCurrent(CLevelProgressNet* self, s32 value);

struct CEventActionNode
{
    u8 pad_00[0x48];
    CEventActionNode* m_pNext; // +0x48
};

struct CEventSaveDataBlock
{
    u8 pad_00[0x14];
    u16 m_nNumFields;       // +0x14
};

struct CEventSaveRestoreArg
{
    u8* m_pData;            // +0x00
    u8 pad_08[0x08];
    CEventSaveDataBlock* m_pDesc; // +0x10
};

struct CSortedTimeNode
{
    u8 pad_00[0x04];
    f32 m_flTime;           // +0x04
    u8 pad_08[0x60];
    CSortedTimeNode* m_pNext; // +0x68
    CSortedTimeNode* m_pPrev; // +0x70
};

extern "C" CSortedTimeNode g_SortedTimeListHead;

// @decomp va=0x140d0e240 symbol=SortedTimeList_Insert status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE void SortedTimeList_Insert(void* unused, CSortedTimeNode* node)
{
    CSortedTimeNode* prev = &g_SortedTimeListHead;
    CSortedTimeNode* cur = g_SortedTimeListHead.m_pNext;
    while (cur)
    {
        if (cur->m_flTime > node->m_flTime)
            break;
        prev = cur;
        cur = cur->m_pNext;
    }
    node->m_pNext = prev->m_pNext;
    node->m_pPrev = prev;
    prev->m_pNext = node;
    if (node->m_pNext)
        node->m_pNext->m_pPrev = node;
}

struct CEntityNameCacheSource
{
    u8 pad_00[0x78];
    const char* m_pszClassName; // +0x78
    u8 pad_80[0x1b8];
    void* m_pCustomName;        // +0x238
};

struct CEntityNameCacheArg
{
    u8 pad_00[0x08];
    u32 m_hEntity;          // +0x08
};

struct CBreakableSurface
{
    u8 pad_00[0xc20];
    Vector m_vNormal;       // +0xc20
};

struct ConVarFloatServer
{
    u8 pad_00[0x68];
    f32 m_fValue;           // +0x68
};

extern "C" ConVarFloatServer* g_pBreakableNormalThresh;

struct CSlotOwner
{
    u8 pad_00[0xb10];
    s32 m_nSlotId;          // +0xb10
    s32 m_nMaxCount;        // +0xb14
    s32 m_nCurCount;        // +0xb18
};

extern "C" s32 g_nAvailableOwnersCount;
extern "C" s32* g_pAvailableOwnerIndices;
extern "C" CSlotOwner** g_ppSlotOwners;

// @decomp va=0x140d756f0 symbol=SlotOwner_FindAvailable status=matched subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SlotOwner_FindAvailable()
{
    for (s32 i = 0; i < g_nAvailableOwnersCount; ++i)
    {
        s32 idx = g_pAvailableOwnerIndices[i];
        CSlotOwner* owner = g_ppSlotOwners[idx];
        if (owner->m_nCurCount < owner->m_nMaxCount && owner->m_nSlotId != -1)
            return idx;
    }
    return -1;
}

struct CPlayerTouchNet
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0x621a];
    f32 m_flLastTouchTime;  // +0x6274
};

struct CSubEntityRef
{
    u8 pad_00[0x04];
    u32 m_hParent;          // +0x04
};

struct CHandleChainEnt
{
    u8 pad_00[0x3b8];
    void* m_pData;          // +0x3b8
    u8 pad_3c0[0xf38];
    s32 m_nSubCount;        // +0x12f8
    u8 pad_12fc[0x04];
    CSubEntityRef* m_pSubs; // +0x1300
};

struct CRopeEntityNet
{
    u8 pad_00[0x58];
    s16 m_nEdictIndex;      // +0x58
    u8 pad_5a[0xaee];
    s32 m_nSliceCount;      // +0xb48
};

FORCEINLINE f32 ClampWorldCoord(f32 x)
{
    const f32 lo = -65535.0f;
    const f32 hi = 65535.0f;
    if (lo > x)
        return lo;
    return (hi < x) ? hi : x;
}

struct CVehicleLaunch
{
    u8 pad_00[0x11f0];
    u32 m_hDriver;          // +0x11f0
    u8 pad_11f4[0x24];
    f32 m_flLaunchTime;     // +0x1218
};

extern "C" void Vehicle_ForceLaunchInternal(CVehicleLaunch* self);
