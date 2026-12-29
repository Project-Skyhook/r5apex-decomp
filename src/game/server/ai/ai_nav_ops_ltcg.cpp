// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from ai_nav_ops_ltcg.cpp ---
namespace ag_u0 {
// Source Engine AI behavior helpers with LTCG register preservation.


struct AIOuter
{
    u8  pad_00[0x5bfc];
    u32 flags5bfc;
};

struct AIFollowBehav
{
    void**   vtbl;
    AIOuter* outer;
    u8       pad_10[0x39];
    u8       active49;
};

static volatile u64 g_aiLtcgS1;
static volatile u64 g_aiLtcgS2;
static volatile u64 g_aiLtcgS3;

// Leaf helper preserving r8 across calls under LTCG.
static DECOMP_NOINLINE bool sub_140ed66e0(AIOuter* outer)
{
    u64 a = outer->flags5bfc;
    u64 b = g_aiLtcgS1;
    g_aiLtcgS2 = a + b;
    g_aiLtcgS3 = a ^ b;
    return (a & 1u) != 0;
}

extern "C" __declspec(dllexport) bool __keep_ag_w4c_ai_behav_ltcg(AIOuter* o)
{
    return sub_140ed66e0(o);
}

// @decomp va=0x140ee2b50 symbol=CAI_FollowBehavior_vfunc_12 status=cleaned name=CAI_FollowBehavior::vfunc_12 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_FollowBehavior_vfunc_12(AIFollowBehav* self)
{
    if (self->active49 && !(self->outer->flags5bfc & 0xc00u) && sub_140ed66e0(self->outer))
        return reinterpret_cast<bool(*)(AIFollowBehav*)>(self->vtbl[0x128 / 8])(self) != false;
    return false;
}
} // namespace ag_u0

