// Server AI parse NPC offset.
#include "tier0/platform.h"

namespace
{
struct Vector { float x, y, z; };
struct NPC
{
    struct Methods
    {
        void* pad[362];
        float (*HullHeight)(NPC*);
    }* methods;
    byte pad[0x5b40 - 8];
    int settings;
};
struct Settings
{
    byte pad[0xaec];
    float offset;
    byte pad2[0xb08 - 0xaf0];
    float alternate;
    byte pad3[0x1e10 - 0xb0c];
};
extern "C" Vector g_Zero_167215060;
extern "C" Settings* g_Settings_165E4B850;
extern "C" double Strtod_1411B2848(const char*, char**);
}

// @decomp va=0x140e9cd90 symbol=ParseNPCOffset_140E9CD90 status=cleaned name=ParseNPCOffset subsys=ai_and_nav
extern "C" DECOMP_NOINLINE Vector* ParseNPCOffset_140E9CD90(Vector* out, NPC* npc, const char* text,
    bool alternate, bool center)
{
    *out = g_Zero_167215060;
    if (center)
        out->z = npc->methods->HullHeight(npc) * 0.5f;
    if (*text)
    {
        char* end;
        out->x = float(Strtod_1411B2848(text, &end));
        if (end && *end)
            out->y = float(Strtod_1411B2848(end, &end));
        if (end && *end)
            out->z = float(Strtod_1411B2848(end, nullptr));
    }
    else
    {
        const Settings& settings = g_Settings_165E4B850[npc->settings];
        out->x = (alternate ? settings.alternate : settings.offset) * 0.5f;
    }
    return out;
}
