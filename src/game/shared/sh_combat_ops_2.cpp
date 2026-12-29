// @decomp-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>

// --- Merged from sh_combat_ops_21.cpp ---
namespace ag_u0 {
// Source Engine: Target aim point lookup (server and client).

namespace
{
struct Vec3
{
    float x;
    float y;
    float z;
};

struct TargetDesc
{
    uint8_t pad_0000[0x14];
    Vec3 m_aimOffset; // 0x14
};

struct ServerAimEnt
{
    void** vtable;
};

struct ClientAimEnt
{
    void** vtable;
};
} // namespace

extern "C" void Server_ComputeHitOrigin_140BE1970(void* pObj, Vec3* outPos, int flags);
extern "C" void Client_ComputeHitOrigin_140858710(void* pObj, Vec3* outPos, int flags);

// @decomp va=0x140f9eef0 symbol=Combat_GetAimPoint_Server_140F9EEF0 status=cleaned name=Combat_GetAimPoint_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* Combat_GetAimPoint_Server_140F9EEF0(
    Vec3* outPos,
    ServerAimEnt* owner,
    ServerAimEnt* target,
    bool preferDesc)
{
    if (preferDesc)
    {
        if (!target ||
            (!reinterpret_cast<bool(*)(ServerAimEnt*)>(target->vtable[0x2e8 / 8])(target) &&
             !reinterpret_cast<bool(*)(ServerAimEnt*)>(target->vtable[0x230 / 8])(target)))
        {
            TargetDesc* desc = reinterpret_cast<TargetDesc*(*)(ServerAimEnt*)>(owner->vtable[0xaf0 / 8])(owner);
            *outPos = desc->m_aimOffset;
            return outPos;
        }
    }

    if (target && reinterpret_cast<bool(*)(ServerAimEnt*)>(target->vtable[0x2e8 / 8])(target))
    {
        Server_ComputeHitOrigin_140BE1970(target, outPos, 0);
        return outPos;
    }

    reinterpret_cast<Vec3*(*)(ServerAimEnt*, Vec3*)>(target->vtable[0x4a8 / 8])(target, outPos);
    return outPos;
}

