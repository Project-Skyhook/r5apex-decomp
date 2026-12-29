// Server AI should react, default mode, head yaw, and related helpers.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <math.h>

namespace
{
struct Vector
{
    float x, y, z;
};
struct Random
{
    struct Methods
    {
        void* slots[3];
        int (*RandomInt)(Random*, int, int);
    }* methods;
};
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Settings
{
    byte pad[0x18f4];
    float reactInterval;
    byte pad2[0x19e0 - 0x18f8];
    bool customEyeOffset;
    byte pad3[0x1a4d - 0x19e1];
    bool crouchActivity;
    byte pad4[0x1a7c - 0x1a4e];
    Vector eyeOffset;
    byte pad5[0x1e10 - 0x1a88];
};
struct NPC
{
    struct Methods
    {
        void* slots[310];
        Vector* (*Angles)(NPC*, Vector*);
    }* methods;
    byte pad[0xb44 - 8];
    float scale;
    byte pad2[0x5b40 - 0xb48];
    int settings;
    byte pad3[0x5c6c - 0x5b44];
    Vector eyeOffset;
    byte pad4[0x5c98 - 0x5c78];
    volatile float headYaw;
    float headPitch;
    byte pad5[0x5f18 - 0x5ca0];
    float lastReactTime;
    byte pad6[0x63fd - 0x5f1c];
    bool crouching;
    byte pad7[0x6608 - 0x63fe];
    Random random;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" Settings* g_Settings_165E4B850;
extern "C" void AngleVectors_14042C150(const Vector*, Vector*);

__forceinline float CalcHeadYaw(NPC* npc, Vector& angles)
{
    Vector* body = npc->methods->Angles(npc, &angles);
    float yaw = (npc->headYaw + body->y) / 360.0f;
    return (yaw - floorf(yaw)) * 360.0f;
}
}

// @decomp va=0x140e89220 symbol=ShouldReact_140E89220 status=cleaned name=ShouldReact subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool ShouldReact_140E89220(NPC* npc, int chance)
{
    return chance && gpGlobals_14D4EC368->curtime > g_Settings_165E4B850[npc->settings].reactInterval + npc->lastReactTime
        && npc->random.methods->RandomInt(&npc->random, 0, 100) < chance;
}

// @decomp va=0x140e89520 symbol=DefaultMode_140E89520 status=cleaned name=DefaultMode subsys=ai_and_nav
extern "C" DECOMP_NOINLINE int DefaultMode_140E89520(NPC*, void*, int mode)
{
    return mode != -1 ? mode : 2;
}

// @decomp va=0x140e89e10 symbol=HeadYaw_140E89E10 status=cleaned name=HeadYaw subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float HeadYaw_140E89E10(NPC* npc)
{
    Vector angles;
    return CalcHeadYaw(npc, angles);
}

// @decomp va=0x140e89ed0 symbol=HeadDirection_140E89ED0 status=cleaned name=HeadDirection subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* HeadDirection_140E89ED0(NPC* npc, Vector* out)
{
    Vector angles;
    float yaw = CalcHeadYaw(npc, angles);
    angles.x = npc->headPitch;
    angles.y = yaw;
    angles.z = 0.0f;
    AngleVectors_14042C150(&angles, out);
    return out;
}
