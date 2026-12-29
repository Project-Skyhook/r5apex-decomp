#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

extern "C" byte g_StringPool_1657893A8[];
extern "C" const char* Intern_14047BDA0(void*, const char*);

static FORCEINLINE const char* Intern(const char* value)
{
    const char* text = value && *value ? Intern_14047BDA0(g_StringPool_1657893A8, value) : nullptr;
    return text && *text ? text : nullptr;
}

struct Breakable
{
    byte reserved[0xb18];
    unsigned material;
    byte pad[0xb40 - 0xb1c];
    const char* gibModel;
    const char* spawnObject;
    byte gap[16];
    const char* propData;
};
extern "C" int ParseInt_1411ADD80(const char*);
extern "C" bool BaseKeyValue_140B5B2E0(Breakable*, const char*, const char*);
static const char* const g_SpawnObjects_14131B690[] =
{
    nullptr,
    "item_ammo_pistol",
    "item_ammo_pistol_large",
    "item_ammo_smg1",
    "item_ammo_smg1_large",
    "item_ammo_ar2",
    "item_ammo_ar2_large",
    "item_box_buckshot",
    "item_flare_round",
    "item_box_flare_rounds",
    "item_rpg_round",
    "unused (item_smg1_grenade) 13",
    "item_box_sniper_rounds",
    "unused (?) 15",
    "weapon_stunstick",
    "unused (weapon_ar1) 17",
    "weapon_ar2",
    "unused (?) 19",
    "weapon_rpg",
    "weapon_smg1",
    "unused (weapon_smg2) 22",
    "unused (weapon_slam) 23",
    "weapon_shotgun",
    "unused (weapon_molotov) 25",
    "item_dynamic_resupply"
};
static const char* const g_PropData_14131B790[] =
{
    nullptr,
    "Wooden.Tiny",
    "Wooden.Small",
    "Wooden.Medium",
    "Wooden.Large",
    "Wooden.Huge",
    "Metal.Small",
    "Metal.Medium",
    "Metal.Large",
    "Cardboard.Small",
    "Cardboard.Medium",
    "Cardboard.Large",
    "Stone.Small",
    "Stone.Medium",
    "Stone.Large",
    "Stone.Huge",
    "Glass.Small",
    "Plastic.Small",
    "Plastic.Medium",
    "Plastic.Large",
    "Pottery.Small",
    "Pottery.Medium",
    "Pottery.Large",
    "Pottery.Huge",
    "Glass.Window"
};
}

// @decomp va=0x140d4b230 symbol=BreakableKeyValue_140D4B230 status=cleaned name=BreakableKeyValue subsys=server_and_world
extern "C" DECOMP_NOINLINE bool BreakableKeyValue_140D4B230(Breakable* self, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "material"))
    {
        unsigned material = ParseInt_1411ADD80(value);
        self->material = material <= 10 ? material : 1;
    }
    else if (!Compare_140466D30(key, "deadmodel") || !Compare_140466D30(key, "shards"))
        return true;
    else if (!Compare_140466D30(key, "gibmodel"))
        self->gibModel = Intern(value);
    else if (!Compare_140466D30(key, "spawnobject"))
    {
        unsigned id = ParseInt_1411ADD80(value);
        if (id > 0 && id < 25)
        {
            const char* name = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_SpawnObjects_14131B690[id])));
            self->spawnObject = name && *name ? name : nullptr;
        }
    }
    else if (!Compare_140466D30(key, "propdata"))
    {
        unsigned id = ParseInt_1411ADD80(value);
        if (id > 0 && id < 25)
        {
            const char* name = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)g_PropData_14131B790[id])));
            self->propData = name && *name ? name : nullptr;
        }
    }
    else if (Compare_140466D30(key, "lip"))
        return BaseKeyValue_140B5B2E0(self, key, value);
    return true;
}