// @decomp va=0x1409d7710 symbol=Combat_GetAimPoint_Client_1409D7710 status=cleaned name=Combat_GetAimPoint_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3* Combat_GetAimPoint_Client_1409D7710(
    Vec3* outPos,
    ClientAimEnt* owner,
    ClientAimEnt* target,
    bool preferDesc)
{
    if (preferDesc)
    {
        if (!target ||
            (!reinterpret_cast<bool(*)(ClientAimEnt*)>(target->vtable[0x4b8 / 8])(target) &&
             !reinterpret_cast<bool(*)(ClientAimEnt*)>(target->vtable[0x598 / 8])(target)))
        {
            TargetDesc* desc = reinterpret_cast<TargetDesc*(*)(ClientAimEnt*)>(owner->vtable[0x880 / 8])(owner);
            *outPos = desc->m_aimOffset;
            return outPos;
        }
    }

    if (target)
    {
        void* hitObj = reinterpret_cast<void*(*)(ClientAimEnt*)>(target->vtable[0x550 / 8])(target);
        if (hitObj)
        {
            Client_ComputeHitOrigin_140858710(hitObj, outPos, 0);
            return outPos;
        }
    }

    reinterpret_cast<Vec3*(*)(ClientAimEnt*, Vec3*)>(target->vtable[0x638 / 8])(target, outPos);
    return outPos;
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_22.cpp ---
namespace ag_u1 {
// Source Engine: Server 20x20 doubly-linked entity pair bucket sweep and unlink.

namespace
{
struct PairNode
{
    uint8_t pad_0000[0x1f0];
    PairNode* m_pNext; // 0x1f0
    PairNode* m_pPrev; // 0x1f8
};
} // namespace

extern "C" PairNode* g_PairBuckets_14D4EDC10[20][20];
extern "C" int PairSweep_Callback_140F84AA0(void* ctx, PairNode* node, bool reverse);

// @decomp va=0x140f84ee0 symbol=Combat_SweepPairBuckets_140F84EE0 status=cleaned name=Combat_SweepPairBuckets subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool Combat_SweepPairBuckets_140F84EE0(
    void* ctx,
    int bucketIndex,
    bool reverse)
{
    bool ok = true;
    for (int i = 0; i < 20; ++i)
    {
        int row = reverse ? i : bucketIndex;
        int col = reverse ? bucketIndex : i;
        PairNode** pHead = &g_PairBuckets_14D4EDC10[row][col];
        PairNode* cur = *pHead;
        while (cur)
        {
            int action = PairSweep_Callback_140F84AA0(ctx, cur, reverse);
            switch (action)
            {
            case 0:
                cur = cur->m_pNext;
                break;
            case 1:
                ok = false;
                cur = cur->m_pNext;
                break;
            case 2:
            {
                PairNode* next = cur->m_pNext;
                if (next || cur->m_pPrev || *pHead == cur)
                {
                    if (cur->m_pNext)
                        cur->m_pNext->m_pPrev = cur->m_pPrev;
                    if (cur->m_pPrev)
                        cur->m_pPrev->m_pNext = cur->m_pNext;
                    if (*pHead == cur)
                        *pHead = cur->m_pNext;
                    cur->m_pNext = nullptr;
                    cur->m_pPrev = nullptr;
                }
                cur = next;
                break;
            }
            default:
                break;
            }
        }
    }
    return ok;
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_23.cpp ---
namespace ag_u2 {
// Source Engine: Intrusive dirty-node propagation across linked hierarchy nodes.

namespace
{
struct ParentNode
{
    uint8_t pad_0000[0x38];
    struct ListNode* m_pDirtyHead; // 0x38
    int32_t m_nDirtyCount;         // 0x40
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
};
} // namespace

// @decomp va=0x140aa6540 symbol=Combat_DirtyNodePropagate_140AA6540 status=cleaned name=Combat_DirtyNodePropagate subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Combat_DirtyNodePropagate_140AA6540(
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
} // namespace ag_u2

// --- Merged from sh_combat_ops_24.cpp ---
namespace ag_u3 {
// Source Engine: Particle random sequence initializer (Fisher-Yates shuffle).

extern "C" float g_ParticleRandTable_14131BD50[];

namespace
{
struct RandomSeqInit
{
    uint8_t pad_0000[0x78];
    int32_t m_nSequenceMin;   // 0x78
    int32_t m_nSequenceMax;   // 0x7c
    uint8_t m_bShuffle;       // 0x80
    uint8_t m_bLinear;        // 0x81
};

struct ParticleSystemRng
{
    uint8_t pad_0000[0x700];
    int32_t m_nRandOffset;    // 0x700
    int32_t m_nRandSeed;      // 0x704
};
} // namespace

// @decomp va=0x140ab6e60 symbol=C_INIT_RandomSequence_InitSequence_140AB6E60 status=cleaned name=C_INIT_RandomSequence_InitSequence subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_INIT_RandomSequence_InitSequence_140AB6E60(
    const RandomSeqInit* self,
    ParticleSystemRng* pParticles,
    int32_t* pTable)
{
    if (!self->m_bShuffle && !self->m_bLinear)
        return;

    pTable[0] = self->m_nSequenceMin;
    for (int32_t i = self->m_nSequenceMin; i <= self->m_nSequenceMax; ++i)
    {
        pTable[i + 1] = i;
    }

    if (self->m_bShuffle)
    {
        for (int32_t i = self->m_nSequenceMax; i > self->m_nSequenceMin; --i)
        {
            int32_t minSeq = self->m_nSequenceMin;
            int32_t offset = pParticles->m_nRandOffset;
            uint32_t idx = static_cast<uint32_t>(pParticles->m_nRandSeed + offset) & 0xfffu;
            pParticles->m_nRandOffset = offset + 1;
            int32_t swapIdx = minSeq + static_cast<int32_t>(static_cast<float>(i - minSeq + 1) * g_ParticleRandTable_14131BD50[idx]);
            int32_t tmp = pTable[i + 1];
            pTable[i + 1] = pTable[swapIdx + 1];
            pTable[swapIdx + 1] = tmp;
        }
    }
}
} // namespace ag_u3

// --- Merged from sh_combat_ops_25.cpp ---
namespace ag_u4 {
// Source Engine: Fullscreen viewport panel show/hide dispatcher (all/active/by-name).

namespace
{
struct ViewportPanel
{
    void** vtable;
};

struct ViewportHost
{
    void** vtable;
    uint8_t pad_0008[0x50];
    ViewportPanel** m_ppPanels; // 0x58
    uint8_t pad_0060[0x10];
    int32_t m_numPanels;        // 0x70
    uint8_t pad_0074[0x0c];
    ViewportPanel* m_pActive;   // 0x80
};

struct FocusMgr
{
    void** vtable;
};
} // namespace

extern "C" FocusMgr* g_pFocusMgr_1693EF490;

// @decomp va=0x140a6c7b0 symbol=FullscreenViewport_ShowPanel_140A6C7B0 status=cleaned name=FullscreenViewport_ShowPanel subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void FullscreenViewport_ShowPanel_140A6C7B0(
    ViewportHost* self,
    const char* name,
    bool show)
{
    void* basePtr = reinterpret_cast<uint8_t*>(self) - 0x2d0;
    ViewportHost* adjusted = !basePtr ? nullptr : self;
    if (adjusted != reinterpret_cast<ViewportHost*>(g_pFocusMgr_1693EF490))
        reinterpret_cast<void(*)(FocusMgr*)>(g_pFocusMgr_1693EF490->vtable[0x10 / 8])(g_pFocusMgr_1693EF490);

    if (strcmp(name, "all") == 0)
    {
        for (int i = 0; i < self->m_numPanels; ++i)
        {
            reinterpret_cast<void(*)(ViewportHost*, ViewportPanel*, bool)>(self->vtable[0x08 / 8])(
                self, self->m_ppPanels[i], show);
        }
        return;
    }

    ViewportPanel* panel;
    if (strcmp(name, "active") == 0)
        panel = self->m_pActive;
    else
        panel = reinterpret_cast<ViewportPanel*(*)(ViewportHost*, const char*)>(self->vtable[0x28 / 8])(self, name);

    if (panel)
    {
        reinterpret_cast<void(*)(ViewportHost*, ViewportPanel*, bool)>(self->vtable[0x08 / 8])(
            self, panel, show);
    }
}
} // namespace ag_u4

