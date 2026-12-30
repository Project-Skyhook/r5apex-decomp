// @decomp-flags /d2SSAOptimizer-
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "mathlib/vector.h"
#include <xmmintrin.h>

namespace
{
struct Memory
{
    int handle;
    Vector lastKnown;
};
struct Node
{
    void* links;
    void* key;
    Memory* value;
};
struct Enemies
{
    byte pad[0x18];
    void* compare;
    Node* nodes;
};
struct Entity
{
    struct Methods
    {
        void* slots[168];
        Vector* (*WorldSpaceCenter)(Entity*, Vector*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x338 - 0x234];
    Vector mins, maxs;
    byte pad3[0x450 - 0x350];
    Vector origin;
    byte pad4[0x5cd0 - 0x45c];
    Enemies* enemies;
};
extern "C" byte AI_FindContact_140F35900(void*, void**);
extern "C" void UpdateAbsPosition_140D00790(Entity*);
}

// @decomp va=0x140e93e20 symbol=EnemyDistance_140E93E20 status=cleaned name=EnemyDistance subsys=ai_and_nav
extern "C" DECOMP_NOINLINE float EnemyDistance_140E93E20(Entity* npc, Entity* enemy)
{
    Vector centers[2];
    Vector* from = npc->methods->WorldSpaceCenter(npc, centers);
    Vector* to = enemy->methods->WorldSpaceCenter(enemy, centers + 1);
    Vector displacement = { to->x - from->x, to->y - from->y, to->z - from->z };
    float y = displacement.y;
    float x = displacement.x;
    float z = displacement.z;

    void* key = enemy == reinterpret_cast<void*>(1) ? nullptr : enemy;
    Enemies* enemies = npc->enemies;
    byte index = AI_FindContact_140F35900(&enemies->compare, &key);
    Memory* memory = index == 0xff ? nullptr : enemies->nodes[index].value;
    if (memory)
    {
        if (static_cast<byte>(enemy->flags >> 11) & 1)
            UpdateAbsPosition_140D00790(enemy);
        y = y - enemy->origin.y + memory->lastKnown.y;
        z = z - enemy->origin.z + memory->lastKnown.z;
        x = x - enemy->origin.x + memory->lastKnown.x;
    }
    float otherHeight = enemy->maxs.z - enemy->mins.z;
    float height = (otherHeight + (npc->maxs.z - npc->mins.z)) * 0.5f;
    if (z > height)
        z -= height;
    else if (z < -height)
        z += height;
    else
        z = 0;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z)));
}
