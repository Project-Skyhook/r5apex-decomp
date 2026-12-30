#include "game/client/entity_root_parent.h"
#include <string.h>

namespace
{
struct TeamInfo
{
    u64 fields[4];
    float x, y, z;
    int flags;
    bool active, special, matches, friendly;
};
struct Methods
{
    byte pad[0x2c0];
    int (*GetTeam)(u8*);
    byte gap[0x4c0 - 0x2c8];
    bool (*IsSpecial)(u8*);
};
union Handle
{
    u32 raw;
    struct { u16 index; u16 serial; } parts;
};
extern "C" volatile Handle g_Local_14172E9CC;
extern "C" float GetScale_1406190E0(u8*);
extern "C" bool Matches_14082D8A0(int, int);
extern "C" bool Friendly_14082D9C0(int, int);

static FORCEINLINE int LocalTeam()
{
    u32 handle = g_Local_14172E9CC.raw;
    if (handle != ~0u)
    {
        EntSlot& slot = g_entList_141f33f58[u16(handle)];
        if (slot.serial == g_Local_14172E9CC.parts.serial && slot.ent)
            return *reinterpret_cast<int*>(slot.ent + 0x3f0);
    }
    return 0;
}
}

// @decomp va=0x14075a3a0 symbol=BuildEntityTeamInfo_14075A3A0 status=cleaned name=BuildEntityTeamInfo subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildEntityTeamInfo_14075A3A0(u8* entity, TeamInfo* info, bool initialize)
{
    while (entity[0x3ec] & 2)
    {
        u32 h = *reinterpret_cast<u32*>(entity + 0x118);
        if (h == ~0u)
            break;
        EntSlot& entry = g_entList_141f33f58[u16(h)];
        if (entry.serial != (h >> 16))
            break;
        u8* parent = entry.ent;
        if (!parent)
            break;
        entity = parent;
    }
    int team = LocalTeam();
    if (initialize)
    {
        memset(info->fields, 0, sizeof(info->fields));
        float scale = GetScale_1406190E0(entity);
        info->x = scale;
        info->z = scale;
        info->flags = 0x10a0a;
        info->y = 1.0f;
        info->special = (*reinterpret_cast<Methods**>(entity))->IsSpecial(entity);
        int id = (*reinterpret_cast<Methods**>(entity))->GetTeam(entity);
        info->matches = Matches_14082D8A0(id, team);
        info->friendly = Friendly_14082D9C0(id, team);
    }
    info->active = true;
}
