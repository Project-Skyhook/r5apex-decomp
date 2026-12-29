// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace ClientNearby
{
struct Entry { byte* entity; unsigned serial; byte pad[20]; };
struct Globals { byte pad[0x34]; int clients; };
struct Filter
{
    bool (**methods)(Filter*, byte*);
    int team;
    float x, y, z, radius, height;
};
union Handle { unsigned value; struct { u16 index, serial; }; };
extern "C" Entry g_Entries_141F33F58[];
extern "C" Entry g_Positive_141F33F78[], g_Negative_141FB3EF8[];
extern "C" Globals* g_Time_14171F448;
extern "C" volatile Handle g_Player_14172E9CC;
extern "C" byte** g_Npcs_14231EB30;
extern "C" int g_NpcCount_14231EB48;
extern "C" byte** g_Others_164C7C8E0;
extern "C" s64 g_OtherCount_164C7C8F8;
extern "C" bool (*g_Filter_1414BD840[])(Filter*, byte*);
extern "C" float g_Radius_142346BEC;
extern "C" float g_Height_142346BF0;
extern "C" void UpdatePosition_14061F810(byte*);
extern "C" int g_Nearby_142346BF8[17];

static FORCEINLINE bool Visit(Filter& filter, byte* entity)
{
    if (entity[0x58] & 1 || entity[0x730])
        return true;
    return filter.methods[0](&filter, entity);
}

// @decomp va=0x140a6e6b0 symbol=CollectNearby_140A6E6B0 status=cleaned name=CollectNearby subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CollectNearby_140A6E6B0()
{
    memset(g_Nearby_142346BF8, 0, sizeof(g_Nearby_142346BF8));
    unsigned handle = g_Player_14172E9CC.value;
    if (handle == ~0u)
        return;
    const Entry& slot = g_Entries_141F33F58[u16(handle)];
    if (slot.serial != g_Player_14172E9CC.serial)
        return;
    byte* player = slot.entity;
    if (!player)
        return;
    Filter filter;
    filter.methods = g_Filter_1414BD840;
    filter.team = Field<int>(player, 0x3f0);
    UpdatePosition_14061F810(player);
    filter.x = Field<float>(player, 0x14c);
    filter.y = Field<float>(player, 0x150);
    filter.z = Field<float>(player, 0x154);
    filter.radius = g_Radius_142346BEC * Field<float>(player, 0x4030);
    filter.height = g_Height_142346BF0 * Field<float>(player, 0x4030);
    byte** cursor = g_NpcCount_14231EB48 > 0 ? g_Npcs_14231EB30 : nullptr;
    for (int i = 0; i < g_NpcCount_14231EB48; ++i, ++cursor)
        if (!Visit(filter, *cursor))
            break;

    using Get = byte* (*)(byte*);
    int i = 1;
    if (i <= g_Time_14171F448->clients)
    {
        s64 idx = i;
        do
        {
            if (idx < 1 || i > g_Time_14171F448->clients)
                continue;

            Entry* entry;
            if (idx <= -2)
                entry = g_Negative_141FB3EF8 - (idx - 1);
            else if (idx >= 0)
                entry = g_Positive_141F33F78 + (idx - 1);
            else
                continue;
            byte* object = entry->entity;
            if (!object)
                continue;
            byte* base = Field<Get*>(object, 0)[6](object);
            if (!base)
                continue;
            byte* target = Field<Get*>(base, 0)[0x550/8](base);
            if (target && !Visit(filter, target))
                break;
        } while (++i, ++idx, i <= g_Time_14171F448->clients);
    }
    for (int i = 0; i < int(g_OtherCount_164C7C8F8); ++i)
        if (!Visit(filter, g_Others_164C7C8E0[i]))
            break;
}
}