// --- Merged from sh_combat_ops_26.cpp ---
namespace ag_u5 {
// Source Engine: Weapon alt-fire charge step timer and queued cue dispatcher.

namespace
{
struct GlobalVarsBase
{
    uint8_t pad_0000[0x28];
    float curtime;
};

struct ClientWeaponCharge
{
    uint8_t pad_0000[0x1678];
    float m_chargeEndTime;     // 0x1678
    uint8_t pad_167c[0x76c];
    float m_altChargeRate;     // 0x1de8
    uint8_t pad_1dec[0x4];
    float m_altChargeStep;     // 0x1df0
    uint8_t pad_1df4[0x3];
    uint8_t m_bUseAltCallback; // 0x1df7
    uint8_t pad_1df8[0x248];
    uint8_t m_bHasEffects;     // 0x2040
    uint8_t pad_2041[0xcf];
    const char* m_cueStopB;    // 0x2110
    uint8_t pad_2118[0x10];
    const char* m_cueA;        // 0x2128
    uint8_t pad_2130[0x10];
    const char* m_cueStopA;    // 0x2140
    uint8_t pad_2148[0x8af];
    uint8_t m_bCueA;           // 0x29f7
    uint8_t m_bCueB;           // 0x29f8
    uint8_t m_bCueBMode;       // 0x29f9
    uint8_t pad_29fa[0x2];
    uint32_t m_cueStateA;      // 0x29fc
    uint32_t m_cueStateB;      // 0x2a00
    uint8_t pad_2a04[0x50];
    float m_stepStartTime;     // 0x2a54
    float m_stepNextTime;      // 0x2a58
    uint8_t pad_2a5c[0x8];
    uint8_t m_bStepReset;      // 0x2a64
    uint8_t pad_2a65[0xf04];
    uint8_t m_bStepInit;       // 0x3969
};
} // namespace

extern "C" GlobalVarsBase* gpGlobals_Client_14171F448;
extern "C" uint8_t g_bPredicting_1423312E8;
extern "C" uint8_t g_bFirstTimePredicted_1423312F8;
extern "C" const char g_EmptyString_141324120[];
extern "C" void Weapon_OnAltChargeChanged_140A49D30(ClientWeaponCharge* self);
extern "C" void Weapon_UpdateAltCharge_140A46ED0(ClientWeaponCharge* self);
extern "C" void Weapon_PlaySoundEvent_1408EA320(ClientWeaponCharge* self, uint16_t eventId);
extern "C" void Weapon_DispatchCue_140A4D620(ClientWeaponCharge* self, const char* cueA, const char* cueB);

// @decomp va=0x140a46e00 symbol=Weapon_UpdateAltChargeStep_140A46E00 status=cleaned name=Weapon_UpdateAltChargeStep subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_UpdateAltChargeStep_140A46E00(
    ClientWeaponCharge* self)
{
    float curtime = gpGlobals_Client_14171F448->curtime;
    if (!self->m_bStepInit)
    {
        float startTime = self->m_chargeEndTime - self->m_altChargeRate;
        self->m_stepNextTime = startTime;
        self->m_stepStartTime = startTime;
        if (self->m_bUseAltCallback)
        {
            self->m_bStepReset = 0;
            Weapon_OnAltChargeChanged_140A49D30(self);
        }
    }

    bool ready = (curtime >= self->m_stepNextTime);
    self->m_bStepInit = 1;
    if (self->m_bUseAltCallback)
        Weapon_UpdateAltCharge_140A46ED0(self);

    if ((!g_bPredicting_1423312E8 || g_bFirstTimePredicted_1423312F8) && ready)
    {
        self->m_stepNextTime += self->m_altChargeStep;
        if (self->m_bUseAltCallback)
            Weapon_OnAltChargeChanged_140A49D30(self);
    }
}

