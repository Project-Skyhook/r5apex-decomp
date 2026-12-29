// Server AI select ideal state.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace
{
enum NPCState
{
    INVALID = -1, IDLE = 1, ALERT, COMBAT, GRAPPLED, FALLING, SCRIPT, DEAD
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x18b8];
    float alertTime;
    byte pad2[0x1e10 - 0x18bc];
};
struct NPC;
struct Motor
{
    void* methods;
    NPC* owner;
    byte pad[0x9c - 16];
    float idealYaw;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[433 - 128];
        float (*CalcIdealYaw)(NPC*, const void*);
    }* methods;
    byte pad[0x499 - 8];
    byte lifeState;
    byte pad2[0xdc0 - 0x49a];
    bool scripted;
    byte pad3[0x17fc - 0xdc1];
    int scriptState;
    byte pad4[0x5994 - 0x1800];
    int taskStatus;
    byte pad5[0x5a34 - 0x5998];
    unsigned conditions[2];
    byte pad6[0x5a6c - 0x5a3c];
    NPCState state;
    byte pad7[0x5a84 - 0x5a70];
    NPCState idealState;
    byte pad8[0x5b40 - 0x5a88];
    int settings;
    byte pad9[0x5c48 - 0x5b44];
    Motor* motor;
    byte pad10[0x5d0c - 0x5c50];
    float alertEventTime;
    byte pad11[0x65fc - 0x5d10];
    bool falling;
    bool grappled;
};
extern "C" Settings* g_Settings_165E4B850;
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" bool RespondToDamage_140E93330(NPC*);
extern "C" void* GetBestSound_140E898A0(NPC*);
extern "C" const void* SoundReactOrigin_140E06830(void*);
extern "C" void ExitSequence_140B468C0(NPC*);

__forceinline NPCState SelectIdleIdealState(NPC* npc)
{
    if (!(npc->conditions[0] & 0x40000040))
    {
        if (RespondToDamage_140E93330(npc) || (npc->conditions[1] & 0x3a00000))
            return ALERT;
        return INVALID;
    }
    return COMBAT;
}

__forceinline NPCState SelectAlertIdealState(NPC* npc)
{
    if ((npc->conditions[0] & 0x40000040) || npc->methods->GetEnemy(npc))
        return COMBAT;
    if (RespondToDamage_140E93330(npc))
        return ALERT;
    if (static_cast<byte>(npc->conditions[1] >> 23) & 1)
    {
        void* sound = GetBestSound_140E898A0(npc);
        if (sound)
        {
            Motor* motor = npc->motor;
            const void* origin = SoundReactOrigin_140E06830(sound);
            motor->idealYaw = motor->owner->methods->CalcIdealYaw(motor->owner, origin);
        }
        return ALERT;
    }
    if (npc->alertEventTime > 0.0f &&
        gpGlobals_14D4EC368->curtime - npc->alertEventTime > g_Settings_165E4B850[npc->settings].alertTime)
        return IDLE;
    return INVALID;
}
}

// @decomp va=0x140e93560 symbol=SelectIdealState_140E93560 status=cleaned name=SelectIdealState subsys=ai_and_nav
extern "C" DECOMP_NOINLINE NPCState SelectIdealState_140E93560(NPC* npc)
{
    if (npc->grappled)
        return GRAPPLED;
    if (npc->falling)
        return FALLING;

    switch (npc->state)
    {
    case IDLE:
    {
        NPCState next = SelectIdleIdealState(npc);
        if (next != INVALID)
        {
            npc->alertEventTime = gpGlobals_14D4EC368->curtime;
            return next;
        }
        break;
    }
    case ALERT:
    {
        NPCState next = SelectAlertIdealState(npc);
        if (next != INVALID)
        {
            if (next != IDLE)
                npc->alertEventTime = gpGlobals_14D4EC368->curtime;
            return next;
        }
        break;
    }
    case COMBAT:
        if (!npc->methods->GetEnemy(npc))
            return ALERT;
        break;
    case FALLING:
        return ALERT;
    case SCRIPT:
        if (npc->taskStatus == 4 || (npc->conditions[0] & 0x18000))
        {
            if (npc->lifeState == 1)
            {
                if (npc->idealState != DEAD)
                    npc->idealState = DEAD;
            }
            else if (npc->scripted && !npc->scriptState)
                ExitSequence_140B468C0(npc);
        }
        if (npc->idealState == IDLE)
        {
            npc->state = IDLE;
            NPCState next = SelectIdealState_140E93560(npc);
            npc->state = SCRIPT;
            if (next != INVALID)
                return next;
        }
        break;
    case DEAD:
        return DEAD;
    }
    return npc->idealState;
}
