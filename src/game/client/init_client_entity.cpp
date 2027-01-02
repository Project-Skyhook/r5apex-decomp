#include "tier0/pointer_bits.h"
#include <float.h>
#include <intrin.h>
// @decomp-ltcg
// Initializes a client entity slot in the entity list and sets its model and initial state.
#include "tier0/platform.h"
#include "mathlib/vector.h"

namespace
{
struct EntitySlot
{
    void* m_pEntity;      // +0x00
    u32 m_nSerial;        // +0x08
    u32 pad_0c;
    EntitySlot* m_pPrev;  // +0x10
    EntitySlot* m_pNext;  // +0x18
};
static_assert(sizeof(EntitySlot) == 0x20, "EntitySlot size");

struct EntityListData
{
    EntitySlot* m_pTail;  // +0x142133f58
    EntitySlot* m_pHead;  // +0x142133f60
};

struct IClientUnknown
{
    struct VTable
    {
        void (*SetRefEHandle)(IClientUnknown*, const u32& handle);
    }* vtable;
};

struct C_BaseEntity
{
    struct VTable
    {
        void* pad0[0x40 / 8];
        const Vector* (*GetAbsOrigin)(C_BaseEntity*);
        void* pad1[(0xc8 - 0x48) / 8];
        bool (*PostInit)(C_BaseEntity*);
    }* vtable;
    byte pad_08[0x08];
    struct NetworkVTable
    {
        void* pad0[0x08 / 8];
        IClientUnknown* (*GetClientUnknown)(void*);
    }* m_Networkable;     // +0x10
    byte m_Renderable[0x20]; // +0x18
    int m_nEntIndex;      // +0x38
    byte pad_3c[0x404];
    byte m_b440;          // +0x440
    byte pad_441[0x17];
    byte m_Interp[0xc8];  // +0x458
    byte m_b520;          // +0x520
    byte pad_521[0x220];
    byte m_b741;          // +0x741
    u16 m_n742;           // +0x742
};

struct EngineClient
{
    struct VTable
    {
        void* pad[0x188 / 8];
        void (*RegisterRenderable)(EngineClient*, void* renderable, int group);
    }* vtable;
};

struct ModelInfo
{
    struct VTable
    {
        void* pad[0x10 / 8];
        int (*GetModelIndex)(ModelInfo*, const char* name);
    }* vtable;
};

struct EntRegistry
{
    struct VTable
    {
        void* pad[0x08 / 8];
        void (*OnEntityAdded)(EntRegistry*, IClientUnknown* unk, const u32& handle);
    }* vtable;
};

struct RandomStream
{
    struct VTable
    {
        void* pad[0x18 / 8];
        int (*RandomInt)(RandomStream*, int lo, int hi);
    }* vtable;
};

struct AuxEntry
{
    u32 lo : 10;
    u32 val : 14;
    u32 hi : 8;
    byte pad[0x0c];
};

extern "C" EngineClient* g_pEngine_14D415040;
extern "C" ModelInfo* g_pModelInfo_14D413E20;
extern "C" EntitySlot g_EntityList_141F33F58[];
extern "C" EntitySlot* g_pListTail_142133F58;
extern "C" EntitySlot* g_pListHead_142133F60;
extern "C" EntRegistry g_EntRegistry_141F33F50;
extern "C" RandomStream g_Random_141739BF8;
extern "C" AuxEntry g_AuxTable_1643F2B60[];

extern "C" int AllocClientOnlySlot_1406167A0();
extern "C" int Ent_GetRenderGroup_140617110(C_BaseEntity* self);
extern "C" void ReportError_1408DDB70(const char* fmt, ...);

extern "C" void Ent_SetModelIndex_1407DBE00(C_BaseEntity* self, int modelIndex);
extern "C" void Interp_Reset_1407F1510(void* interp);

}

// Client Entities: Toggle entity spatial-partition visibility flag and unlink/reset bounds.
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

namespace
{
struct ListEntry
{
    int owner;
    uint16_t slot;
    uint16_t pad06;
    uint16_t pad08;
    uint16_t next;
};
static_assert(sizeof(ListEntry) == 0x0c, "ListEntry size");

struct SlotEntry
{
    uint8_t pad00[0x06];
    uint16_t next;
};
static_assert(sizeof(SlotEntry) == 0x08, "SlotEntry size");

struct SpatialFlags
{
    uint32_t flags;
    uint8_t pad[12];
};

struct UtlShortVec
{
    uint16_t* memory;
    int64_t allocCount;
    int64_t growSize;
    int size;
    int pad1c;
};

struct BoxBounds
{
    float x, y, z, w;
};
struct SpatialBounds
{
    BoxBounds mins, maxs;
};
} // namespace

