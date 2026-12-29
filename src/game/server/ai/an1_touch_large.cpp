// Server AI NPC touch.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <xmmintrin.h>

namespace
{
struct Vector { float x, y, z; };
struct Globals
{
    byte pad[0x3c];
    int mode;
};
struct Entity
{
    struct Methods
    {
        void* slots[93];
        bool (*IsPlayer)(Entity*);
        bool (*IsNPC)(Entity*);
        void* pad[428 - 95];
        bool (*IsEnemy)(Entity*, Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags, stateFlags;
    byte pad2[0x450 - 0x238];
    Vector origin;
};
struct Player : Entity
{
    byte pad[0x5f08 - sizeof(Entity)];
    byte* data;
    byte pad2[0x60dc - 0x5f10];
    unsigned buttons;
};
struct NPC : Entity
{
    byte pad[0x5b4 - sizeof(Entity)];
    unsigned aiFlags;
    byte pad2[0x5a38 - 0x5b8];
    unsigned conditions;
    byte pad3[0x5a6c - 0x5a3c];
    int state;
    byte pad4[0x5cd8 - 0x5a70];
    unsigned memory;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" unsigned g_ModeOffset_1423880E0;
extern "C" float g_MinLength_163FEA524;
extern "C" void BaseTouch_140CF8940(NPC*, Entity*);
extern "C" void CalcAbsolutePosition_140D00790(Entity*);
extern "C" void UpdateEnemyMemory_140E94180(NPC*, Entity*, Vector*, int, Entity*);
extern "C" const Vector* GetVelocity_140B38820(Player*);
extern "C" const Vector* GetPosition_140B38600(Entity*);
extern "C" void MoveAway_140EBB540(NPC*, Player*, Vector);
}

// @decomp va=0x140ebb7b0 symbol=NPCTouch_140EBB7B0 status=cleaned name=NPCTouch subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void NPCTouch_140EBB7B0(NPC* npc, Entity* other)
{
    BaseTouch_140CF8940(npc, other);
    if (!other->methods->IsPlayer(other))
        return;
    if (npc->methods->IsEnemy(npc, other))
    {
        if (static_cast<byte>(other->flags >> 11) & 1)
            CalcAbsolutePosition_140D00790(other);
        UpdateEnemyMemory_140E94180(npc, other, &other->origin, 3, other);
        return;
    }
    if (npc->memory & 1)
        return;
    Player* player = other->methods->IsPlayer(other) ? static_cast<Player*>(other) : nullptr;
    if ((static_cast<byte>(npc->aiFlags >> 14) & 1) || npc->state > 3 || (player->stateFlags & 0x8000))
        return;
    if (npc->methods->IsNPC(npc))
    {
        int mode = *reinterpret_cast<int*>(player->data + g_ModeOffset_1423880E0);
        if (mode != 1 && mode != 3 && gpGlobals_14D4EC368->mode == 3)
            return;
    }
    if (!(player->buttons & 0x618))
    {
        const Vector& v = *GetVelocity_140B38820(player);
        if (!(v.x * v.x + v.y * v.y > 2500.0f))
            return;
    }
    npc->conditions |= 0x10000000;
    const Vector& from = *GetPosition_140B38600(player);
    const Vector& to = *GetPosition_140B38600(npc);
    float x = to.x - from.x;
    float y = to.y - from.y;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + 0.0f)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    Vector direction = {scale * x, scale * y, scale * 0.0f};
    MoveAway_140EBB540(npc, player, direction);
}