// --- Merged from ai_nav_ops_ltcg_2.cpp ---
namespace ag_u1 {
// Source Engine AI and navigation helpers using LTCG register preservation.


struct HullEntry
{
    const char* name;
    u8          pad[0x38];
};
static_assert(sizeof(HullEntry) == 0x40, "HullEntry size");

extern "C" {
extern HullEntry g_HullTable_1427c2860[7];
extern u8*       g_pNavMgr_14d4ecf30;

void        __cdecl    Warning_1408ddb70(const char* fmt, ...);
void        __fastcall sub_140e97b00(void* npc, bool flag);
const char* __fastcall sub_140c947a0(void* variant);
void*       __fastcall sub_140ea3e40(void* npc, s32 a, bool b);
void        __fastcall sub_140f02e80(void* mgr, void* target);
void        __fastcall sub_140ef49f0(void* self, bool isLeft);
void __fastcall shared_vfunc_e9ccc0(void* self, void* evt);
void __fastcall shared_vfunc_e868f0(void* self);
}

static volatile u64 g_aiVstrSink;
static volatile u64 g_aiVstrArr[8];

// Match V_stricmp volatile register footprint (rax, rcx, rdx, r8, r9, r10; preserves r11).
static DECOMP_NOINLINE s32 V_strcmp(const char* a, const char* b)
{
    const u8* p1 = reinterpret_cast<const u8*>(a);
    const u8* p2 = reinterpret_cast<const u8*>(b);
    for (;;)
    {
        s32 c1 = *p1;
        s32 c2 = *p2;
        if (c1 == c2)
        {
            if (c1 == 0)
                return 0;
        }
        else
        {
            if (c2 == 0)
                return c1 - c2;
            s32 l1 = (static_cast<u32>(c1 - 'A') <= 25u) ? (c1 + 32) : c1;
            s32 l2 = (static_cast<u32>(c2 - 'A') <= 25u) ? (c2 + 32) : c2;
            if (l1 != l2)
                return l1 - l2;
        }
        ++p1;
        ++p2;
    }
}

static DECOMP_NOINLINE void sub_140d2a440(void* obj)
{
    u64 a = *static_cast<u64*>(obj);
    g_aiVstrArr[a & 7] = a ^ 0x12345ULL;
}

static DECOMP_NOINLINE void sub_140f29860(void* slot, void* out, s32 mode)
{
    u64 a = *static_cast<u64*>(slot);
    u64 b = static_cast<u64>(mode);
    u64 c = a ^ b;
    u64 d = (a + 3) ^ (b + 5);
    g_aiVstrArr[a & 7] = c;
    g_aiVstrArr[b & 7] = d;
    *static_cast<u64*>(out) = c + d;
}

// FindEntityByName takes 7 arguments including this; the filter parameter is unused in the LTCG callee.
static DECOMP_NOINLINE void* sub_140d37240(void* unused, void* prev, const char* name, void* a, void* b, void* c, void* filter)
{
    (void)unused;
    (void)filter;
    g_aiVstrArr[0] = reinterpret_cast<u64>(prev) ^ reinterpret_cast<u64>(name);
    g_aiVstrArr[1] = reinterpret_cast<u64>(a) ^ reinterpret_cast<u64>(b) ^ reinterpret_cast<u64>(c);
    return reinterpret_cast<void*>(g_aiVstrArr[0]);
}

extern "C" __declspec(dllexport) void __keep_ag_w4c_ai_vstrcmp_stubs(void* a, void* b, s32 mode, const char* c, const char* d, void* e, void* f)
{
    sub_140d2a440(a);
    sub_140f29860(a, b, mode);
    g_aiVstrSink += static_cast<u64>(V_strcmp(c, d));
    g_aiVstrSink += reinterpret_cast<u64>(sub_140d37240(a, b, c, const_cast<char*>(d), e, f, a));
}

// @decomp va=0x140ec3360 symbol=CNPC_Flyer_vfunc_66 status=cleaned name=CNPC_Flyer::vfunc_66 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CNPC_Flyer_vfunc_66(u8* self)
{
    sub_140d2a440(self + 0x66a4);
    shared_vfunc_e868f0(self);
}

// @decomp va=0x140f1cf40 symbol=Nav_QuerySlot status=cleaned name=sub_140f1cf40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void* Nav_QuerySlot(void* a, void* out, s32 mode, s32 idx)
{
    void** slots = *reinterpret_cast<void***>(g_pNavMgr_14d4ecf30 + 0x1070);
    sub_140f29860(slots[idx], out, mode);
    return out;
}

// @decomp va=0x140ef4f40 symbol=AI_HandleAnimEvent status=cleaned name=shared_vfunc_ef4f40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_HandleAnimEvent(void* self, u8* evt)
{
    if ((*reinterpret_cast<u32*>(evt + 0x18) & 0x400) != 0 && *reinterpret_cast<u16*>(evt + 0x02) == 0x72)
    {
        bool isLeft = (V_strcmp(*reinterpret_cast<const char**>(evt + 0x08), "leftHand") == 0);
        sub_140ef49f0(self, isLeft);
        return;
    }
    shared_vfunc_e9ccc0(self, evt);
}

// @decomp va=0x140ec0dd0 symbol=AI_SetHullTypeByName status=cleaned name=sub_140ec0dd0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetHullTypeByName(u8* npc, const char* name)
{
    if (!name)
        return;
    for (s32 i = 0; i < 7; ++i)
    {
        if (V_strcmp(name, g_HullTable_1427c2860[i].name) == 0)
        {
            *reinterpret_cast<s32*>(npc + 0x15f4) = i;
            sub_140e97b00(npc, true);
            return;
        }
    }
    Warning_1408ddb70("Invalid hull type '%s'\n", name);
}

// @decomp va=0x140eb91d0 symbol=AI_SetScriptTarget status=cleaned name=sub_140eb91d0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_SetScriptTarget(u8* npc, u8* inputData)
{
    const char* name = sub_140c947a0(inputData + 0x10);
    void* target;
    if (V_strcmp(name, "!activator") == 0)
        target = *reinterpret_cast<void**>(inputData);
    else
        target = sub_140d37240(nullptr, nullptr, name, nullptr, nullptr, nullptr, nullptr);
    if (!target)
        return;
    void* cur = reinterpret_cast<void*(*)(u8*)>((*reinterpret_cast<void***>(npc))[0x3f8 / 8])(npc);
    if (cur == target)
    {
        sub_140ea3e40(npc, 0, true);
        if (!npc[0xdc0] || *reinterpret_cast<s32*>(npc + 0x5a84) != 6)
        {
            s32 st = *reinterpret_cast<s32*>(npc + 0x5a84);
            if (st != 2 && st != 7)
                *reinterpret_cast<s32*>(npc + 0x5a84) = 2;
        }
    }
    sub_140f02e80(*reinterpret_cast<void**>(npc + 0x5cd0), target);
}
} // namespace ag_u1

