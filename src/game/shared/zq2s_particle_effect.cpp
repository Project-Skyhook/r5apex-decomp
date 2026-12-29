#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Weapon
{
    void* methods;
    unsigned handle;
    byte pad[44];
    int index;
    byte pad2[0x2aa0 - 0x3c];
    u64 effect;
};
struct EffectData
{
    __m128 origin;
    __m128 start;
    __m128 normal;
    int flags, reserved;
    u64 effect;
    int id, reserved2;
    u64 user;
    unsigned handle;
    int surface;
    float scale;
    int magnitude, radius;
    int worldIndex, viewIndex;
    bool custom;
    int attachMode;
    int owner, attachment;
    int worldSystem, viewSystem;
    int color;
    bool useColor;
    int hitbox;
    byte pad[12];
    bool persistent;
    byte tail[8];

    FORCEINLINE EffectData()
    {
        user = 0;
        origin = _mm_castsi128_ps(_mm_setzero_si128());
        custom = false;
        magnitude = radius = 0;
        normal = origin;
        scale = 1.0f;
        start = _mm_castpd_ps(_mm_setzero_pd());
        surface = -1;
        color = 0;
        useColor = false;
        owner = 0;
        attachment = 1;
        hitbox = -1;
    }
};
extern "C" const char* WeaponName_140A263C0(Weapon*);
extern "C" const char* ModelName_1407DBD40(Weapon*);
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" bool g_Predicting_1423312E8;
extern "C" bool g_FirstTime_1423312F8;
extern "C" int ParticleIndex_1405B94D0(const char*);
extern "C" bool Dispatch_140A00110(EffectData*);
}

// @decomp va=0x140a00b50 symbol=PlayWeaponParticleEffectOnIdx_140A00B50 status=cleaned name=PlayWeaponParticleEffectOnIdx subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool PlayWeaponParticleEffectOnIdx_140A00B50(Weapon* weapon, const char* view,
    const char* world, int viewIndex, int worldIndex, int attachment, bool alternate, bool persistent, int id)
{
    bool hasView = view && *view;
    bool hasWorld = world && *world;
    if (!hasView && !hasWorld)
    {
        const int weaponIndex = weapon->index;
        Warning_1408DDB70("%s - No viewmodel or world effect names given, weapon #%d '%s'.\n",
            "PlayWeaponParticleEffectOnIdx", weaponIndex, WeaponName_140A263C0(weapon));
        return false;
    }
    if (hasWorld && worldIndex == -1)
    {
        Warning_1408DDB70("PlayWeaponParticleEffect: Model '%s' doesn't have attachment '%d'.\n", ModelName_1407DBD40(weapon), worldIndex);
        return false;
    }
    if (g_Predicting_1423312E8 && !g_FirstTime_1423312F8)
        return false;

    int viewSystem = 0;
    int worldSystem = 0;
    if (hasView)
    {
        viewSystem = ParticleIndex_1405B94D0(view);
        if (!viewSystem)
            Warning_1408DDB70("PlayWeaponParticleEffect: Unable to find particle system '%s'. It may need to be precached.\n", view);
    }
    if (hasWorld)
    {
        worldSystem = ParticleIndex_1405B94D0(world);
        if (!worldSystem)
            Warning_1408DDB70("PlayWeaponParticleEffect: Unable to find particle system '%s'. It may need to be precached.\n", world);
    }
    if (!viewSystem && !worldSystem)
        return false;

    EffectData data;
    data.effect = weapon->effect;
    data.id = id;
    data.handle = weapon->handle;
    data.worldSystem = worldSystem;
    data.viewSystem = viewSystem;
    data.viewIndex = viewIndex;
    data.worldIndex = worldIndex;
    data.persistent = persistent;
    data.attachMode = 7;
    if (attachment != -1)
    {
        data.owner = weapon->index;
        data.attachment = attachment;
    }
    data.flags = 1;
    if (alternate)
        data.flags |= 8;
    return Dispatch_140A00110(&data);
}