extern "C" {
extern __declspec(dllimport) void EnterCriticalSection(void*);
extern __declspec(dllimport) void LeaveCriticalSection(void*);
extern __declspec(dllimport) uint32_t GetCurrentThreadId();
extern uint8_t g_SpatialLock_164323518[];
extern uint32_t g_SpatialThreadId_1641E443C;
extern uint32_t g_PendingJob_164476B64;
extern SpatialFlags g_SpatialFlags_164352B64[];
extern uint16_t g_DirtyEntities_164476BE8[];
extern UtlShortVec g_HiddenList_16447ABF0;
extern uint16_t* (*g_GetHead_164476BD8)(uint16_t);
extern uint16_t* (*g_GetOwnerHead_164476BE0)(int);
extern ListEntry* g_ListEntries_164476BA0;
extern SlotEntry* g_SlotEntries_164476B68;

extern uint32_t g_FreeSlotHead_164476B88;

extern uint32_t g_FreeListHead_164476BC0;
extern SpatialBounds g_Bounds_1643B2B60[];
extern volatile long g_DirtyCount_16447ABE8;
extern void WaitForJob_14045BF20(uint32_t, int, uint64_t);
extern void ShortVec_Grow_1401EA950(UtlShortVec*, int64_t);
extern void UnlinkSlot_1406B5C80(SlotEntry**, uint16_t);
extern void UnlinkList_1406B5F10(ListEntry**, uint16_t);
extern void RemoveHiddenEntity_1405C8D50(uint32_t, uint16_t);
}

static DECOMP_NOINLINE void SetSpatialHidden_1405C8440(C_BaseEntity*, uint16_t entity, byte hidden)
{
    EnterCriticalSection(g_SpatialLock_164323518);
    if (GetCurrentThreadId() == g_SpatialThreadId_1641E443C && g_PendingJob_164476B64 != 0)
    {
        WaitForJob_14045BF20(g_PendingJob_164476B64, 0, ~0ull);
        g_PendingJob_164476B64 = 0;
    }

    uint32_t* flagsPtr = &g_SpatialFlags_164352B64[entity].flags;
    uint32_t flags = *flagsPtr;
    uint32_t isHidden = flags & 0x400000u;

    if (hidden)
    {
        if (!isHidden)
        {
            *flagsPtr = flags | 0x400000u;
            EnterCriticalSection(g_SpatialLock_164323518);
            int64_t idx = g_HiddenList_16447ABF0.size;
            if ((idx + 1) - g_HiddenList_16447ABF0.allocCount > 0)
                ShortVec_Grow_1401EA950(&g_HiddenList_16447ABF0, idx + 1 - g_HiddenList_16447ABF0.allocCount);
            ++g_HiddenList_16447ABF0.size;
            g_HiddenList_16447ABF0.memory[idx] = entity;
            LeaveCriticalSection(g_SpatialLock_164323518);

            uint16_t cur = *g_GetHead_164476BD8(entity);
            while (cur != 0xffff)
            {
                ListEntry& entry = g_ListEntries_164476BA0[cur];
                int owner = entry.owner;
                uint16_t slot = entry.slot;
                uint16_t* ownerHead = g_GetOwnerHead_164476BE0(owner);
                if (slot == *ownerHead)
                    *g_GetOwnerHead_164476BE0(owner) = g_SlotEntries_164476B68[slot].next;

                UnlinkSlot_1406B5C80(&g_SlotEntries_164476B68, slot);
                g_SlotEntries_164476B68[slot].next = uint16_t(g_FreeSlotHead_164476B88);
                g_FreeSlotHead_164476B88 = slot;

                uint16_t next = g_ListEntries_164476BA0[cur].next;
                UnlinkList_1406B5F10(&g_ListEntries_164476BA0, cur);
                g_ListEntries_164476BA0[cur].next = uint16_t(g_FreeListHead_164476BC0);
                g_FreeListHead_164476BC0 = cur;
                cur = next;
            }
            *g_GetHead_164476BD8(entity) = 0xffff;
        }
    }
    else if (isHidden)
    {
        *flagsPtr = flags & ~0x400000u;
        RemoveHiddenEntity_1405C8D50(*flagsPtr, entity);
        BoxBounds& mins = g_Bounds_1643B2B60[entity].mins;
        BoxBounds& maxs = g_Bounds_1643B2B60[entity].maxs;
        mins.x = FLT_MAX;
        mins.y = FLT_MAX;
        mins.z = FLT_MAX;
        mins.w = 0;
        maxs.x = -FLT_MAX;
        maxs.y = -FLT_MAX;
        maxs.z = -FLT_MAX;
        maxs.w = 0;
        uint32_t curFlags = *flagsPtr;
        if (!(curFlags & 0x200000u))
        {
            *flagsPtr = curFlags | 0x200000u;
            int64_t pos = _InterlockedExchangeAdd(&g_DirtyCount_16447ABE8, 1);
            g_DirtyEntities_164476BE8[pos] = entity;
        }
    }

    LeaveCriticalSection(g_SpatialLock_164323518);
}

