#include "vscript/script_instance.h"

namespace
{
struct CPlayerEdictList
{
    u8 pad_00[0x3C040];
    u8* m_pPlayers[128];
};

struct CGlobalVars
{
    u8 pad_00[0x34];
    s32 m_nMaxClients;
    u8 pad_38[0x40];
    CPlayerEdictList* m_pEdictList;
};

extern "C" CGlobalVars* g_pGlobals_14D4EC368;
extern "C" u32 g_nPlayerClassOff_1423880E0;
extern "C" void SQ_NewArray_141062040(ScriptBinding::VM*, s32);
extern "C" ScriptBinding::Value* GetScriptInstance_140B5EB70(u8*);
extern "C" void SQ_PushObject_141065150(ScriptBinding::VM*, ScriptBinding::Value*);
extern "C" void sq_arrayappend_1410621F0(ScriptBinding::VM*, s32);

static FORCEINLINE u8* PlayerByIndex(CGlobalVars* g, s32 maxClients, s32 idx)
{
    if (idx <= 0 || idx > maxClients)
        return nullptr;
    s16 s = static_cast<s16>(idx);
    if (s == -1)
        return nullptr;
    return g->m_pEdictList->m_pPlayers[s];
}

static FORCEINLINE bool MatchTeam(u32 team, u32 playerTeam)
{
    if (team == 0xFFFFFFFFu)
        return true;
    return team == 0xFFFFFFFEu ? playerTeam != 1 : team == playerTeam;
}

static FORCEINLINE bool IsPilotClass(u8* p)
{
    u32 cls = *reinterpret_cast<u32*>(g_nPlayerClassOff_1423880E0 + *reinterpret_cast<u8**>(p + 0x5F08));
    // Only class indices 0, 2 and 4 are eligible.
    if (cls & ~6u)
        return false;
    return cls != 6;
}

static FORCEINLINE void AppendEntity(ScriptBinding::VM* vm, u8* entity)
{
    if (ScriptBinding::Value* inst = GetScriptInstance_140B5EB70(entity))
    {
        alignas(16) ScriptBinding::Value copy = *inst;
        SQ_PushObject_141065150(vm, &copy);
        sq_arrayappend_1410621F0(vm, -2);
    }
}

template<bool pilotsOnly>
static FORCEINLINE s32 TeamPlayers(ScriptBinding::VM* vm)
{
    // The script signature requires a numeric team argument.
    s32 team;
    ScriptBinding::Value* arg = &vm->args[1];
    u32 ty = arg->type;
    if (ty & 0x04000000u)
    {
        if (ty == 0x5000004u)
            team = static_cast<s32>(arg->number);
        else
            team = arg->integer;
    }
    SQ_NewArray_141062040(vm, 0);
    for (s32 i = 1; i <= g_pGlobals_14D4EC368->m_nMaxClients; ++i)
    {
        u8* p = PlayerByIndex(g_pGlobals_14D4EC368, g_pGlobals_14D4EC368->m_nMaxClients, i);
        if (p && *reinterpret_cast<s32*>(p + 0x6300) != 2
            && MatchTeam(team, *reinterpret_cast<s32*>(p + 0x594)) && p[0x6E39] != 0
            && IsPilotClass(p) && (!pilotsOnly || p[0x499] == 0))
            AppendEntity(vm, p);
    }
    return ScriptBinding::Finish(vm, 1);
}
}

// @decomp va=0x140c7f310 size=346 symbol=SQ_GetPlayerArrayOfTeamAlive_140C7F310 status=cleaned name=SQ_GetPlayerArrayOfTeamAlive_140C7F310 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetPlayerArrayOfTeamAlive_140C7F310(ScriptBinding::VM* vm)
{
    return TeamPlayers<false>(vm);
}

// @decomp va=0x140c7f6f0 size=359 symbol=SQ_GetPlayerArrayPilotsOfTeamAlive_140C7F6F0 status=cleaned name=SQ_GetPlayerArrayPilotsOfTeamAlive_140C7F6F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE s32 SQ_GetPlayerArrayPilotsOfTeamAlive_140C7F6F0(ScriptBinding::VM* vm)
{
    return TeamPlayers<true>(vm);
}
