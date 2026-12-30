// @decomp-flags /fp:precise
#include "tier0/platform.h"

#include "mathlib/vector.h"

namespace
{
struct Zone
{
    byte reserved[0xa50];
    u16 id;
    byte pad[0x4e];
    void* bounds;
};
struct ZoneState { bool active; byte pad[0x10b]; };
extern "C" u16 g_Zone_1655FC4EA;
extern "C" int g_ZoneCount_16447CB60;
extern "C" Zone** g_Zones_16447CB48;
extern "C" ZoneState g_ZoneStates_1655F2FDC[];
extern "C" void Transform_1405A97B0(Zone*, const Vector&, Vector&);
extern "C" bool Contains_1402EBE40(void*, const Vector&);

static FORCEINLINE Zone* GetZone(u16 index)
{
    return index != 0xffff && g_ZoneCount_16447CB60 ? g_Zones_16447CB48[index] : nullptr;
}
}

// @decomp va=0x140952840 symbol=IsInsideCurrentZone_140952840 status=cleaned name=IsInsideCurrentZone subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool IsInsideCurrentZone_140952840(const Vector& origin, u16 index)
{
    u16 current = g_Zone_1655FC4EA;
    if (index == current)
        return false;
    Zone* zone = GetZone(current);
    u16 id = zone ? zone->id : 0;
    if (!g_ZoneStates_1655F2FDC[id].active)
        return false;

    Vector point = {origin.x + 0.0f, origin.y + 0.0f, origin.z - 36.0f};
    zone = GetZone(current);
    if (!zone)
        return false;
    Vector local;
    Transform_1405A97B0(zone, point, local);
    return Contains_1402EBE40(zone->bounds, local);
}
