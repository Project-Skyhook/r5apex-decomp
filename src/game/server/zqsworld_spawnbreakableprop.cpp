// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace SpawnBreakable
{
struct ModelInfo { byte pad[0x9c]; unsigned flags; };
struct Model { void* methods; ModelInfo* info; };
struct Config { void** methods; };
struct Prop
{
    void** methods;
    byte beforeIndex[0x58 - 8];
    short index;
    byte beforeFlags[0x230 - 0x5a];
    unsigned flags, networkFlags;
    byte beforeHealth[0x488 - 0x238];
    int strength, baseStrength;
    void (*think)(Prop*);
    byte beforeMode[0x4a4 - 0x498];
    byte mode;
    byte beforeCollision[3];
    int collision;
    byte beforeHealthScale[0x5bc - 0x4ac];
    float nominal, gap, effective;
    byte beforeConfig[0x11f0 - 0x5c8];
    Config config;
    byte beforeDelay[0x1270 - 0x11f8];
    float delay;
    byte beforeTick[0x127c - 0x1274];
    int tick;
    int reserved;
    int previousIndex;
    byte beforeTint[0x128c - 0x1288];
    float red, green, blue, alpha;
    byte beforeSpawnFlags[0x12c8 - 0x129c];
    unsigned spawnFlags;
    byte beforeGroup[0x12dc - 0x12cc];
    int group;
    byte beforeLastTarget[0x12e8 - 0x12e0];
    int lastTarget;
};
struct DirtyFlags { byte pad[0x40]; short dirty[]; };
struct Globals { byte pad[0x40]; int tick; byte beforeFlags[0x78 - 0x44]; DirtyFlags* flags; };
extern "C" Globals* globals_14D4EC368;
extern "C" byte precacheOnly_14D4EBF4D;
extern "C" void BaseSpawn_140DEFA00(Prop*);
extern "C" Model* GetModel_140B38A40(Prop*);
extern "C" void Think_140DF2100(Prop*);

static FORCEINLINE void Mark(Prop* prop)
{
    const short index = prop->index;
    if (index != -1)
        _InterlockedOr16(&globals_14D4EC368->flags->dirty[index], 0x200);
}
template<class T>
static FORCEINLINE void Assign(Prop* prop, T& field, T value)
{
    if (field != value)
    {
        Mark(prop);
        field = value;
    }
}
}
using namespace SpawnBreakable;

// @decomp va=0x140df1e70 symbol=SpawnBreakableProp_140DF1E70 status=matched name=CBreakableProp::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnBreakableProp_140DF1E70(Prop* prop)
{
    prop->red = 1.0f;
    prop->green = 1.0f;
    prop->blue = 1.0f;
    prop->alpha = 1.0f;
    BaseSpawn_140DEFA00(prop);
    if (prop->flags & 1)
        return;
    if (!precacheOnly_14D4EBF4D && (GetModel_140B38A40(prop)->info->flags & 0x800))
    {
        prop->nominal = 1000000.0f;
        Assign(prop, prop->effective, 1000000.0f);
    }
    if (prop->group == 0)
    {
        auto* config = &prop->config;
        void* scratch;
        if (*reinterpret_cast<void** (*)(Config*, void**)>(config->methods[0x70 / 8])(config, &scratch))
        {
            auto get = [](Config* settings) { return reinterpret_cast<int (*)(Config*)>(settings->methods[0x90 / 8])(settings); };
            if (get(config))
                prop->group = get(config);
        }
    }
    if (prop->baseStrength && (prop->group || (prop->spawnFlags & 0x4362)))
        Assign(prop, prop->mode, byte{2});
    else
        Assign(prop, prop->mode, byte{1});
    unsigned flags = prop->networkFlags | 0x800u;
    if (prop->networkFlags != flags)
    {
        reinterpret_cast<void (*)(Prop*, unsigned*)>(prop->methods[0x6f8 / 8])(prop, &prop->networkFlags);
        prop->networkFlags = flags;
    }
    Assign(prop, prop->collision, 0);
    int strength = prop->baseStrength > 0 ? prop->baseStrength : 1;
    if (prop->strength != strength)
    {
        reinterpret_cast<void (*)(Prop*, int*)>(prop->methods[0x7a0 / 8])(prop, &prop->strength);
        prop->strength = strength;
    }
    prop->tick = globals_14D4EC368->tick;
    if (prop->delay == 0.0f)
        prop->delay = 0.1f;
    prop->lastTarget = -1;
    _WriteBarrier();
    auto* next = Think_140DF2100;
    prop->previousIndex = -1;
    prop->think = next;
}
