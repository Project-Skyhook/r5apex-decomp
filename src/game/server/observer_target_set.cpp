#include "tier0/platform.h"
// @decomp-ltcg
#include <intrin.h>
#include <stddef.h>

namespace ObserverUpdate
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct GlobalVars { char pad[16]; float time; char gap[0x78 - 20]; Edicts* edicts; };
extern "C" GlobalVars* gpGlobals_14D4EC368;
struct ConVar { char pad[0x68]; float value; };
extern ConVar* g_Delay_1427BA1C8;
struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Player* Resolve() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Player
{
    struct Methods { void* pad[0x2e8/8]; bool (*IsPlayer)(Player*); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0x499 - 0x5a];
    u8 dead;
    char gap3[0x6128 - 0x49a];
    unsigned state;
    char gap4[0x6278 - 0x612c];
    float deathTime;
    int reserved, mode, flags;
    Handle target;
    char gap5[0x62a8 - 0x628c];
    u8 enabled;
    char gap6[0x7224 - 0x62a9];
    float spawnTime;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
    bool IsPlayer() { return methods->IsPlayer(this); }
};
struct Engine
{
    struct Methods
    {
        void* pad[0x1b0/8];
        float (*Replay)(Engine*, int);
        void* gap[(0x2e0 - 0x1b8)/8];
        void (*Check)(Engine*, const char*);
    };
    Methods* methods;
};
extern Engine* g_Engine_14D4EC388;
extern "C" Player* FindMatchingPlayer_140DBD3C0(Player*, bool);
extern "C" void SetTarget_140DBCF50(Player*, Player*);
extern "C" void SetViewTarget_140DD4540(Player*, Player*, bool);

// LTCG drops the unused globals argument at both call sites.
static DECOMP_NOINLINE bool Player_CanObserveTarget_140DBD2B0(Player* self, Player* target, GlobalVars*, bool allow, bool require)
{
    if (!target)
        return false;
    if (target->IsPlayer())
    {
        if (target == self || (!allow && target->mode) || (require && !target->enabled))
            return false;
        if (target->dead && gpGlobals_14D4EC368->time > target->deathTime + g_Delay_1427BA1C8->value)
            return false;
        if (target->spawnTime <= 0)
            return false;
        const int index = self->index == -1 ? 0 : self->index;
        const float delay = g_Engine_14D4EC388->methods->Replay(g_Engine_14D4EC388, index);
        if (delay >= gpGlobals_14D4EC368->time - target->spawnTime)
            return false;
    }
    g_Engine_14D4EC388->methods->Check(g_Engine_14D4EC388, "observer_mode_check_same_team");
    return true;
}
}
using namespace ObserverUpdate;
static_assert(offsetof(Player, target) == 0x6288, "Observer target");
static_assert(offsetof(Player, spawnTime) == 0x7224, "Player spawn time");

static DECOMP_NOINLINE void TargetPost_140DBD0C0(Player* self)
{
    bool old = (self->state & 2) != 0;
    int mode = self->mode;
    bool next = mode == 2 ? FindMatchingPlayer_140DBD3C0(self, false) != nullptr : true;
    if (old != next)
    {
        if (next)
        {
            self->Changed();
            self->state |= 2;
        }
        else
        {
            self->Changed();
            self->state &= ~2;
        }
    }
    if (mode == 5 || mode == 6)
    {
        Player* target = self->target.Resolve();
        bool allow = target && target->IsPlayer() && target->mode == 1;
        if (!Player_CanObserveTarget_140DBD2B0(self, target, gpGlobals_14D4EC368, allow, true))
        {
            SetTarget_140DBCF50(self, nullptr);
            return;
        }
    }
    else if (mode == 2)
        SetTarget_140DBCF50(self, nullptr);
    if (mode == 5)
    {
        Player* target = self->target.Resolve();
        if (target && target->IsPlayer())
            SetViewTarget_140DD4540(self, self->target.Resolve(), true);
        else
            SetViewTarget_140DD4540(self, nullptr, true);
    }
    else if (mode == 2 || mode == 6)
        SetViewTarget_140DD4540(self, nullptr, true);
}

extern "C" void TargetSet_140DBCDD0(Player*, Player*);

// @decomp va=0x140dbceb0 symbol=Entity_TrySetTarget_140DBCEB0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Entity_TrySetTarget_140DBCEB0(Player* self, Player* target, bool force)
{
    if (!force && !Player_CanObserveTarget_140DBD2B0(self, target, gpGlobals_14D4EC368, false, false))
        return false;
    TargetSet_140DBCDD0(self, target);
    TargetPost_140DBD0C0(self);
    return self->target.Resolve() == target;
}