// @decomp va=0x140a4d770 symbol=Weapon_FlushQueuedCues_140A4D770 status=cleaned name=Weapon_FlushQueuedCues subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_FlushQueuedCues_140A4D770(
    ClientWeaponCharge* self)
{
    if (!self->m_bHasEffects)
        return;

    const char* cueA = g_EmptyString_141324120;
    const char* cueB = g_EmptyString_141324120;
    self->m_cueStateA = 0;
    self->m_cueStateB = 0;

    if (self->m_bCueA)
    {
        Weapon_PlaySoundEvent_1408EA320(self, 0x22cu);
        cueA = self->m_cueA;
        if (!g_bPredicting_1423312E8 || g_bFirstTimePredicted_1423312F8)
            self->m_bCueA = 0;
    }

    if (self->m_bCueB)
    {
        uint16_t eventId = !self->m_bCueBMode ? 0x22fu : 0x229u;
        Weapon_PlaySoundEvent_1408EA320(self, eventId);
        cueB = self->m_bCueBMode ? self->m_cueStopB : self->m_cueStopA;
        if (!g_bPredicting_1423312E8 || g_bFirstTimePredicted_1423312F8)
            self->m_bCueB = 0;
    }

    if (cueA[0] || cueB[0])
        Weapon_DispatchCue_140A4D620(self, cueA, cueB);
}
} // namespace ag_u5
