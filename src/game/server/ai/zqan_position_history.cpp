// Server AI navigation: records a timestamped NPC position history entry.
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    void Copy(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};
struct Record
{
    Vector point;
    float expiration;
    int type;
    int id;
};
struct History
{
    byte pad[0x1158];
    Record entries[32];
    int index;
};
struct Globals
{
    byte reserved[16];
    float curtime;
};
struct Setting
{
    byte pad[0x6c];
    int value;
};
extern "C" Globals* __restrict gpGlobals_14D4EC368;
extern "C" Setting* g_setting_1427BCF38;
}

// @decomp va=0x140f1ce90 symbol=RecordPosition_140F1CE90 status=cleaned name=RecordPosition subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void RecordPosition_140F1CE90(History* history, const Vector& point, int type, int id)
{
    if (g_setting_1427BCF38->value)
        return;
    history->entries[history->index].point.Copy(point);
    history->entries[history->index].type = type;
    history->entries[history->index].id = id;
    history->entries[history->index].expiration = gpGlobals_14D4EC368->curtime + 120.0f;
    if (--history->index < 0)
        history->index = 31;
}
