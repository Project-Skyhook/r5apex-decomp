// Server AI locked enemy script setter.
namespace EnemyMemory
{
struct Entity;
struct Info { char pad[40]; float lastKnown, lastSeen; };
struct Node { Entity* key; char pad[8]; Info* info; };
struct Tree { char pad[8]; Node* nodes; };
struct Memory { char pad[24]; Tree tree; };
struct NPC { char pad[0x5cd0]; Memory* memory; char pad2[8]; unsigned lockedEnemy; };
struct Globals { char pad[16]; float curtime; };
extern Globals* globals_14D4EC368;
extern unsigned char Find_140F35900(Tree*, Entity* const&);
extern void Error_1408DDB70(const char*, ...);

struct Entity
{
    char pad[8];
    unsigned handle;
    char pad2[0x230 - 12];
    unsigned flags;
    char pad3[0x450 - 0x234];
    float origin[3];
};
extern void CalcAbsolutePosition_140D00790(Entity*);
extern void UpdateEnemyMemory_140E94180(NPC*, Entity*, const float*, int, Entity*);
}
using namespace EnemyMemory;

// @decomp va=0x140ec0f00 symbol=AI_SetLockEnemy_140EC0F00 status=cleaned name=AI_SetLockEnemy subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SetLockEnemy_140EC0F00(NPC* self, Entity* enemy)
{
    if (!enemy)
    {
        Error_1408DDB70("SetLockEnemy: argument is not a valid entity");
        return;
    }

    Memory* mem = self->memory;
    unsigned char i = Find_140F35900(&mem->tree, enemy == (Entity*)1 ? nullptr : enemy);
    if (i == 255 || !mem->tree.nodes[i].info)
    {
        unsigned char dirty = enemy->flags >> 11;
        if (dirty & 1)
            CalcAbsolutePosition_140D00790(enemy);
        UpdateEnemyMemory_140E94180(self, enemy, enemy->origin, 7, nullptr);
    }
    self->lockedEnemy = enemy->handle;
}
