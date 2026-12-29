// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace Spotlight
{
struct Point { float x, y, z; };
struct Entity
{
    byte head[0x38];
    void (*think)(Entity*);
    byte beforeName[0x78 - 0x40];
    const char* name;
    byte untilFlags[0x230 - 0x80];
    unsigned flags;
    byte beforeCollision[0x328 - 0x234];
    byte collision[0x28];
    unsigned collisionFlags;
    byte beforeOrigin[0x450 - 0x354];
    Point origin;
    byte beforeSpawnFlags[0x5b4 - 0x45c];
    unsigned spawnFlags;
    byte beforeEnabled[0xb10 - 0x5b8];
    bool enabled, configured;
    byte gap[2];
    Point center, first, second;
    int glow;
    unsigned firstHandle, secondHandle;
    float length, currentLength, width;
};
struct Engine { void** methods; };
struct Setting { byte pad[0x6c]; int enabled; };
struct Globals { byte pad[0x10]; float time; };
extern "C" Engine* engine_14D4EC388;
extern "C" Globals* globals_14D4EC368;
extern "C" Setting* strict_14231B898;
extern "C" bool allowLoading_14D4E6F1B;
extern "C" int (*CheckLoadingMode_141296978)();
extern "C" int loadingMode_1641E443C;
extern "C" const Point zero_167215060;
extern "C" const char empty_141324120[];
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Precache_140CFD4C0(int);
extern "C" void MakeBounds_140B73330(void*, const Point*, const Point*);
extern "C" void SetCollision_140B72A90(void*, unsigned);
extern "C" void SetMovement_140CFA4A0(Entity*, int, int);
extern "C" void UpdateTransform_140D00790(Entity*);
extern "C" const char* ClassName_140B61E30(Entity*);
extern "C" void Think_140DEC1A0(Entity*);
extern "C" void SetThink_140B5CEC0(Entity*, float, void*);

static FORCEINLINE int GetModel(const char* path)
{
    Engine* engine = engine_14D4EC388;
    bool ready = reinterpret_cast<bool (*)(Engine*, const char*)>(engine->methods[8])(engine, path);
    if (!ready)
    {
        if (!allowLoading_14D4E6F1B && strict_14231B898->enabled)
            Warning_1408DDB70("Attempted to use \"%s\" which has not been precached. Call %s( $\"%s\" ) during level load", path, "PrecacheModel", path);
        if (CheckLoadingMode_141296978() != loadingMode_1641E443C)
            return -1;
    }
    engine = engine_14D4EC388;
    int index = reinterpret_cast<int (*)(Engine*, const char*)>(engine->methods[7])(engine, path);
    if (index != -1)
        Precache_140CFD4C0(index);
    return index;
}

static FORCEINLINE void UpdateOrigin(Entity* self)
{
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateTransform_140D00790(self);
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateTransform_140D00790(self);
    if (static_cast<byte>(self->flags >> 11) & 1)
        UpdateTransform_140D00790(self);
}
static FORCEINLINE void ReadOrigin(Entity* self, double& x, double& y, double& z)
{
    UpdateOrigin(self);
    z = self->origin.z;
    y = self->origin.y;
    x = self->origin.x;
}
}
using namespace Spotlight;

// @decomp va=0x140deb410 symbol=SpawnPointSpotlight_140DEB410 status=cleaned name=CPointSpotlight::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnPointSpotlight_140DEB410(Entity* spotlight)
{
    spotlight->glow = GetModel("sprites/light_glow03.vmt");
    GetModel("engine/point_spotlight_beam.vmt");
    MakeBounds_140B73330(spotlight->collision, &zero_167215060, &zero_167215060);
    SetCollision_140B72A90(spotlight->collision, spotlight->collisionFlags | 4);
    SetMovement_140CFA4A0(spotlight, 0, 0);
    spotlight->configured = true;
    if (spotlight->length <= 0.0f)
    {
        double x, y, z;
        ReadOrigin(spotlight, x, y, z);
        const char* name = spotlight->name ? spotlight->name : empty_141324120;
        auto* type = ClassName_140B61E30(spotlight);
        Warning_1408DDB70("%s (%s) at (%g %g %g) has an invalid spotlight length <= 0, setting to 500\n", name, type, x, y, z);
        spotlight->length = 500.0f;
    }
    if (spotlight->width <= 0.0f)
    {
        double x, y, z;
        ReadOrigin(spotlight, x, y, z);
        const char* name = spotlight->name ? spotlight->name : empty_141324120;
        auto* type = ClassName_140B61E30(spotlight);
        Warning_1408DDB70("%s (%s) at (%g %g %g) has an invalid spotlight width <= 0, setting to 10\n", name, type, x, y, z);
        spotlight->width = 10.0f;
    }
    else if (spotlight->width > 102.3f)
    {
        UpdateOrigin(spotlight);
        double width = spotlight->width;
        double z = spotlight->origin.z, y = spotlight->origin.y, x = spotlight->origin.x;
        const char* name = spotlight->name ? spotlight->name : empty_141324120;
        auto* type = ClassName_140B61E30(spotlight);
        Warning_1408DDB70("%s (%s) at (%g %g %g) has an invalid spotlight width %.1f (max %.1f).\n", name, type, x, y, z, width, double(102.3f));
        spotlight->width = 102.3f;
    }
    spotlight->center.x = zero_167215060.x;
    spotlight->center.y = zero_167215060.y;
    spotlight->center.z = zero_167215060.z;
    spotlight->first.x = zero_167215060.x;
    spotlight->first.y = zero_167215060.y;
    spotlight->first.z = zero_167215060.z;
    spotlight->firstHandle = spotlight->secondHandle = ~0u;
    spotlight->second.x = zero_167215060.x;
    spotlight->second.y = zero_167215060.y;
    static_cast<volatile Point&>(spotlight->second).z = zero_167215060.z;
    spotlight->currentLength = static_cast<const volatile Entity*>(spotlight)->length;
    spotlight->enabled = spotlight->spawnFlags & 1;
    spotlight->think = Think_140DEC1A0;
    SetThink_140B5CEC0(spotlight, globals_14D4EC368->time + 0.1f, nullptr);
}
