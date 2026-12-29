// @decomp-flags /fp:precise
// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>
#include <float.h>

// --- Merged from zqsworld_spawnbreakableprop.cpp ---
namespace src_m0 {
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

// @decomp va=0x140df1e70 symbol=SpawnBreakableProp_140DF1E70 status=cleaned name=CBreakableProp::vfunc_23 subsys=server_and_world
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
} // namespace src_m0

// --- Merged from zqsworld_spawnenvbeam.cpp ---
namespace src_m1 {
namespace SpawnBeam
{
struct Point { float x, y, z; };
struct Beam
{
    void** methods;
    byte pad[0x30];
    void (*think)(Beam*);
    byte beforeIndex[0x58 - 0x40];
    short index;
    byte beforeMode[0xdd - 0x5a];
    byte mode;
    byte beforeAttached[0x238 - 0xde];
    void* attached;
    byte beforeCollision[0x328 - 0x240];
    byte collision[0x5b4 - 0x328];
    unsigned flags;
    byte beforeStartTime[0xb1c - 0x5b8];
    float startTime;
    byte beforeWidth[0xb84 - 0xb20];
    float startWidth, endWidth;
    byte beforeActive[0xbc0 - 0xb8c];
    int active;
    byte beforeInterval[0xbd8 - 0xbc4];
    float interval, initialWidth, limit;
    byte beforeEndpoints[0xbf0 - 0xbe4];
    void* endpoints;
    byte gap[4];
    Point axis, transformed;
};
struct Bits { byte head[0x40]; short dirty[]; };
struct Globals { byte head[0x10]; float time; byte gap[0x64]; Bits* bits; };
extern "C" Globals* globals_14D4EC368;
extern "C" void ClearEntity_140E37010(void*);
extern "C" void Setup_140CFA4A0(Beam*, int, int);
extern "C" void SetupCollision_140B72690(void*, int);
extern "C" void ChangeEffects_140B59DB0(Beam*, unsigned);
extern "C" void TransformPoint_140B38680(Beam*, const Point*, Point*);
extern "C" void BeamThink_140D418A0(Beam*);
extern "C" void IdleThink_140D40F40(Beam*);
extern "C" void SetThink_140B5CEC0(Beam*, float, void*);

static FORCEINLINE void Mark(Beam* beam)
{
    if (beam->index != -1)
        _InterlockedOr16(&globals_14D4EC368->bits->dirty[beam->index], 0x200);
}
static FORCEINLINE float Min(float a, float b)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
static FORCEINLINE float Max(float a, float b)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b)));
}
static DECOMP_NOINLINE void StartWidth_140B6CB80(Beam* beam, float width)
{
    width = Min(102.3f, width);
    if (beam->startWidth != width)
    {
        Mark(beam);
        beam->startWidth = width;
    }
}
static DECOMP_NOINLINE void EndWidth_140B6CBD0(Beam* beam, float width)
{
    width = Min(102.3f, width);
    if (beam->endWidth != width)
    {
        Mark(beam);
        beam->endWidth = width;
    }
}
}
using namespace SpawnBeam;

// @decomp va=0x140d408e0 symbol=SpawnEnvBeam_140D408E0 status=cleaned name=CEnvBeam::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void SpawnEnvBeam_140D408E0(Beam* beam)
{
    if (!beam->endpoints)
    {
        ClearEntity_140E37010(reinterpret_cast<byte*>(beam) + 0x40);
        return;
    }
    Setup_140CFA4A0(beam, 0, 0);
    SetupCollision_140B72690(beam->collision, 0);
    if (beam->mode != 2)
    {
        Mark(beam);
        beam->mode = 2;
    }
    ChangeEffects_140B59DB0(beam, 0x50);
    reinterpret_cast<void (*)(Beam*)>(beam->methods[0xc0 / 8])(beam);
    beam->limit = Min(64.0f, beam->limit);
    unsigned flags = beam->flags;
    StartWidth_140B6CB80(beam, beam->initialWidth);
    const __m128 zero = _mm_setzero_ps();
    const float zeroFloat = _mm_cvtss_f32(zero);
    if (static_cast<byte>(flags >> 9) & 1)
    {
        if (beam->endWidth != zeroFloat)
        {
            Mark(beam);
            _mm_store_ss(&beam->endWidth, _mm_setzero_ps());
        }
    }
    else
    {
        EndWidth_140B6CBD0(beam, beam->startWidth);
    }
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(&beam->axis), &address);
    const auto* axis = reinterpret_cast<const Point*>(address);
    float y = float(fabs(double(axis->y)));
    float x = float(fabs(double(axis->x)));
    float z = float(fabs(double(axis->z)));
    if (!(0.01f >= Max(Max(x, y), z)))
        TransformPoint_140B38680(beam, axis, &beam->transformed);
    else
    {
        beam->transformed.y = 0.0f;
        beam->transformed.z = 0.0f;
        beam->transformed.x = 0.0f;
    }
    if (beam->interval == zeroFloat && !(static_cast<byte>(beam->flags >> 3) & 1))
    {
        beam->think = BeamThink_140D418A0;
        SetThink_140B5CEC0(beam, globals_14D4EC368->time, nullptr);
        beam->startTime = globals_14D4EC368->time;
        if (!beam->attached)
            return;
        if (!(beam->flags & 1))
        {
            ChangeEffects_140B59DB0(beam, 0x20);
            beam->active = 0;
            SetThink_140B5CEC0(beam, -1.0f, nullptr);
        }
        else
        {
            beam->active = 1;
        }
    }
    else
    {
        beam->active = 0;
        if (!beam->attached || (beam->flags & 1))
        {
            beam->think = IdleThink_140D40F40;
            SetThink_140B5CEC0(beam, globals_14D4EC368->time + 1.0f, nullptr);
        }
    }
}
} // namespace src_m1

