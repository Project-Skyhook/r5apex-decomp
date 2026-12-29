// @decomp-flags /fp:precise
// Server game event dispatch, entity iteration, and temporary flag notification helpers.

#include "tier0/platform.h"

namespace AgW2BWorldEntities
{
struct CBaseEntity
{
    u8 pad00[0x230];
    u8 m_nFlags230;             // +0x230
    u8 pad231[0x268];
    u8 m_bFlag499;              // +0x499
};

struct GameEvent
{
    u8 pad00[0x03];
    u8 m_lo;                    // +0x03
    u8 pad04[0x26];
    u16 m_hi;                   // +0x2a
};

struct CleanupVec
{
    CBaseEntity** m_pMemory;    // +0x00
    u8 pad08[0x10];
    s32 m_Size;                 // +0x18
};

struct TempFlagEnt
{
    void** vftable;             // +0x00
    u8 pad08[0xcef];
    u8 m_bFlag;                 // +0xcf7
};

extern "C"
{
    extern void* g_pEventMgr_141F105C0;
    extern CleanupVec g_CleanupVec_1657894A8;

    s32 StrCmp_140466D30(const char* a, const char* b);
    void* GetAwardTarget_140475760(GameEvent* ev);
    void OnPlayerAward_140E39880(void* target, s32 flag);
    void BuildTempData_140C37840(void* buf);
}

typedef const char* (*FnGetEventName)(void*, u32);
typedef bool (*FnVisitEnt)(void*, CBaseEntity*);
typedef void (*FnVoidPtrPtr)(void*, void*, void*);

// @decomp va=0x140d5fa00 size=88 symbol=CServerGameClients_vfunc_10_140D5FA00 status=cleaned name=CServerGameClients::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void CServerGameClients_vfunc_10_140D5FA00(void* self, void* unused, GameEvent* ev)
{
    if (!ev)
        return;
    u32 id = (static_cast<u32>(ev->m_hi) << 8) | ev->m_lo;
    const char* name = reinterpret_cast<FnGetEventName>(
        (*reinterpret_cast<void***>(&g_pEventMgr_141F105C0))[0x20 / 8])(&g_pEventMgr_141F105C0, id);
    if (StrCmp_140466D30(name, "OnPlayerAward") == 0)
        OnPlayerAward_140E39880(GetAwardTarget_140475760(ev), 0);
}

// @decomp va=0x140c42cd0 size=113 symbol=ForEachActiveEnt_140C42CD0 status=cleaned name=sub_140c42cd0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ForEachActiveEnt_140C42CD0(void** visitor)
{
    s32 count = g_CleanupVec_1657894A8.m_Size;
    CBaseEntity** mem = (count > 0) ? g_CleanupVec_1657894A8.m_pMemory : nullptr;
    for (s32 i = 0; i < count; ++i)
    {
        CBaseEntity* ent = mem[i];
        if ((ent->m_nFlags230 & 1) == 0 && !ent->m_bFlag499)
        {
            if (!reinterpret_cast<FnVisitEnt>(reinterpret_cast<void***>(visitor)[0][0])(visitor, ent))
                break;
            count = g_CleanupVec_1657894A8.m_Size;
        }
    }
}

// @decomp va=0x140cc5810 size=126 symbol=NotifyWithTempFlag_140CC5810 status=cleaned name=sub_140cc5810 subsys=server_and_world
extern "C" DECOMP_NOINLINE void NotifyWithTempFlag_140CC5810(TempFlagEnt* self, void* arg2, bool invert)
{
    u8 buf[0x80];
    BuildTempData_140C37840(buf);
    u8 oldFlag = self->m_bFlag;
    self->m_bFlag = oldFlag ? (!invert ? 1 : 0) : 0;
    reinterpret_cast<FnVoidPtrPtr>(self->vftable[0x8e0 / 8])(self, buf, arg2);
    self->m_bFlag = oldFlag;
}

} // namespace AgW2BWorldEntities
