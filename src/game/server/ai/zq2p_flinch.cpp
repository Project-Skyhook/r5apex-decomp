// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ChangeList
{
    byte pad[0x40];
    short flags[65536];
};
struct Globals
{
    byte pad[16];
    float curtime;
    byte pad2[0x78 - 20];
    ChangeList* changes;
};
struct Settings
{
    byte pad[0x18d8];
    float lightDelay, heavyDelay;
    byte pad2[0x19a8 - 0x18e0];
    float blockPeriod;
    int maxBlocks;
    byte pad3[0x1e10 - 0x19b0];
};
struct Entry
{
    void* entity;
    unsigned serial;
    byte pad[36];
};
struct Vector { float x, y, z; };
struct Navigator
{
    byte pad[0x18];
    unsigned mode;
    byte pad2[0x40 - 0x1c];
    struct Path
    {
        byte pad[0xf8];
        int type;
    }* path;
};
struct Layer
{
    int cycle;
    byte pad[44];
};
struct NPC
{
    struct Methods
    {
        void* pad[70];
        bool (*IsNPC)(NPC*);
        void* pad2[218 - 71];
        bool (*Busy)(NPC*, bool);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad2[0x230 - 0x5a];
    unsigned flags;
    byte pad3[0x460 - 0x234];
    float yaw;
    byte pad4[0xd04 - 0x464];
    unsigned activity;
    byte pad5[0xdc0 - 0xd08];
    bool scripted;
    byte pad6[0x1218 - 0xdc1];
    Layer layers[8];
    byte pad7[0x164c - 0x1398];
    Vector attackDir;
    byte pad8[0x5980 - 0x1658];
    int* schedule;
    byte pad9[0x5a34 - 0x5988];
    unsigned conditions;
    byte pad10[0x5a42 - 0x5a38];
    byte ignored;
    byte pad11[0x5a4e - 0x5a43];
    bool interruptible;
    byte pad12[0x5b40 - 0x5a4f];
    int settings;
    byte pad13[0x5bfc - 0x5b44];
    unsigned capabilities;
    byte pad14[0x5c28 - 0x5c00];
    Navigator* navigator;
    byte pad15[0x5cf4 - 0x5c30];
    float lastLightPainTime, lastHeavyPainTime;
    byte pad16[0x5d7c - 0x5cfc];
    unsigned script;
    byte pad17[0x63f6 - 0x5d80];
    bool allowBlockBullets, blockingBullets;
    byte pad18[0x65cc - 0x63f8];
    float blockPeriodStart;
    int blockBulletCount;
};
struct ConVar
{
    byte pad[0x6c];
    int enabled;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" Entry g_Entities_14241F1A8[];
extern "C" ConVar* g_ResetCycle_1423A56B8;
extern "C" void CalcAbsolutePosition_140D00790(NPC*);
extern "C" void SinCos_1403184D0(float, float*, float*);
extern "C" bool CAI_CanFlyerMove_AT(NPC*);
extern "C" int FindGesture_140CCEBD0(NPC*, int);
extern "C" int AddGesture_140CCE310(NPC*, int, bool, int);
extern "C" void ResetLayer_140B43930(NPC*, int, float);
extern "C" bool IgnorePain_140ECAF40(NPC*);
extern "C" bool AI_TryStartActivity_140ECB460(NPC*);
extern "C" void StartActivityOverlay(NPC*, bool);

DECOMP_NOINLINE bool AI_CanEnterState_140ED66E0(NPC* npc)
{
    if (!npc->interruptible)
        return false;
    Navigator* nav = npc->navigator;
    if (nav->path->type && nav->mode - 5 <= 2)
        return false;
    if (npc->scripted && npc->script != ~0u)
    {
        Entry& entry = g_Entities_14241F1A8[npc->script & 65535];
        if (entry.serial == npc->script >> 16 && entry.entity)
            return false;
    }
    return true;
}

}

static DECOMP_NOINLINE int RestartGesture_140CCEC50(NPC* npc, int activity, float, float, int priority)
{
    int index = FindGesture_140CCEBD0(npc, activity);
    if (index == -1)
        return AddGesture_140CCE310(npc, activity, true, priority);
    if (g_ResetCycle_1423A56B8->enabled)
        npc->methods->IsNPC(npc);
    ResetLayer_140B43930(npc, index, 0.0f);
    if (npc->index != -1)
        _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
    npc->layers[index].cycle = 0;
    return index;
}

// @decomp va=0x140e90820 symbol=CheckFlinch_140E90820 status=cleaned name=CheckFlinch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void CheckFlinch_140E90820(NPC* npc)
{
    if ((static_cast<byte>(npc->conditions >> 16) & 1) &&
        gpGlobals_14D4EC368->curtime - npc->lastHeavyPainTime >= g_Settings_165E4B850[npc->settings].heavyDelay)
    {
        if (!(npc->ignored & 1) && gpGlobals_14D4EC368->curtime - npc->lastLightPainTime >= g_Settings_165E4B850[npc->settings].lightDelay)
            StartActivityOverlay(npc, true);
        return;
    }
    if (!(static_cast<byte>(npc->conditions >> 15) & 1) ||
        !(gpGlobals_14D4EC368->curtime - npc->lastLightPainTime >= g_Settings_165E4B850[npc->settings].lightDelay))
        return;
    if ((npc->capabilities & 0xc00) || !AI_CanEnterState_140ED66E0(npc) || (npc->schedule && *npc->schedule == 26))
        goto flinch;
    if (npc->allowBlockBullets && g_Settings_165E4B850[npc->settings].maxBlocks > 0 && !npc->methods->Busy(npc, false))
    {
        Settings& settings = g_Settings_165E4B850[npc->settings];
        if (gpGlobals_14D4EC368->curtime - npc->blockPeriodStart > settings.blockPeriod)
        {
            npc->blockPeriodStart = 0;
            npc->blockBulletCount = 0;
        }
        if (static_cast<byte>(npc->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(npc);
        Vector forward;
        forward.z = 0;
        SinCos_1403184D0(npc->yaw * 0.01745329238474369f, &forward.y, &forward.x);
        const Vector& dir = npc->attackDir;
        if (!(forward.x * dir.x + forward.y * dir.y + forward.z * dir.z < 0.0f))
        {
            if (npc->blockingBullets)
                return;
            if (npc->blockBulletCount <= settings.maxBlocks && (npc->activity - 1 <= 4 || CAI_CanFlyerMove_AT(npc)))
            {
                RestartGesture_140CCEC50(npc, 213, 0, 0, 10);
                if (!npc->blockBulletCount)
                    npc->blockPeriodStart = gpGlobals_14D4EC368->curtime;
                ++npc->blockBulletCount;
                return;
            }
        }
    }
    if (!IgnorePain_140ECAF40(npc) && !AI_TryStartActivity_140ECB460(npc))
    {
flinch:
        StartActivityOverlay(npc, false);
    }
}

extern "C" __declspec(dllexport) int KeepRestartGesture(NPC* npc, int activity, int priority)
{
    return RestartGesture_140CCEC50(npc, activity, 0, 0, priority);
}
