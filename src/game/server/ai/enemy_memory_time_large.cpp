// Server AI enemy memory time-since-seen and time-since-known script helpers.
#include <float.h>

namespace EnemyMemory
{
struct Entity;
struct Info { char pad[40]; float lastKnown, lastSeen; };
struct Node { Entity* key; char pad[8]; Info* info; };
struct Tree { char pad[8]; Node* nodes; };
struct Memory { char pad[24]; Tree tree; };
struct NPC { char pad[0x5cd0]; Memory* memory; };
struct Globals { char pad[16]; float curtime; };
extern Globals* globals_14D4EC368;
extern unsigned char Find_140F35900(Tree*, Entity* const&);
extern void Error_1408DDB70(const char*, ...);

static __forceinline float TimeSince(NPC* self, Entity* entity, bool seen)
{
    if (!entity)
    {
        Error_1408DDB70(seen ? "TimeSinceSeen: parameter is not an entity" : "TimeSinceKnown: parameter is not an entity");
        return 31536000.0f;
    }

    Memory* mem = self->memory;
    Entity* key = entity == (Entity*)1 ? nullptr : entity;
    unsigned char i = Find_140F35900(&mem->tree, key);
    if (i == 255 || !mem->tree.nodes[i].info)
        return 31536000.0f;

    key = (Entity*)((__int64)entity == 1 ? 0 : (__int64)entity);
    i = Find_140F35900(&mem->tree, key);
    if (i == 255)
    {
        key = nullptr;
        i = Find_140F35900(&mem->tree, key);
    }

    Info* info = i == 255 ? nullptr : mem->tree.nodes[i].info;
    float time = info ? (seen ? info->lastSeen : info->lastKnown) : -FLT_MAX;
    return globals_14D4EC368->curtime - time;
}
}
using namespace EnemyMemory;

// @decomp va=0x140ebf820 symbol=AI_TimeSinceSeen_140EBF820 status=cleaned name=AI_TimeSinceSeen subsys=ai_and_nav
extern "C" __declspec(noinline) float AI_TimeSinceSeen_140EBF820(NPC* self, Entity* entity)
{
    return TimeSince(self, entity, true);
}

// @decomp va=0x140ebf920 symbol=AI_TimeSinceKnown_140EBF920 status=cleaned name=AI_TimeSinceKnown subsys=ai_and_nav
extern "C" __declspec(noinline) float AI_TimeSinceKnown_140EBF920(NPC* self, Entity* entity)
{
    return TimeSince(self, entity, false);
}
