// Server CAI_BaseNPC precache handler.
#include "tier0/platform.h"

namespace NPCSettings
{
struct Config
{
    byte pad[0x1d5c];
    char assets[2][80];
    byte tail[0x14];
};
extern Config* settings_165E4B850;
struct Entity
{
    byte pad[0x78];
    const char* name;
};
extern int squad_1657893A8;
extern void Intern_14047BDA0(int*, const char*);
extern int Find_140F82F80(const char*);
struct Cache { void** methods; };
extern Cache* cache_14D4EC378;
}
using namespace NPCSettings;

// @decomp va=0x140eb6500 symbol=AI_Precache_140EB6500 status=cleaned name=CAI_BaseNPC::Precache subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AI_Precache_140EB6500(Entity* self)
{
    Intern_14047BDA0(&squad_1657893A8, "player_squad");
    int index = Find_140F82F80(self->name ? self->name : "");
    if (index >= 0)
    {
        Config& config = settings_165E4B850[index];
        for (int j = 0; j < 2; ++j)
        {
            const char* asset = config.assets[j];
            if (*asset)
            {
                using Precache = void (*)(Cache*, bool, const char*, int, void*);
                auto cache = cache_14D4EC378;
                reinterpret_cast<Precache>(cache->methods[8])(cache, true, asset, -1, nullptr);
            }
        }
    }
}
