// @decomp-ltcg
// Server AI: follow behavior and cooldown timestamp helpers.
#include "tier0/platform.h"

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