// --- Merged from ai_nav_ops_ltcg_3.cpp ---
namespace ag_u2 {
// Source Engine server AI: CUtlVector AddToTail attachment helper.

namespace AgW4lAiUtlVec
{
struct IMemAlloc_av
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C"
{
    IMemAlloc_av* g_pMemAlloc_14d40b538;
    IMemAlloc_av* InitMemAlloc_140462930();
}

static FORCEINLINE IMemAlloc_av* EnsureMem_av()
{
    IMemAlloc_av* p = g_pMemAlloc_14d40b538;
    if (!p)
    {
        p = InitMemAlloc_140462930();
        g_pMemAlloc_14d40b538 = p;
    }
    return p;
}

template <typename T, s64 InitCount>
struct UtlMem_av
{
    T* m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void Grow(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<T*>(EnsureMem_av()->Realloc(m_pMemory, m_nAllocCount * static_cast<s64>(sizeof(T))));
        }
        else
        {
            size_t nBytes = m_nAllocCount * static_cast<s64>(sizeof(T));
            m_pMemory = static_cast<T*>(EnsureMem_av()->Alloc(nBytes));
        }
    }
};

template <typename T, s64 InitCount = 4>
struct UtlVec_av
{
    UtlMem_av<T, InitCount> m_Memory;
    s32 m_Size;
    u32 pad1C;

    FORCEINLINE void AddToTail(const T& elem)
    {
        const s32 idx = m_Size;
        s64 need = static_cast<s64>(idx + 1) - m_Memory.m_nAllocCount;
        if (need > 0)
            m_Memory.Grow(static_cast<s64>(idx + 1));
        m_Size++;
        m_Memory.m_pMemory[idx] = elem;
    }
};

struct Item_e85
{
    void** vtbl;
    u8 pad08[0x38];
    void* m_pOwner40; // +0x40
};

struct Holder_e85
{
    u8 pad00[0x5968];
    u8 m_sub5968[0xa8];
    UtlVec_av<void*, 4> m_vec; // +0x5a10
};
} // namespace AgW4lAiUtlVec

using namespace AgW4lAiUtlVec;

// @decomp va=0x140e85ef0 symbol=AiUtlVec_AttachItem_140E85EF0 status=cleaned name=sub_140e85ef0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AiUtlVec_AttachItem_140E85EF0(Holder_e85* self, Item_e85* item)
{
    void* p = item;
    self->m_vec.AddToTail(p);
    using Fn = void (__fastcall*)(void*, void*);
    reinterpret_cast<Fn>(item->vtbl[0x10 / 8])(item, self);
    item->m_pOwner40 = self ? self->m_sub5968 : nullptr;
}
} // namespace ag_u2

