// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace
{
using Id = unsigned short;
struct Vec { float x, y, z; };
struct Zone
{
    byte pad[0xacc];
    int adjustment, first, subsequent;
    byte unused[8];
    float floors[32];
    unsigned count;
    byte reserved[12];
    Id parent;
};
extern "C" Zone** g_Zones_16447CB48;
extern "C" int g_NumZones_16447CB60;
extern "C" Id g_ListenerZone_1655FC4E8;
extern "C" Id g_ListenerParent_1655FC4EA;
extern "C" Vec g_Listener_1655B9BB0;
extern "C" bool CrossesZone_140952840(const Vec*, Id);
extern "C" float CopySign_1411B2860(float, float);

static FORCEINLINE Zone* Find(Id id)
{
    return id != 0xffff && g_NumZones_16447CB60 ? g_Zones_16447CB48[id] : nullptr;
}
static FORCEINLINE int Adjustment(Id id)
{
    Zone* zone = Find(id);
    return zone ? zone->adjustment : 0;
}
static FORCEINLINE int Crossings(Id id, const Vec* position)
{
    Zone* zone = Find(id);
    if (!zone)
        return 0;
    int n = 0;
    for (unsigned i = 0; i < zone->count; ++i)
    {
        float floor = zone->floors[i];
        if (CopySign_1411B2860(1.0f, g_Listener_1655B9BB0.z - floor) !=
            CopySign_1411B2860(1.0f, position->z - floor))
            ++n;
    }
    return n;
}
}

// @decomp va=0x140952940 symbol=AdjustOcclusion_140952940 status=cleaned name=AdjustOcclusion subsys=hud_and_rui
extern "C" DECOMP_NOINLINE byte AdjustOcclusion_140952940(Id id, const Vec* position, byte value)
{
    if (!value)
        return 0;
    int amount = value;
    if (g_ListenerZone_1655FC4E8 != id)
        amount += Adjustment(g_ListenerZone_1655FC4E8) + Adjustment(id);
    Zone* listener = Find(g_ListenerParent_1655FC4EA);
    if (listener && (listener->first | listener->subsequent))
    {
        Zone* zone = Find(id);
        Id parent = zone ? zone->parent : 0xffff;
        bool crosses = CrossesZone_140952840(position, parent);
        if (crosses || parent == g_ListenerParent_1655FC4EA)
        {
            int count = Crossings(parent, position);
            if (crosses)
                ++count;
            if (count > 0)
                amount += listener->first + (count - 1) * listener->subsequent;
        }
    }
    amount = amount < 0 ? 0 : amount;
    return amount < 100 ? byte(amount) : 100;
}
