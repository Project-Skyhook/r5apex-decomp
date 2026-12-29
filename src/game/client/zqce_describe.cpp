// @decomp-ltcg
// Formats a human-readable entity description with class, weapon/player/NPC name, and origin.
#include "vscript/script_instance.h"

namespace
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* reserved[8];
        Vector* (*Origin)(Entity*);
        void* pad[(0x4b8-0x48)/8];
        bool (*IsPlayer)(Entity*);
        void* pad2[(0x550-0x4c0)/8];
        Entity* (*AsPlayer)(Entity*);
        void* pad3[(0x598-0x558)/8];
        bool (*IsNpc)(Entity*);
        void* pad4[(0x5f0-0x5a0)/8];
        bool (*IsWeapon)(Entity*);
        void* pad5[2];
        Entity* (*AsWeapon)(Entity*);
    }* methods;
    byte reserved[0x30];
    int index;
    byte pad[0x16c0-0x3c];
    char weapon[0x1a34-0x16c0];
    int npcType;
};
struct NpcName { char name[0x1ac8]; };
extern "C" NpcName* g_NpcNames_16570C5C0;
extern "C" const char g_Empty_141324120[];
extern "C" void* g_PlayerNames_14D414740;
extern "C" SQTypeTag g_EntityTag_141F30CF0;
extern "C" const char* ClassName_1407DC230(Entity*);
extern "C" const char* LookupPlayerName(void*, int);
// The player name lookup uses the shared table and receives the index in EDX.
static DECOMP_NOINLINE const char* PlayerName_14068DB80(void*, int index)
{
    return LookupPlayerName(g_PlayerNames_14D414740, index);
}
extern "C" void Format_14047CBE0(char*, u64, const char*, ...);
}

// @decomp va=0x1408d5130 symbol=DescribeEntity_1408D5130 status=cleaned name=DescribeEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void DescribeEntity_1408D5130(Value* value, char* out, u64 size)
{
    if (!size)
        return;
    *out = 0;
    Entity* entity = value ? static_cast<Entity*>(SQ_CheckInstance_141056980(reinterpret_cast<VM*>(value), value, &g_EntityTag_141F30CF0)) : nullptr;
    if (!entity)
    {
        Format_14047CBE0(out, size, "NULL");
        return;
    }
    const Vector& pos = *entity->methods->Origin(entity);
    if (entity->methods->IsWeapon(entity))
    {
        Entity* weapon = entity->methods->AsWeapon(entity);
        Format_14047CBE0(out, size, "%s (weapon \"%s\" at <%g %g %g>)", ClassName_1407DC230(weapon), weapon->weapon, pos.x, pos.y, pos.z);
    }
    else if (entity->methods->IsPlayer(entity))
    {
        Entity* player = entity->methods->AsPlayer(entity);
        const char* name = g_PlayerNames_14D414740 ? PlayerName_14068DB80(g_PlayerNames_14D414740, player->index) : g_Empty_141324120;
        Format_14047CBE0(out, size, "%s (player \"%s\" at <%g %g %g>)", ClassName_1407DC230(player), name, pos.x, pos.y, pos.z);
    }
    else if (entity->methods->IsNpc(entity))
    {
        Entity* npc = entity->methods->IsNpc(entity) ? entity : nullptr;
        Format_14047CBE0(out, size, "%s (NPC \"%s\" at <%g %g %g>)", ClassName_1407DC230(npc), g_NpcNames_16570C5C0[npc->npcType].name, pos.x, pos.y, pos.z);
    }
    else
        Format_14047CBE0(out, size, "%s at <%g %g %g>", ClassName_1407DC230(entity), pos.x, pos.y, pos.z);
}