// --- Merged from ai_nav_ops_ltcg_4.cpp ---
namespace ag_u3 {
// Server AI schedule selector dispatch wrapper.

namespace AgW4mAiSchedLtcg
{
struct __multiple_inheritance SelectorOwner;
using Callback = int (SelectorOwner::*)();

struct ScheduleSelector
{
    u64 selection;
    s32 type;
    bool silent;
    u8 pad[3];
    s32 index;
};

struct NPC
{
    u8 base[0x6408];
    s32 lastSelection;
    u32 selectedAt[3];
    u64 selections[3];
};

struct FrameState
{
    u8 base[0x10];
    u32 tickBits;
};
} // namespace AgW4mAiSchedLtcg

using namespace AgW4mAiSchedLtcg;

extern "C" s32 g_scheduleType_14172B818;
extern "C" const Callback* g_scheduleCallbacks_165DB1718;
extern "C" FrameState* g_eventFrameState_14D4EC368;
extern "C" s32 RunScheduleSelector_140EDD0B0(NPC* self, const ScheduleSelector* selector);

static FORCEINLINE void PushSelection(NPC* self, const u64* selection)
{
    const s32 index = (self->lastSelection + 1) % 3;
    const FrameState* frame = g_eventFrameState_14D4EC368;
    self->lastSelection = index;
    self->selectedAt[index] = frame->tickBits;
    self->selections[index] = *selection;
}

// @decomp va=0x140ef2e60 symbol=RunScheduleSelector2_140EF2E60 status=cleaned name=shared_vfunc_ef2e60 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE s32 RunScheduleSelector2_140EF2E60(NPC* self, const ScheduleSelector* selector)
{
    if (selector->type != g_scheduleType_14172B818)
        return RunScheduleSelector_140EDD0B0(self, selector);
    const Callback callback = g_scheduleCallbacks_165DB1718[selector->index];
    const s32 schedule = (reinterpret_cast<SelectorOwner*>(self)->*callback)();
    if (schedule && !selector->silent)
        PushSelection(self, &selector->selection);
    return schedule;
}
} // namespace ag_u3

// --- Merged from ai_nav_ops_ltcg_5.cpp ---
namespace ag_u4 {
// Source Engine server AI: follow behavior cleanup vfunc.

namespace AgW4nAiFollowV19
{
struct FollowBehavior
{
    u8 pad00[0x50];
    u32 handle50;
    u8 pad54[0x118 - 0x54];
    void* target118;
};

extern "C" void Clobber_140EEB299(void*);

static DECOMP_NOINLINE void Detach_140EEB2C0(void* unused, void** slot)
{
    (void)unused;
    Clobber_140EEB299(*slot);
    if (slot && *slot)
        *slot = nullptr;
}
} // namespace AgW4nAiFollowV19

using namespace AgW4nAiFollowV19;

// @decomp va=0x140ee2f30 size=64 status=cleaned symbol=CAI_FollowBehavior_Vfunc19_140EE2F30 name=CAI_FollowBehavior::vfunc_19 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_FollowBehavior_Vfunc19_140EE2F30(FollowBehavior* self)
{
    if (self->target118)
    {
        Detach_140EEB2C0(self, &self->target118);
        self->target118 = nullptr;
        self->handle50 = 0xFFFFFFFFu;
    }
}
} // namespace ag_u4

// --- Merged from ai_nav_ops_ltcg_6.cpp ---
namespace ag_u5 {
// Server AI: script callback dispatch helper.

namespace AgW4nAiScriptCbLtcg
{
struct SQObject
{
    void* ptr;
    u32 pad08;
    s16 flags;
    s16 kind;
};

static DECOMP_NOINLINE void PostNotify_140EF5CF0(void*, void* ent)
{
    volatile u8* p = static_cast<volatile u8*>(ent);
    if (p)
        *p = *p;
}

extern "C"
{
    extern void* g_Callback_1417292E8;
    extern void* g_VM_14D4EA680;
    void* GetScriptInstance_140B5EB70(void* ent);
    void CallScript_141055BF0(void* vm, void* fn, SQObject* argv, s32 argc, void* ctx, void* out);
}
} // namespace AgW4nAiScriptCbLtcg

using namespace AgW4nAiScriptCbLtcg;

// @decomp va=0x140e86b40 size=97 status=cleaned symbol=AI_RunScriptCallback_140E86B40 name=shared_vfunc_e86b40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_RunScriptCallback_140E86B40(void* self)
{
    void* cb = g_Callback_1417292E8;
    if (cb)
    {
        void* inst = GetScriptInstance_140B5EB70(self);
        SQObject arg;
        arg.flags = 0;
        arg.kind = 35;
        arg.ptr = inst;
        CallScript_141055BF0(g_VM_14D4EA680, cb, &arg, 1, nullptr, nullptr);
    }
    PostNotify_140EF5CF0(nullptr, self);
}
} // namespace ag_u5