// --- Merged from zqsworld_spawnspotlight.cpp ---
namespace src_m2 {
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
} // namespace src_m2

// --- Merged from zqsworld_thinkqueue.cpp ---
namespace src_m3 {
// Update an entity and its entry in the next-think heap.

namespace EntityThinkQueue
{
struct Entity
{
    byte pad[0x58];
    short slot;
    byte gap[0xf0 - 0x5a];
    unsigned requested;
    unsigned current;
    int queueIndex;
};
struct Globals
{
    byte pad[0x3c];
    unsigned mode;
    byte gap[0x78 - 0x40];
    struct Slots { byte pad[0x40]; unsigned short flags[0x4000]; }* slots;
};
struct Setting { byte pad[0x6c]; int enabled; };
struct Entry { Entity* entity; float time; };
extern "C" Globals* globals_14D4EC368;
extern "C" Setting* queueSetting_1423A81A8;
extern "C" int queueSize_141728110;
extern "C" Entry queue_16953AED0[];
extern "C" void EnableThink_140D641B0(Entity*);
extern "C" void DisableThink_140D64230(Entity*);
extern "C" void SiftDown_140D63D30(int, Entity*, float);
extern "C" void SiftUp_140D63CC0(int, Entity*, float);
extern "C" float NextThinkTime_140D64490(Entity*);
}
using namespace EntityThinkQueue;

// @decomp va=0x140d646b0 symbol=UpdateThinkQueue_140D646B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void UpdateThinkQueue_140D646B0(Entity* entity)
{
    auto* globals = globals_14D4EC368;
    unsigned mode = *static_cast<volatile unsigned*>(&entity->requested);
    if (globals->mode - 1 <= 1 || !queueSetting_1423A81A8->enabled)
        goto forceMode;
    if (mode & ~4u)
    {
        short slot = entity->slot;
        if (slot == -1)
            goto forceMode;
        const auto flags = globals->slots->flags[slot];
        if (static_cast<byte>(flags) & 4)
            goto update;
        if (static_cast<byte>(flags) & 8)
            goto disable;
        // Keep the two slot flag tests as separate branches.
        unsigned checkedFlags;
        _addcarry_u32(0, 0, static_cast<byte>(flags), &checkedFlags);
        if (static_cast<byte>(checkedFlags & 0x50) == 0x50)
            goto disable;
        if (static_cast<byte>(flags & 0xa0) != 0x20)
            goto update;
    disable:
        mode = 0;
    }
    goto update;
forceMode:
    mode = 4;
update:
    if (mode == entity->current)
        return;
    entity->current = mode;
    if (mode & ~4u)
    {
        float time = NextThinkTime_140D64490(entity);
        int index = entity->queueIndex;
        if (index >= 0)
        {
            if (index <= 1 || !(queue_16953AED0[index / 2].time > time))
                return SiftDown_140D63D30(index, entity, time);
        }
        else
        {
            index = queueSize_141728110++;
        }
        return SiftUp_140D63CC0(index, entity, time);
    }
    int index = entity->queueIndex;
    if (index >= 0)
    {
        int last = --queueSize_141728110;
        Entry* tail = &queue_16953AED0[last];
        if (index < last)
        {
            float time = tail->time;
            Entity* moved = tail->entity;
            if (index > 1 && (queue_16953AED0[index / 2].time > time))
                SiftUp_140D63CC0(index, moved, time);
            else
                SiftDown_140D63D30(index, moved, time);
        }
        tail->entity = nullptr;
        tail->time = -1.0f;
        entity->queueIndex = -1;
    }
    if (entity->current == 0)
        return EnableThink_140D641B0(entity);
    return DisableThink_140D64230(entity);
}
} // namespace src_m3

