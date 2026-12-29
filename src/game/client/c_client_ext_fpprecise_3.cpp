// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: PlayerViewMode.
// ---------------------------------------------------------------------------

namespace PlayerViewMode
{
struct Player;
struct EntityHandle { unsigned value; FORCEINLINE Player *Get() const; };
struct Player
{
    byte pad[0xa2e];
    bool hidden;
    byte pad1[0x2628-0xa2f];
    int state;
    byte pad2[0x2860-0x262c];
    EntityHandle target;
    byte pad3[0x28c8-0x2864];
    int count;
    byte reserved;
    bool active;
    byte pad4[0x2f58-0x28ce];
    bool watching;
    byte pad5[0x31fc-0x2f59];
    float until;
    bool timed;
};
struct Entry { Player *entity; unsigned serial; byte pad[20]; };
union Handle { unsigned value; struct { u16 index,serial; }; };
struct ConVar { byte pad[0x6c]; int enabled; };
struct Globals { byte pad[0x24]; float time; };
struct Input
{
    struct Table
    {
        void *pad[34];
        bool (*ThirdPerson)(Input*,int);
    } *vt;
};
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern Handle g_Local_14172E9CC;
    extern Input g_Input_1422D0710;
    extern Globals *g_Globals_14171F448;
    extern ConVar *g_Override_142324568;
    Player *GetPlayer_14074CD60(int);
    int ObserverMode_14066D190(Player*);
    Player *ObserverTarget_14066CF20(Player*);
    Player *Spectator_140672090();
    bool Check_14086A090(Player*);
    bool Progress_14086A660(Player*, int, int, float&);
    bool ThirdPerson_14066CE30(Player*);
}
static FORCEINLINE Player *Local()
{
    if (g_Local_14172E9CC.value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[g_Local_14172E9CC.index];
    return entry.serial == g_Local_14172E9CC.serial ? entry.entity : nullptr;
}
FORCEINLINE Player *EntityHandle::Get() const
{
    if (value == ~0u)
        return nullptr;
    Entry &entry = g_Entities_141F33F58[value & 0xffff];
    return entry.serial == value >> 16 ? entry.entity : nullptr;
}

// @decomp va=0x140672250 symbol=PlayerViewMode_140672250 status=cleaned name=PlayerViewMode subsys=client_entities
extern "C" int PlayerViewMode_140672250(Player *self,int slot)
{
    auto viewer = slot < 0 ? nullptr : GetPlayer_14074CD60(slot);
    if (!viewer)
        return 2;
    if (ObserverMode_14066D190(viewer))
    {
        if (ObserverTarget_14066CF20(viewer) != self || ObserverMode_14066D190(viewer) != 5)
            return 2;
    }
    else if (viewer != self)
        return 2;
    auto local = Local();
    if (g_Input_1422D0710.vt->ThirdPerson(&g_Input_1422D0710,slot))
        return 2;
    if (self->timed && self->until > g_Globals_14171F448->time)
        return 2;
    if (local)
    {
        auto spectator = Spectator_140672090();
        if (spectator && local->watching)
        {
            if (spectator != local)
                return 2;
            if (local->target.Get() == local && local->hidden)
                return 2;
        }
        if (local->state != -1 && g_Override_142324568->enabled)
            return 2;
        if (Check_14086A090(local))
        {
            if (local->count > 0 || local->active)
                return 2;
        }
        else
        {
            float progress;
            if (Progress_14086A660(self,0,0,progress) && progress < 0.5f && local->count > 0)
                return 2;
        }
    }
    return ThirdPerson_14066CE30(self) ? 2 : 1;
}
}