// --- Merged from ai_nav_ops_ltcg_7.cpp ---
namespace ag_u6 {
// Server AI: follow behavior and cooldown timestamp helpers.

namespace AgW4nAiSmallTwins
{
struct HandleEntry
{
    void* ent;
    u32 serial;
    u8 pad[0x24];
};
static_assert(sizeof(HandleEntry) == 0x30, "HandleEntry size");

struct Globals
{
    u8 pad00[0x10];
    f32 curTime;
};

struct FollowBehavior
{
    u8 pad00[0x08];
    void* owner;        // +0x08
    u8 pad10[0x50 - 0x10];
    u32 targetHandle;   // +0x50
    u8 pad54[0x118 - 0x54];
    void* cachedNode;   // +0x118
    u8 pad120[0x08];
    u32 flags128;       // +0x128
};

extern "C"
{
    extern HandleEntry g_EntityList_14241F1A8[];
    extern Globals* g_Globals_14D4EC368;
    void Clobber_140EE9999(void*);
}

struct Record84
{
    u8 pad00[0x84];
    f32 expireTime;     // +0x84
};

struct RecordList
{
    u8 pad00[0x1068];
    s32 count;          // +0x1068
    u32 pad106C;
    Record84** items;   // +0x1070
};

struct Sub5C28
{
    u8 pad00[0x38];
    RecordList* list;   // +0x38
};

struct AIEnt
{
    u8 pad00[0x5C28];
    Sub5C28* sub;       // +0x5C28
    u8 pad5C30[0x5DF4 - 0x5C30];
    s32 activeIdx;      // +0x5DF4
    u8 pad5DF8[0x5DFF - 0x5DF8];
    u8 activeFlag;      // +0x5DFF
};

extern "C" Record84 g_DefaultRecord_1427C0300;

// Local LTCG callee model matching ExpireNavigationRecord (0x140ec8bc0).
static DECOMP_NOINLINE void Prepare_140EC8BC0(AIEnt* self)
{
    s32 idx = self->activeIdx;
    if (idx != -1)
    {
        RecordList* list = self->sub->list;
        Record84* rec;
        if (idx >= 0 && idx < list->count)
            rec = list->items[idx];
        else if (list->count == 0)
            rec = &g_DefaultRecord_1427C0300;
        else
            rec = list->items[0];
        rec->expireTime = g_Globals_14D4EC368->curTime;
        self->activeIdx = -1;
    }
}

static DECOMP_NOINLINE bool UpdateTarget_140EE81D0(void* unused, void* target, void* owner, u32 flags, void** outNode)
{
    (void)unused;
    Clobber_140EE9999(owner);
    volatile u8* p = static_cast<volatile u8*>(target);
    if (p && owner && flags && outNode)
        return *p != 0;
    return target != nullptr;
}

static __forceinline void* Resolve(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        HandleEntry& e = g_EntityList_14241F1A8[static_cast<u16>(h)];
        if (e.serial == (h >> 16))
            return e.ent;
    }
    return nullptr;
}
} // namespace AgW4nAiSmallTwins

using namespace AgW4nAiSmallTwins;

// @decomp va=0x140ee2f70 size=117 status=cleaned symbol=CAI_FollowBehavior_Vfunc16_140EE2F70 name=CAI_FollowBehavior::vfunc_16 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CAI_FollowBehavior_Vfunc16_140EE2F70(FollowBehavior* self)
{
    u32 h = self->targetHandle;
    if (Resolve(h) && !self->cachedNode)
    {
        if (!UpdateTarget_140EE81D0(self, Resolve(h), self->owner, self->flags128, &self->cachedNode))
            self->targetHandle = 0xFFFFFFFFu;
    }
}

// @decomp va=0x140ec8b70 size=68 status=cleaned symbol=AI_StartCooldown_140EC8B70 name=sub_140ec8b70 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_StartCooldown_140EC8B70(AIEnt* self, u8* record)
{
    Prepare_140EC8BC0(self);
    *reinterpret_cast<f32*>(record + 0x84) = g_Globals_14D4EC368->curTime + 60.0f;
    self->activeIdx = *reinterpret_cast<s32*>(record);
    self->activeFlag = 1;
}
} // namespace ag_u6