// --- Merged from zqsworld_thinktime.cpp ---
namespace src_m4 {
// Schedule the next think from the nearest active player and the entity radius.

namespace ThinkTime
{
struct Vector { float x, y, z; };
struct Entity
{
    void** methods;
    byte pad[0xd8 - 8];
    unsigned short localFlags;
    byte gap[0xf4 - 0xda];
    int mode;
    byte gap2[0x230 - 0xf8];
    unsigned transformFlags;
    unsigned queueFlags;
    byte gap3[0x450 - 0x238];
    Vector origin;
    byte gap4[0xad0 - 0x45c];
    float radius;
};
struct Player
{
    byte pad[0x6300];
    int state;
};
struct Slots { byte pad[0x3c040]; Player* players[0x4000]; };
struct Globals
{
    byte pad[0x10];
    float time;
    byte gap[0x34 - 0x14];
    int maxPlayers;
    byte gap2[0x78 - 0x38];
    Slots* slots;
};
struct Setting { byte pad[0x68]; float value; };

extern "C" Globals* globals_14D4EC368;
extern "C" Setting* nearDistance_14241D088;
extern "C" Setting* mediumDistance_14241CDC8;
extern "C" Setting* farDistance_14241D4D8;
extern "C" Setting* distanceBias_14241D808;
extern "C" Setting* speed_1423CAFC8;
extern "C" Setting* intervalBias_1423DB598;
extern "C" void EnableThink_140D641B0(Entity*);
extern "C" void DisableThink_140D64230(Entity*);
extern "C" float Radius_140D642B0(Entity*);
extern "C" void UpdateTransform_140D00790(Entity*);
extern "C" Vector* GetPlayerPosition_140BE1970(Player*, Vector*, bool);

static FORCEINLINE float Min(float left, float right)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(left), _mm_set_ss(right)));
}
}
using namespace ThinkTime;

// @decomp va=0x140d64490 symbol=NextThinkTime_140D64490 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE float NextThinkTime_140D64490(Entity* entity)
{
    float threshold;
    switch (entity->mode)
    {
    case 1: threshold = nearDistance_14241D088->value; break;
    case 2: threshold = mediumDistance_14241CDC8->value; break;
    case 3: threshold = farDistance_14241D4D8->value; break;
    default: threshold = 0.0f; break;
    }
    // Keep the networked field address available for the change notification.
    u64 flagsAddress;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(&entity->queueFlags), &flagsAddress);
    auto* flagsPointer = reinterpret_cast<unsigned*>(flagsAddress);
    unsigned& flags = *flagsPointer;
    bool enabled = (static_cast<byte>(flags >> 27) & 1) != 0;
    if (!enabled)
        threshold += distanceBias_14241D808->value;
    float closest = FLT_MAX;
    Globals* globals = globals_14D4EC368;
    int limit = globals->maxPlayers;
    int index = 1;
    if (limit >= index)
    {
        do
        {
            // Retain the slot lookup bounds check separately from the loop bound.
            unsigned checkedLimit;
            _addcarry_u32(0, 0, static_cast<unsigned>(limit), &checkedLimit);
            if (index > 0 && index <= static_cast<int>(checkedLimit) && short(index) != -1)
            {
                Player* player = globals->slots->players[short(index)];
                if (player && player->state != 2)
                {
                    Vector position;
                    GetPlayerPosition_140BE1970(player, &position, true);
                    if (static_cast<byte>(entity->transformFlags >> 11) & 1)
                        UpdateTransform_140D00790(entity);
                    float x = entity->origin.x - position.x;
                    float y = entity->origin.y - position.y;
                    globals = globals_14D4EC368;
                    closest = Min(closest, y * y + x * x);
                }
            }
            limit = globals->maxPlayers;
            ++index;
        } while (index <= limit);
    }
    float radius = (entity->localFlags & 0x80) ? entity->radius : Radius_140D642B0(entity);
    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(closest))) - radius;
    float speed = speed_1423CAFC8->value;
    float interval = float(fabs(double(distance - threshold))) / speed + intervalBias_1423DB598->value;
    if (enabled)
        interval = Min(interval, (distance - 16.0f) / speed);
    if (distance > threshold)
        EnableThink_140D641B0(entity);
    else
        DisableThink_140D64230(entity);
    unsigned filtered = flags & ~(1u << 28);
    if (flags != filtered)
    {
        auto* owner = reinterpret_cast<Entity*>(flagsAddress - offsetof(Entity, queueFlags));
        const auto notify = reinterpret_cast<void (*)(Entity*, unsigned*)>(owner->methods[0x6f8 / 8]);
        notify(owner, &flags);
        flags = filtered;
    }
    return globals_14D4EC368->time + interval;
}
} // namespace src_m4
