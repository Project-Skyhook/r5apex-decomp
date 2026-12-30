// @decomp-ltcg
// Server entity description formatter with class, weapon/player/NPC name, and world origin.
#include "vscript/script_instance.h"
#include <intrin.h>

namespace ServerDescribeEntity
{
static FORCEINLINE const char* WeaponNameAddress(const char* p)
{
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(p), 0, &address);
    return reinterpret_cast<const char*>(address);
}

using namespace ScriptBinding;
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* pad0[0x230 / 8];
        bool (*IsNpc)(Entity*);
        void* pad1[(0x250 - 0x238) / 8];
        Entity* (*AsWeapon)(Entity*);
        void* pad2[(0x2e8 - 0x258) / 8];
        bool (*IsPlayer)(Entity*);
        void* pad3[(0x3c0 - 0x2f0) / 8];
        bool (*IsWeapon)(Entity*);
    }* methods;
    u8 pad08[0x230 - 8];
    u32 eflags;
    u8 pad234[0x450 - 0x234];
    Vector absOrigin;
    u8 pad45c[0x15b0 - 0x45c];
    char weaponName[0x5960 - 0x15b0];
    char playerName[0x5b40 - 0x5960];
    int npcType;
};
struct NpcInfo { char name[0x1e10]; };
extern "C" NpcInfo* g_NpcNames_165E4B850;
extern "C" SQTypeTag g_EntityTag_1423A29D0;
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" const char* ClassName_140B61E30(Entity*);
extern "C" void Format_14047CBE0(char*, u64, const char*, ...);

static FORCEINLINE const Vector& GetAbsOrigin(Entity* entity)
{
    if (static_cast<u8>(entity->eflags >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    return entity->absOrigin;
}
} // namespace ServerDescribeEntity

// @decomp va=0x140c68300 size=645 symbol=DescribeEntity_140C68300 status=cleaned name=DescribeEntity subsys=server_and_world
extern "C" DECOMP_NOINLINE void DescribeEntity_140C68300(ScriptBinding::Value* value, char* out, u64 size)
{
    using namespace ServerDescribeEntity;
    if (!size)
        return;
    *out = 0;
    Entity* entity = value ? static_cast<Entity*>(SQ_CheckInstance_141056980(reinterpret_cast<VM*>(value), value, &g_EntityTag_1423A29D0)) : nullptr;
    if (!entity)
    {
        Format_14047CBE0(out, size, "NULL");
        return;
    }
    const Vector& pos = GetAbsOrigin(entity);
    if (entity->methods->IsWeapon(entity))
    {
        Entity* weapon = entity->methods->AsWeapon(entity);
        const char* weaponName = WeaponNameAddress(weapon->weaponName);
        Format_14047CBE0(out, size, "%s (weapon \"%s\" at <%g %g %g>)", ClassName_140B61E30(weapon), weaponName, pos.x, pos.y, pos.z);
    }
    else if (entity->methods->IsPlayer(entity))
    {
        Entity* player = entity->methods->IsPlayer(entity) ? entity : nullptr;
        Format_14047CBE0(out, size, "%s (player \"%s\" at <%g %g %g>)", ClassName_140B61E30(player), player->playerName, pos.x, pos.y, pos.z);
    }
    else if (entity->methods->IsNpc(entity))
    {
        Entity* npc = entity->methods->IsNpc(entity) ? entity : nullptr;
        Format_14047CBE0(out, size, "%s (NPC \"%s\" at <%g %g %g>)", ClassName_140B61E30(npc), g_NpcNames_165E4B850[npc->npcType].name, pos.x, pos.y, pos.z);
    }
    else
        Format_14047CBE0(out, size, "%s at <%g %g %g>", ClassName_140B61E30(entity), pos.x, pos.y, pos.z);
}