// @decomp va=0x140617330 symbol=CBaseToggle_InitClientEntity_140617330 status=cleaned name=shared_vfunc_617330 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CBaseToggle_InitClientEntity_140617330(
    C_BaseEntity* self, const char* modelName, byte flag)
{
    self->m_b520 = 1;
    self->m_nEntIndex = AllocClientOnlySlot_1406167A0();
    g_pEngine_14D415040->vtable->RegisterRenderable(
        g_pEngine_14D415040, self->m_Renderable, Ent_GetRenderGroup_140617110(self));

    int modelIndex;
    if (modelName)
    {
        modelIndex = g_pModelInfo_14D413E20->vtable->GetModelIndex(g_pModelInfo_14D413E20, modelName);
        if (modelIndex == -1)
        {
            ReportError_1408DDB70(
                "Model '%s' could not be found for entity at (%.2f %.2f %.2f)",
                modelName,
                static_cast<double>(self->vtable->GetAbsOrigin(self)->x),
                static_cast<double>(self->vtable->GetAbsOrigin(self)->y),
                static_cast<double>(self->vtable->GetAbsOrigin(self)->z));
            return false;
        }
    }
    else
    {
        modelIndex = 0;
    }

    int entIndex = self->m_nEntIndex;
    IClientUnknown* unk = self->m_Networkable->GetClientUnknown(&self->m_Networkable);
    int slotIdx = 0x3ffe - entIndex;
    EntitySlot* slotInput = &g_EntityList_141F33F58[slotIdx];
    EntitySlot* slot = PointerOps::ThroughSimd(slotInput);
    slot->m_pEntity = unk;
    if (slot->m_pPrev != slot)
    {
        if (slot->m_pPrev)
            slot->m_pPrev->m_pNext = slot->m_pNext;
        else
            g_pListTail_142133F58 = slot->m_pNext;

        // Finish the predecessor update before reading the successor.
        _ReadWriteBarrier();
        if (slot->m_pNext)
            slot->m_pNext->m_pPrev = slot->m_pPrev;
        else
            g_pListHead_142133F60 = slot->m_pPrev;

        slot->m_pNext = slot;
        slot->m_pPrev = slot;
    }

    // Keep insertion ordered after unlinking and publish the head before fixing its neighbors.
    slot->m_pNext = nullptr;
    _ReadWriteBarrier();
    slot->m_pPrev = g_pListHead_142133F60;
    g_pListHead_142133F60 = slot;
    _ReadWriteBarrier();
    if (!slot->m_pPrev)
        g_pListTail_142133F58 = slot;
    else
        slot->m_pPrev->m_pNext = slot;

    u32 handle = (slot->m_nSerial << 16) | static_cast<u32>(slotIdx);
    unk->vtable->SetRefEHandle(unk, handle);
    u32 handleCopy = handle;
    g_EntRegistry_141F33F50.vtable->OnEntityAdded(&g_EntRegistry_141F33F50, unk, handleCopy);

    self->m_b440 = flag;
    if (self->m_b741)
        SetSpatialHidden_1405C8440(self, self->m_n742, flag);
    Ent_SetModelIndex_1407DBE00(self, modelIndex);
    Interp_Reset_1407F1510(self->m_Interp);
    if (self->m_n742 != 0xfffd)
    {
        g_AuxTable_1643F2B60[self->m_n742].val =
            g_Random_141739BF8.vtable->RandomInt(&g_Random_141739BF8, 0, 0x7fff) % 1024;
    }
    self->vtable->PostInit(self);
    return true;
}
