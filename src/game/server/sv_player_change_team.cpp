// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace PlayerSetTeam
{
struct Edicts
{
    byte pad[0x40];
    short flags[65536];
};

struct GlobalVars
{
    byte pad00[0x78];
    Edicts* pEdicts;
};

struct ScriptArgument
{
    void* value;
    byte pad08[4];
    u16 flags;
    u16 kind;
};

struct BaseEntity
{
    byte pad00[8];
    unsigned handle;
    byte pad0c[0x58 - 12];
    s16 m_iEdict;       // +0x58
    byte pad5a[0x78 - 0x5a];
    const char* type;
    byte pad80[0x238 - 0x80];
    const char* m_pszClass; // +0x238
    byte pad240[0x354];
    s32 m_iTeamNum;     // +0x594
};

extern "C" GlobalVars* g_pGlobals_14D4EC368;
extern "C" void* g_pCallback_141729488;
extern "C" void* g_pScriptVM_14D4EA680;
extern "C" void Error_1408DDB70(const char* fmt, ...);
extern "C" bool SetTeamInternal_140DC88E0(BaseEntity* self, s32 team);
extern "C" void* GetScriptInstance_140B5EB70(BaseEntity* ent);
extern "C" void CallScript_141055BF0(void* vm, void* func, ScriptArgument* args, s32 nArgs, ScriptArgument* ret, void* unused);
struct EntityInfo
{
    BaseEntity* entity;
    unsigned serial;
    byte gap[20];
    const char* name;
    const char* type;
};

extern "C" EntityInfo g_Entries_14241F1A8[];

static DECOMP_NOINLINE void UpdateNames_140D36CF0(void*, BaseEntity* self)
{
    const unsigned handle = self->handle;
    if (handle == ~0u)
        return;
    EntityInfo& entry = g_Entries_14241F1A8[handle & 0xffff];
    if (entry.serial != (handle >> 16) || !entry.entity)
        return;
    const char* type = entry.entity->type;
    entry.type = type && *type ? type : nullptr;
    entry.name = entry.entity->m_pszClass;
}
extern "C" void UpdateTeamState_140DBBAF0(BaseEntity* self);
} // namespace PlayerSetTeam

// @decomp va=0x140dc87f0 size=234 symbol=CPlayer_ChangeTeam_140DC87F0 status=cleaned name=CPlayer::vfunc_123 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool CPlayer_ChangeTeam_140DC87F0(PlayerSetTeam::BaseEntity* self, s32 team)
{
    using namespace PlayerSetTeam;
    if (static_cast<u32>(team) - 1u > 0x7eu)
    {
        Error_1408DDB70("Unsupported team %d for player", team);
        return false;
    }

    bool changed;
    if (team == self->m_iTeamNum)
        changed = true;
    else
        changed = SetTeamInternal_140DC88E0(self, team);

    if (void* cb = g_pCallback_141729488)
    {
        void* obj = GetScriptInstance_140B5EB70(self);
        ScriptArgument arg;
        arg.flags = 0;
        arg.kind = 35; // Script instance
        arg.value = obj;
        CallScript_141055BF0(g_pScriptVM_14D4EA680, cb, &arg, 1, nullptr, nullptr);
    }

    const char* cls = "player";
    if (self->m_pszClass != cls)
    {
        if (self->m_iEdict != -1)
        {
            _InterlockedOr16(&g_pGlobals_14D4EC368->pEdicts->flags[self->m_iEdict], 0x200);
        }
        self->m_pszClass = cls;
    }

    UpdateNames_140D36CF0(nullptr, self);
    UpdateTeamState_140DBBAF0(self);
    return changed;
}
