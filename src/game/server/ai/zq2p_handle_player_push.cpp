// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" const double g_PushThreshold_1415BB6A0;
struct ChangeList
{
    byte pad[0x40];
    short flags[1];
};
struct Globals
{
    byte pad[0x10];
    float curtime;
    byte pad2[0x78 - 0x14];
    ChangeList* changes;
};
extern "C" Globals* gpGlobals_14D4EC368;

extern "C" const float g_MinLength_163FEA524;
struct Vector
{
    float x, y, z;

    float LengthSqr() const { return x*x + y*y + z*z; }
    float Normalize(float minLength)
    {
        float len = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(LengthSqr())));
        float inv = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(len), _mm_set_ss(minLength)));
        x = inv * x;
        y = inv * y;
        z = inv * z;
        return len;
    }
};
struct Player
{
    byte pad[0x230];
    unsigned flags;
    byte pad2[0x3dc - 0x234];
    Vector velocity;
    byte pad3[0x6d24 - 0x3e8];
    bool sprinting;
};
struct Path { byte pad[0xf8]; int goal; };
struct Navigator
{
    byte pad[0x40];
    Path* path;
    byte pad2[0x7c - 0x48];
    int status;
};
struct Motor { byte pad[0x8c]; Vector push; };
struct NPC
{
    byte pad[0x58];
    short index;
    byte pad2[0xdc0 - 0x5a];
    bool stationary;
    byte pad3[0x5c28 - 0xdc1];
    Navigator* navigator;
    byte pad4[0x5c48 - 0x5c30];
    Motor* motor;
    byte pad5[0x64a8 - 0x5c50];
    unsigned flags;
};
extern "C" void CalcAbsoluteVelocity_140D00F10(Player*);
extern "C" void Wake_140B49C90(NPC*);
}

// @decomp va=0x140ebb540 symbol=HandlePlayerPush_140EBB540 status=cleaned name=HandlePlayerPush subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void HandlePlayerPush_140EBB540(NPC* npc, Player* player, Vector& push)
{
    if (static_cast<byte>(player->flags >> 12) & 1)
        CalcAbsoluteVelocity_140D00F10(player);
    Vector velocity = player->velocity;
    float minLength = g_MinLength_163FEA524;
    velocity.Normalize(minLength);
    if (velocity.x*velocity.x + velocity.y*velocity.y > 0.0f)
    {
        float cross = velocity.x*push.y - velocity.y*push.x;
        if (cross > g_PushThreshold_1415BB6A0)
        {
            push.x = -velocity.y;
            push.y = velocity.x;
        }
        else if (cross < -0.001)
        {
            push.x = velocity.y;
            push.y = -velocity.x;
        }
    }

    float strength = 5.0f;
    if (player->sprinting || (npc->navigator->path->goal && !npc->navigator->status && !npc->stationary))
        strength = 7.5f;
    Motor* motor = npc->motor;
    Vector result = {strength*push.x + motor->push.x, strength*push.y + motor->push.y, strength*push.z + motor->push.z};
    if (result.LengthSqr() > 64.0f)
    {
        result.Normalize(minLength);
        result.x *= 8.0f;
        result.y *= 8.0f;
        result.z *= 8.0f;
    }
    motor->push.x = result.x;
    motor->push.y = result.y;
    motor->push.z = result.z;
    unsigned flags = npc->flags | 8;
    if (npc->flags != flags)
    {
        if (npc->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->changes->flags[npc->index], 0x200);
        npc->flags = flags;
    }
    Wake_140B49C90(npc);
}

