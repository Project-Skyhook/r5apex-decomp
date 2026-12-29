// Server AI respond to damage.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <float.h>

namespace
{
struct Vector { float x, y, z; };
struct NPC;
struct Globals
{
    byte pad[16];
    float curtime;
};
struct Motor
{
    void* methods;
    NPC* owner;
    byte pad[0x9c - 16];
    float idealYaw;
};
struct Memory
{
    byte pad[0x2c];
    float lastSeen;
};
struct Node
{
    void* links;
    NPC* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
};
struct NPC
{
    struct Methods
    {
        void* pad[127];
        NPC* (*GetEnemy)(NPC*);
        void* pad2[168 - 128];
        Vector* (*WorldSpaceCenter)(NPC*, Vector*);
        void* pad3[433 - 169];
        float (*CalcIdealYaw)(NPC*, const Vector*);
    }* methods;
    byte pad[0x164c - 8];
    Vector attackDir;
    byte pad2[0x5a34 - 0x1658];
    unsigned conditions;
    byte pad3[0x5c48 - 0x5a38];
    Motor* motor;
    byte pad4[0x5cd0 - 0x5c50];
    Enemies* enemies;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" byte Find_140F35900(void*, NPC**);
extern "C" Vector* GetEnemyLKP_140EA46A0(NPC*);
extern "C" Vector* LastKnownPosition_140F03070(Enemies*, NPC*);

__forceinline Memory* FindUnknown(Enemies* enemies, bool retry)
{
    NPC* key = nullptr;
    byte index = Find_140F35900(&enemies->compare, &key);
    if (retry && index == 255)
    {
        key = nullptr;
        index = Find_140F35900(&enemies->compare, &key);
    }
    return index != 255 ? enemies->nodes[index].value : nullptr;
}

__forceinline float LastSeen(Enemies* enemies)
{
    Memory* memory = FindUnknown(enemies, true);
    return memory ? memory->lastSeen : -FLT_MAX;
}
}

// @decomp va=0x140e93330 symbol=RespondToDamage_140E93330 status=cleaned name=RespondToDamage subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool RespondToDamage_140E93330(NPC* npc)
{
    if ((static_cast<byte>(npc->conditions >> 15) & 1) || (static_cast<byte>(npc->conditions >> 16) & 1) ||
        (!npc->methods->GetEnemy(npc) && gpGlobals_14D4EC368->curtime - LastSeen(npc->enemies) < 3.0f))
    {
        Vector target;
        if (npc->methods->GetEnemy(npc))
        {
            const Vector& pos = *GetEnemyLKP_140EA46A0(npc);
            target.x = pos.x;
            target.y = pos.y;
            target.z = pos.z;
        }
        else if (FindUnknown(npc->enemies, false))
        {
            const Vector& pos = *LastKnownPosition_140F03070(npc->enemies, reinterpret_cast<NPC*>(1));
            target.x = pos.x;
            target.y = pos.y;
            target.z = pos.z;
        }
        else if (npc->attackDir.x * npc->attackDir.x + npc->attackDir.y * npc->attackDir.y > 0.0f)
        {
            Vector center;
            const Vector& pos = *npc->methods->WorldSpaceCenter(npc, &center);
            target.x = pos.x - npc->attackDir.x * 128.0f;
            target.y = pos.y - npc->attackDir.y * 128.0f;
            target.z = pos.z - npc->attackDir.z * 128.0f;
        }
        else
            return true;
        Motor* motor = npc->motor;
        motor->idealYaw = motor->owner->methods->CalcIdealYaw(motor->owner, &target);
        return true;
    }
    return false;
}
