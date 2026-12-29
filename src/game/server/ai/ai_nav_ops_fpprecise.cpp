// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from ai_nav_ops_fpprecise.cpp ---
namespace ag_u0 {
// Source Engine: AI NPC special ability cooldown and readiness check.

struct GlobalVars
{
    u8 pad00[0x10];
    f32 curtime; // +0x10
};

extern GlobalVars* gpGlobals; // 0x14d4ec368

struct NPCClassEntry
{
    u8 pad00[0x19a0];
    f32 cooldown; // +0x19a0
    s32 maxCount; // +0x19a4
    u8 pad19A8[0x468];
}; // size 0x1e10

extern NPCClassEntry* g_pNPCClassTable; // 0x165e4b850

struct AINpcState
{
    u8 pad00[0x5b40];
    s32 classIdx;     // +0x5b40
    u8 pad5B44[0xa3c];
    u8 flag6580;      // +0x6580
    u8 pad6581[0x57];
    f32 lastTime65D8; // +0x65d8
    s32 count65DC;    // +0x65dc
};

extern "C" f32 __fastcall AI_ComputeReadyWeight(AINpcState* self); // 0x140c36d10

// @decomp va=0x140e91650 symbol=CAI_BaseNPC_CanPerformSpecial status=cleaned name=CAI_BaseNPC__CanPerformSpecial subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_BaseNPC_CanPerformSpecial(AINpcState* self)
{
    NPCClassEntry* entry = &g_pNPCClassTable[self->classIdx];
    if (self->count65DC >= entry->maxCount)
        return false;
    if (entry->cooldown > gpGlobals->curtime - self->lastTime65D8)
        return false;
    if (self->flag6580 != 0)
        return false;
    if (AI_ComputeReadyWeight(self) > 0.0f)
        return false;
    return true;
}
} // namespace ag_u0

// --- Merged from ai_nav_ops_fpprecise_2.cpp ---
namespace ag_u1 {
// Source Engine server AI: handle equality check and reset helpers.

namespace AgW4lAiHandles
{
struct EntInfo_48
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8  pad10[0x20];
};
static_assert(sizeof(EntInfo_48) == 0x30, "EntInfo_48 size");

extern "C"
{
    extern EntInfo_48 g_EntList_14241F1A8[];
    bool sub_140b5df30(void* self, u8* target);
    void sub_140ea3e40(void* self, s32 a2, s32 a3);
}

struct CHandle_ai
{
    u32 v;
    __forceinline u8* Get() const
    {
        if (v == 0xFFFFFFFFu)
            return nullptr;
        EntInfo_48* info = &g_EntList_14241F1A8[static_cast<u16>(v)];
        if (info->m_nSerial == static_cast<s32>(v >> 16))
            return info->m_pEntity;
        return nullptr;
    }
};

struct Owner_ec3_inner
{
    u8 pad00[0x10];
    u64 m_q10;
    u8 pad18[0x50];
    CHandle_ai m_hEnt68;
};

struct Owner_ec3_mid
{
    u8 pad00[0x40];
    Owner_ec3_inner* m_pInner;
};

struct Owner_ec3
{
    u8 pad00[0x5C28];
    Owner_ec3_mid* m_pMid;
};

struct Ai_ec0
{
    void** vtbl;
    u8 pad08[0x5CD8];
    CHandle_ai m_hTarget;
};
} // namespace AgW4lAiHandles

using namespace AgW4lAiHandles;

// @decomp va=0x140ec3820 symbol=AI_CheckNotOwner_140EC3820 status=cleaned name=shared_vfunc_ec3820 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool AI_CheckNotOwner_140EC3820(Owner_ec3* self, u8* target)
{
    Owner_ec3_inner* inner = self->m_pMid->m_pInner;
    if (inner->m_q10)
    {
        if (target == inner->m_hEnt68.Get())
            return false;
    }
    return sub_140b5df30(self, target);
}

// @decomp va=0x140ec0fd0 symbol=AI_ResetMatchingTarget_140EC0FD0 status=cleaned name=sub_140ec0fd0 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_ResetMatchingTarget_140EC0FD0(Ai_ec0* self)
{
    using GetFn = void* (__fastcall*)(Ai_ec0*);
    void* cur = reinterpret_cast<GetFn>(self->vtbl[0x3F8 / 8])(self);
    if (self->m_hTarget.Get() == cur)
        sub_140ea3e40(self, 0, 0);
    self->m_hTarget.v = 0xFFFFFFFFu;
}
} // namespace ag_u1

// --- Merged from ai_nav_ops_fpprecise_3.cpp ---
namespace ag_u2 {
// Server AI: resolve owner handle or return fallback world entity.

namespace AgW4nAiF06720
{
struct EntInfo
{
    u8* m_pEntity;
    s32 m_nSerial;
    u32 pad0C;
    u8  pad10[0x20];
};
static_assert(sizeof(EntInfo) == 0x30, "EntInfo size");

struct WorldState
{
    u8 pad00[0x3C040];
    u8* fallbackEnt;
};

struct Globals
{
    u8 pad00[0x78];
    WorldState* world;
};

extern "C"
{
    extern EntInfo g_EntList_14241F1A8[];
    extern Globals* g_Globals_14D4EC368;
}

static __forceinline u8* ResolveHandle(u32 h)
{
    if (h != 0xFFFFFFFFu)
    {
        EntInfo* info = &g_EntList_14241F1A8[static_cast<u16>(h)];
        if (info->m_nSerial == static_cast<s32>(h >> 16))
            return info->m_pEntity;
    }
    return nullptr;
}
} // namespace AgW4nAiF06720

using namespace AgW4nAiF06720;

// @decomp va=0x140f06720 size=79 status=cleaned symbol=AI_GetOwnerOrWorld_140F06720 name=sub_140f06720 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE u8* AI_GetOwnerOrWorld_140F06720(u8* self)
{
    u32 h = *reinterpret_cast<u32*>(self + 0x3C4);
    return ResolveHandle(h) ? ResolveHandle(h) : g_Globals_14D4EC368->world->fallbackEnt;
}
} // namespace ag_u2
