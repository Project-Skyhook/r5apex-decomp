// @decomp-flags /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cmath>
#include <math.h>

// --- Merged from sw2_ambient_segment_large.cpp ---
namespace src_u0 {
// Server set ambient segment.

namespace ServerLocalOrigin
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x1c];
    float frameTime;
    u8 gap[12];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

struct Vector { float x, y, z; };

}
using namespace ServerLocalOrigin;
static FORCEINLINE bool Finite(float f)
{
    return (*reinterpret_cast<unsigned*>(&f) & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool Valid_1401F9060(const Vector* pos)
{
    return Finite(pos->x) && Finite(pos->y) && Finite(pos->z);
}

extern "C" void SetAbs_140D01340(u8*, const Vector*);
extern "C" void Error_1408DDB70(const char*, ...);

// @decomp va=0x140cbdde0 symbol=SetAmbientSegment_140CBDDE0 status=cleaned name=SetAmbientSegment subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAmbientSegment_140CBDDE0(u8* entity, const Vector* start, const Vector* end)
{
    if (!Valid_1401F9060(start) || !Valid_1401F9060(end))
    {
        Error_1408DDB70("Invalid line segment endpoints specified for AmbientGeneric. At least one component was infinite.");
        return;
    }
    NetworkStateChanged(entity);
    entity[0xb21] = true;
    SetAbs_140D01340(entity, start);
    NetworkStateChanged(entity);
    Vector& endpoint = *reinterpret_cast<Vector*>(entity + 0xb14);
    endpoint.x = end->x;
    endpoint.y = end->y;
    endpoint.z = end->z;
}
} // namespace src_u0

// --- Merged from sw2_apply_radius_large.cpp ---
namespace src_u1 {
// Server apply radius.

namespace
{
struct Entity;
struct Vector { float x, y, z; };
struct Source { int type; int id; };
struct Effects
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual int Lookup(bool, const char*, int, void*) = 0;
};
struct Settings
{
    byte pad[0xa8];
    char effect[0x60];
    float force;
    int flags;
    int type;
};
extern "C" Effects* g_Effects_14D4EC398;
extern "C" Settings* GetSettings_140C38C30(int);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void ApplyRadius_140D48BA0(const Vector*, Entity*, Entity*, float, float, float, float,
                                      int, Entity*, float, const Source*, int);

}

// @decomp va=0x140d49ae0 symbol=ApplyRadius_140D49AE0 status=cleaned name=ApplyRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyRadius_140D49AE0(const Vector* origin, Entity* attacker, Entity* inflictor,
    float damage, float outerDamage, float innerRadius, float outerRadius, int flags, Entity* ignore,
    float force, int type, int id, const char* effect)
{
    if (innerRadius < 0.0f)
        return Error_1408DDB70("innerRadius must be greater than or equal to 0");
    if (outerRadius <= 0.0f)
        return Error_1408DDB70("outerRadius must be greater than 0");
    if (innerRadius > outerRadius)
        return Error_1408DDB70("innerRadius must be less than or equal to outerRadius");
    Source source = {type, id};
    int index = -1;
    if (effect && *effect)
        index = g_Effects_14D4EC398->Lookup(true, effect, -1, nullptr);
    ApplyRadius_140D48BA0(origin, attacker, inflictor, damage, outerDamage, innerRadius, outerRadius,
                          flags, ignore, force, &source, index);
}
} // namespace src_u1

// --- Merged from sw2_beam_think_large.cpp ---
namespace src_u2 {
// Server beam think.

namespace EnvBeam
{
struct Time { byte pad[0x10]; float current; };
struct Entity
{
    void** table;
    byte pad[0x78 - 8];
    const char* classname;

    template<int offset> bool Query()
    {
        return reinterpret_cast<bool (*)(Entity*)>(table[offset / 8])(this);
    }
};
struct Beam
{
    byte pad[0xb1c];
    float lastFire, damage;
    byte gap[0xc18 - 0xb24];
    int trigger;
    alignas(8) byte output[64];
};
struct Filter { void* table; int flags; void* skip; void* extra; int group; };
struct TraceFilter { void* table; int flags; };
struct Ray { byte data[0x50]; void* extra; byte tail[16]; };
struct Query { byte data[0x6c]; int flags; byte rest[0xa0]; };
struct Trace { byte data[0x30]; float fraction; byte gap[0x2c]; Entity* hit; byte rest[0x118]; };
struct Engine
{
    virtual void Cast(Query*, Filter*) = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void TraceRay(Ray*, int, TraceFilter*, Trace*) = 0;
};
struct Vector;
extern Time* globals;
extern const char* worldName;
extern Engine* engine;
extern byte simple[], all[], entities[], base[];
extern Vector* End_140B6EA80(Beam*);
extern Vector* Start_140B6E9B0(Beam*);
extern void Init_140258CD0(Query*, Vector*, Vector*, int);
extern void Damage_140B6F650(Beam*, Query*);
extern void Sparks_140B6F2D0(Beam*);
extern void InitRay_1401D1EB0(Ray*, Vector*, Vector*);
extern void Fire_140D0D600(void*, Entity*, Beam*, float);
extern void Think_140B5CEC0(Beam*, float, const char*);

// @decomp va=0x140d418a0 symbol=BeamThink_140D418A0 status=cleaned name=BeamThink subsys=server_and_world
extern "C" void BeamThink_140D418A0(Beam* beam)
{
    alignas(16) Query query;
    if (beam->damage > 0 && globals->current >= beam->lastFire + 0.1)
    {
        Vector* end = End_140B6EA80(beam);
        Vector* start = Start_140B6E9B0(beam);
        Filter filter;
        filter.table = simple;
        filter.flags = 0;
        filter.skip = nullptr;
        filter.group = 0;
        filter.extra = nullptr;
        Init_140258CD0(&query, start, end, 0x200420b);
        query.flags |= 1;
        engine->Cast(&query, &filter);
        Damage_140B6F650(beam, &query);
    }
    else
        Sparks_140B6F2D0(beam);

    if (beam->trigger)
    {
        Trace tr;
        alignas(16) Ray ray;
        ray.extra = nullptr;
        InitRay_1401D1EB0(&ray, Start_140B6E9B0(beam), End_140B6EA80(beam));
        TraceFilter filter;
        if (beam->trigger == 4)
        {
            filter.table = all;
            filter.flags = 0;
            engine->TraceRay(&ray, 0x46404033, &filter, &tr);
        }
        else
        {
            filter.table = entities;
            filter.flags = 0;
            engine->TraceRay(&ray, 0x46404033, &filter, &tr);
        }
        filter.table = base;
        Entity* ent;
        if (tr.fraction != 1 && (ent = tr.hit) != nullptr)
        {
            bool fire = false;
            if (beam->trigger != 2 && ent->Query<0x2e8>())
                fire = true;
            if (beam->trigger != 1 && ent->Query<0x230>())
                fire = true;
            if (beam->trigger == 4 && ent->classname == worldName)
                fire = true;
            if (fire)
            {
                Fire_140D0D600(beam->output, tr.hit, beam, 0);
                return;
            }
        }
    }
    Think_140B5CEC0(beam, globals->current, nullptr);
}
}
} // namespace src_u2

// --- Merged from sw2_cascade_keyvalue_large.cpp ---
namespace src_u3 {
// Server CCascadeLight cascade light key value.

namespace CascadeLight
{
struct Globals { byte pad[0x78]; short* flags; };
extern Globals* globals;
struct Vector
{
    float x, y, z;
    bool operator!=(const Vector& rhs) const
    {
        return x != rhs.x || y != rhs.y || z != rhs.z;
    }
};
extern Vector zero;
struct Light
{
    byte pad[0x58];
    short index;
    byte gap[0xb10 - 0x5a];
    Vector direction;
    byte gap2[0xb2b - 0xb1c];
    byte color[4];

    FORCEINLINE void Changed()
    {
        if (index != -1)
            _InterlockedOr16(globals->flags + index + 32, 0x200);
    }

    FORCEINLINE void Set(byte& channel, byte value)
    {
        if (channel != value)
        {
            Changed();
            channel = value;
        }
    }
};
extern int Compare_140466D30(const char*, const char*);
extern void Parse_140C428D0(float*, int, const char*);
extern void AngleVectors_14042C150(const Vector*, Vector*);
extern bool KeyValue_140B5B2E0(Light*, const char*, const char*);

// @decomp va=0x140d462a0 symbol=CascadeLightKeyValue_140D462A0 status=cleaned name=CCascadeLight::vfunc_27 subsys=server_and_world
extern "C" bool CascadeLightKeyValue_140D462A0(Light* light, const char* key, const char* value)
{
    if (!Compare_140466D30(key, "color"))
    {
        float rgba[4];
        Parse_140C428D0(rgba, 4, value);
        light->Set(light->color[0], byte(rgba[0]));
        light->Set(light->color[1], byte(rgba[1]));
        light->Set(light->color[2], byte(rgba[2]));
        light->Set(light->color[3], byte(rgba[3]));
    }
    else if (!Compare_140466D30(key, "angles"))
    {
        Vector angles, dir;
        Parse_140C428D0(&angles.x, 3, value);
        if (!(zero != angles))
            angles = {50, 43, 0};
        AngleVectors_14042C150(&angles, &dir);
        if (dir != light->direction)
        {
            light->Changed();
            light->direction.x = dir.x;
            light->direction.y = dir.y;
            light->direction.z = dir.z;
        }
        return true;
    }
    return KeyValue_140B5B2E0(light, key, value);
}
}
} // namespace src_u3

// --- Merged from sw2_color_spawn_large.cpp ---
namespace src_u4 {
// Server CColorCorrection color correction spawn.

namespace
{
struct Globals { byte pad[0x78]; short* flags; };
extern "C" Globals* g_Globals_14D4EC368;

struct ColorCorrection;
struct Methods
{
    void* slots[24];
    void (*precache)(ColorCorrection*);
};
struct ColorCorrection
{
    Methods* methods;
    byte pad[0x58 - 8];
    short index;
    byte reserved[0x98 - 0x5a];
    struct Think { void (*fn)(ColorCorrection*); byte pad[16]; int tick; int last; };
    Think* contexts;
    byte gap[0x328 - 0xa0];
    byte collision[0x5b4 - 0x328];
    unsigned spawnFlags;
    byte reserved2[0xb2c - 0x5b8];
    bool startDisabled, enabled, master, clientSide;
    byte reserved3[12];
    float weight;

    template<class T>
    FORCEINLINE void Set(T& target, const T& value)
    {
        if (target != value)
        {
            if (index != -1)
                _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
            target = value;
        }
    }
};
extern "C" void SetSolid_140B72690(void*, int);
extern "C" void Finish_140CFA810(ColorCorrection*);
extern "C" int Lookup_140B5CCB0(ColorCorrection*, const char*);
extern "C" int Add_140B5CD50(ColorCorrection*, const char*);
extern "C" void SetTick_140B5D0B0(ColorCorrection*, bool);
extern "C" void FadeIn_140D32AB0(ColorCorrection*);
extern "C" void FadeOut_140D32C50(ColorCorrection*);

static FORCEINLINE void SetThink(ColorCorrection* self, const char* context, void (*fn)(ColorCorrection*))
{
    int index = Lookup_140B5CCB0(self, context);
    if (index == -1)
        index = Add_140B5CD50(self, context);
    self->contexts[index].fn = fn;
    self->contexts[index].tick = -1;
    SetTick_140B5D0B0(self, false);
}
}

// @decomp va=0x140d32800 symbol=ColorCorrectionSpawn_140D32800 status=cleaned name=CColorCorrection::vfunc_23 subsys=server_and_world
extern "C" DECOMP_NOINLINE void ColorCorrectionSpawn_140D32800(ColorCorrection* self)
{
    self->methods->precache(self);
    SetSolid_140B72690(self->collision, 0);
    SetThink(self, "ColorCorrectionFadeInThink", FadeIn_140D32AB0);
    SetThink(self, "ColorCorrectionFadeOutThink", FadeOut_140D32C50);
    if (self->startDisabled)
    {
        self->Set(self->enabled, false);
        self->Set(self->weight, 0.0f);
    }
    else
    {
        self->Set(self->enabled, true);
        self->Set(self->weight, 1.0f);
    }
    self->Set(self->master, (self->spawnFlags & 1) != 0);
    self->Set(self->clientSide, (self->spawnFlags & 2) != 0);
    Finish_140CFA810(self);
}
} // namespace src_u4

// --- Merged from sw2_configured_radius_large.cpp ---
namespace src_u5 {
// Server apply configured radius.

namespace
{
struct Entity;
struct Vector { float x, y, z; };
struct Source { int type; int id; };
struct Effects
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Reserved5() = 0;
    virtual void Reserved6() = 0;
    virtual void Reserved7() = 0;
    virtual int Lookup(bool, const char*, int, void*) = 0;
};
struct Settings
{
    byte pad[0xa8];
    char effect[0x60];
    float force;
    int flags;
    int type;
};
extern "C" Effects* g_Effects_14D4EC398;
extern "C" Settings* GetSettings_140C38C30(int);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void ApplyRadius_140D48BA0(const Vector*, Entity*, Entity*, float, float, float, float,
                                      int, Entity*, float, const Source*, int);

}

// @decomp va=0x140d49c40 symbol=ApplyConfiguredRadius_140D49C40 status=cleaned name=ApplyConfiguredRadius subsys=server_and_world
extern "C" DECOMP_NOINLINE void ApplyConfiguredRadius_140D49C40(int id, const Vector* origin, Entity* attacker,
    Entity* inflictor, float damage, float outerDamage, float innerRadius, float outerRadius, Entity* ignore)
{
    if (innerRadius < 0.0f)
        return Error_1408DDB70("innerRadius must be greater than or equal to 0");
    if (outerRadius <= 0.0f)
        return Error_1408DDB70("outerRadius must be greater than 0");
    if (innerRadius > outerRadius)
        return Error_1408DDB70("innerRadius must be less than or equal to outerRadius");
    Settings* settings = GetSettings_140C38C30(id);
    Source source;
    source.id = id;
    source.type = settings->type;
    int index = -1;
    if (*settings->effect)
        index = g_Effects_14D4EC398->Lookup(true, settings->effect, -1, nullptr);
    ApplyRadius_140D48BA0(origin, attacker, inflictor, damage, outerDamage, innerRadius, outerRadius,
                          settings->flags, ignore, settings->force, &source, index);
}
} // namespace src_u5

// --- Merged from sw2_invalid_map_point_large.cpp ---
namespace src_u6 {
// Server invalid map point.

namespace
{
struct Vector { float x, y, z; };

static FORCEINLINE bool Finite(float f)
{
    return (*reinterpret_cast<unsigned*>(&f) & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool Valid_1401F9060(const Vector* pos)
{
    return Finite(pos->x) && Finite(pos->y) && Finite(pos->z);
}

extern "C" void Error_1408DDB70(const char*, ...);
}

// @decomp va=0x140cb2420 symbol=InvalidMapPoint_140CB2420 status=cleaned name=InvalidMapPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InvalidMapPoint_140CB2420(const Vector* point)
{
    if (Valid_1401F9060(point) &&
        point->x >= -131072.0f && point->x <= 131072.0f &&
        point->y >= -131072.0f && point->y <= 131072.0f &&
        point->z >= -131072.0f && point->z <= 131072.0f)
        return false;
    Error_1408DDB70("Point (%.2f, %.2f, %.2f) is not a valid map coordinate", point->x, point->y, point->z);
    return true;
}
} // namespace src_u6

// --- Merged from sw2_pose_offset_large.cpp ---
namespace src_u7 {
// Server limit pose offset.

namespace PoseOffset
{
struct Header
{
    byte pad[0x134];
    int count;
    byte gap[0x158 - 0x138];
    int included;
    int offset;
    u16 id;
};
struct Model { byte pad[0x60]; int count; };
struct Studio { void* data; Header* header; Model* model; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Cache { void** methods; };
struct Think { byte pad[0x18]; int tick; int flags; };
struct Globals { byte pad[16]; float time; byte gap[0x44 - 20]; float interval; };
struct Entity
{
    byte pad[0x98];
    Think* thinks;
    byte gap[0xde - 0xa0];
    short model;
    byte gap2[0xd38 - 0xe0];
    bool active;
    float values[12];
    float times[12];
    byte gap3[0xfd8 - 0xd9c];
    Studio* studio;
};
extern ModelInfo* models;
extern Globals* globals;
extern Cache* cache;
extern void LockStudio_140B4F170(Entity*);
static FORCEINLINE Studio* GetStudio(Entity* self)
{
    if (!self->studio)
    {
        int model = self->model;
        if (models->GetModel(model))
            LockStudio_140B4F170(self);
    }
    Studio* studio = self->studio;
    if (studio && !studio->header)
        studio = nullptr;
    return studio;
}
static FORCEINLINE int Count(Studio* studio)
{
    if (!studio->model)
        return studio->header ? studio->header->count : 0;
    return studio->model->count;
}

struct Parameter { int name, flags; float start, end, loop; };
extern Parameter* Parameter_14033DD80(Studio*, int);
extern float Hermite_14042F320(float, float, float, float, float);

// @decomp va=0x140cc70c0 symbol=LimitPoseOffset_140CC70C0 status=cleaned subsys=server_and_world
extern "C" float LimitPoseOffset_140CC70C0(Entity* self, int index, float offset, float current)
{
    Studio* studio = GetStudio(self);
    if (!studio || index < 0 || index >= Count(studio))
        return offset;
    Parameter* pose = Parameter_14033DD80(studio, index);
    if (pose->loop != 0 || pose->start == pose->end)
        return offset;

    float low = pose->start;
    float high = pose->end;
    float value = low > current ? low : current;
    value = high < value ? high : value;
    float t = (value + offset - low) / (high - low);
    t = t * 2 - 1;
    float magnitude = float(fabs(double(t)));
    if (magnitude > 0.75f)
    {
        float f = float((magnitude - 0.75) / 1.25);
        if (f < 1)
        {
            float smooth = Hermite_14042F320(0.75f, 1, 0.75f, 0, f);
            t = t > 0 ? smooth : -smooth;
        }
        else
            t = t > 0 ? 1.0f : -1.0f;
    }
    float blend = float((t + 1) * 0.5);
    return (1 - blend)*low + blend*high - value;
}
}
} // namespace src_u7

// --- Merged from sw2_pose_over_time_large.cpp ---
namespace src_u8 {
// Server set pose parameter over time.

namespace PoseParameters
{
struct Header
{
    byte pad[0x134];
    int count;
    byte gap[0x158 - 0x138];
    int included;
    int offset;
    u16 id;
};
struct Model { byte pad[0x60]; int count; };
struct Studio { void* data; Header* header; Model* model; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct Cache { void** methods; };
struct Think { byte pad[0x18]; int tick; int flags; };
struct Globals { byte pad[16]; float time; byte gap[0x44 - 20]; float interval; };
struct Entity
{
    byte pad[0x98];
    Think* thinks;
    byte gap[0xde - 0xa0];
    short model;
    byte gap2[0xd38 - 0xe0];
    bool active;
    float values[12];
    float times[12];
    byte gap3[0xfd8 - 0xd9c];
    Studio* studio;
};
extern ModelInfo* models;
extern Globals* globals;
extern Cache* cache;
extern void LockStudio_140B4F170(Entity*);
extern void Error_1408DDB70(const char*, ...);
extern Model* SetModel_14033DA20(Studio*, Model*);
extern int FindThink_140B5CCB0(Entity*, const char*);
extern int AddThink_140B5CD50(Entity*, const char*);
extern void UpdateThink_140B5D0B0(Entity*, bool);
extern float Pose_1401D4800(Studio*, int, float, float*);
extern const char* Name_140B61E30(Entity*);

static FORCEINLINE Studio* GetStudio(Entity* self)
{
    if (!self->studio)
    {
        int model = self->model;
        if (models->GetModel(model))
            LockStudio_140B4F170(self);
    }
    Studio* studio = self->studio;
    return studio && studio->header ? studio : nullptr;
}
static FORCEINLINE bool HasSequences(Studio* studio)
{
    Header* header = studio->header;
    if (!header->included || studio->model)
        return true;
    Model* model = reinterpret_cast<Model* (*)(Cache*, Header*, u16)>(cache->methods[0x130/8])(cache, header, header->id);
    return SetModel_14033DA20(studio, model) != nullptr;
}
static FORCEINLINE int Count(Studio* studio)
{
    if (!studio->model)
        return studio->header ? studio->header->count : 0;
    return studio->model->count;
}

static FORCEINLINE bool Invalid(float v)
{
    return (*reinterpret_cast<unsigned*>(&v) & 0x7f800000) == 0x7f800000;
}

static FORCEINLINE float Setting(Studio* studio, int parameter, float value)
{
    if (parameter >= 0)
    {
        float setting;
        Pose_1401D4800(studio, parameter, value, &setting);
        return setting;
    }
    return 0;
}

// @decomp va=0x140cc88f0 symbol=SetPoseParameterOverTime_140CC88F0 status=cleaned subsys=server_and_world
extern "C" void SetPoseParameterOverTime_140CC88F0(Entity* self, int parameter, float value, float duration)
{
    Studio* studio = GetStudio(self);
    if (!studio)
        Error_1408DDB70("Entity has no model");
    if (!HasSequences(studio))
        Error_1408DDB70("Entity has no sequences");
    if (parameter < 0 || parameter >= Count(studio) || parameter >= 12)
        Error_1408DDB70("Parameter index invalid.");
    if (Invalid(value))
    {
        Error_1408DDB70("Invalid pose parameter value %g", value);
        return;
    }
    if (!self->active)
    {
        Globals* clock = globals;
        self->active = true;
        int tick = clock->time == -1 ? -1 : int(clock->time / clock->interval + 0.5f);
        int i = FindThink_140B5CCB0(self, "PPOT");
        if (i == -1)
            i = AddThink_140B5CD50(self, "PPOT");
        if (self->thinks[i].tick != tick)
            self->thinks[i].tick = tick;
        UpdateThink_140B5D0B0(self, tick != -1);
    }

    studio = GetStudio(self);
    if (studio)
    {
        float setting = Setting(studio, parameter, value);
        float end = duration + globals->time;
        self->values[parameter] = setting;
        self->times[parameter] = end;
    }
    else
        Error_1408DDB70("Entity \"%s\" has no model; can't set pose parameter over time", Name_140B61E30(self));
}
}
} // namespace src_u8

// --- Merged from sw2_reset_animating_large.cpp ---
namespace src_u9 {
// Server reset animating.

namespace ResetAnimation
{
struct Globals { byte pad[0x78]; short* flags; };
extern Globals* globals;
struct Header { byte pad[0x16c]; float fadeDistance; };
struct Studio { void* data; Header* hdr; };
struct ModelInfo
{
    virtual void Reserved() = 0;
    virtual void* Model(int) = 0;
};
extern ModelInfo* models;
struct Cache { byte data[0x15a0]; ~Cache(); };
struct Animating
{
    void** methods;
    byte pad[0x58 - 8];
    short index;
    byte gap[0xde - 0x5a];
    short modelIndex;
    byte gap2[0x5bc - 0xe0];
    float fadeOverride;
    float scale;
    float fadeDistance;
    byte gap3[0xb2c - 0x5c8];
    int skin;
    short skinMod;
    int body;
    int camoIndex;
    byte gap4[0xb60 - 0xb3c];
    byte animation[0xce8 - 0xb60];
    Cache* cache;
    byte gap5[0xdb0 - 0xcf0];
    void* boneData;
    byte gap6[0xf2c - 0xdb8];
    int attachments[3];
    byte gap7[0xfd8 - 0xf38];
    Studio* studio;

    template<typename T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(globals->flags + index + 32, 0x200);
            field = value;
        }
    }
};
extern void Release_1401D2240(void*);
extern void LoadStudio_140B4F170(Animating*);
extern void Reset_140C2F740(void*);
extern void QueueAnimating_140CCCCA0(Animating*);

// @decomp va=0x140cc9790 symbol=ResetAnimating_140CC9790 status=cleaned name=ResetAnimating subsys=server_and_world
extern "C" void ResetAnimating_140CC9790(Animating* self)
{
    Release_1401D2240(self->boneData);
    self->attachments[0] = -1;
    self->attachments[1] = -1;
    self->boneData = nullptr;
    self->attachments[2] = -1;
    self->Set(self->body, 0);
    self->Set(self->skin, 0);
    self->Set(self->skinMod, short(0));
    self->Set(self->camoIndex, -1);
    reinterpret_cast<void (*)(Animating*)>(self->methods[0x910/8])(self);
    if (!self->studio && models->Model(self->modelIndex))
        LoadStudio_140B4F170(self);
    Studio* studio = self->studio;
    if (studio && studio->hdr)
    {
        if (self->cache)
        {
            delete self->cache;
            self->cache = nullptr;
        }
        if (self->fadeOverride <= 0)
            self->Set(self->fadeDistance, studio->hdr->fadeDistance);
    }
    Reset_140C2F740(self->animation);
    QueueAnimating_140CCCCA0(self);
}
}
} // namespace src_u9

// --- Merged from sw2_set_angles_large.cpp ---
namespace src_u10 {
// Server set angles.

namespace ServerLocalAngles
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x1c];
    float frameTime;
    u8 gap[12];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

struct Vector { float x, y, z; };

extern "C" void Invalidate_140B5DFD0(u8*, int);
}
using namespace ServerLocalAngles;

// @decomp va=0x140d02300 symbol=SetAngles_140D02300 status=cleaned name=SetAngles subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetAngles_140D02300(u8* entity, const Vector* value)
{
    Vector local = *value;
    Vector& angles = *reinterpret_cast<Vector*>(entity + 0x560);
    if (local.x != angles.x || local.y != angles.y || local.z != angles.z)
    {
        Invalidate_140B5DFD0(entity, 2);
        // Each component notifies the network state independently.
        NetworkStateChanged(entity);
        NetworkStateChanged(entity);
        NetworkStateChanged(entity);
        angles.x = value->x;
        angles.y = value->y;
        angles.z = value->z;
        *reinterpret_cast<float*>(entity + 0x84) = g_entityList->time;
    }
}
} // namespace src_u10

// --- Merged from sw2_set_transform_large.cpp ---
namespace src_u11 {
// Server set local transform.

namespace ServerLocalOrigin
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x1c];
    float frameTime;
    u8 gap[12];
    int tick;
    u8 reserved3[0x34];
    short* flags;
};

extern EntityList* g_entityList; // 0x14d4ec368

static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(g_entityList->flags + (short)index + 32, 0x200);
}

struct Vector { float x, y, z; };

extern "C" void Invalidate_140B5DFD0(u8*, int);
}
using namespace ServerLocalOrigin;


extern "C" void OriginChanged_140D028A0(u8*);

static FORCEINLINE bool Finite(float f)
{
    return (*reinterpret_cast<unsigned*>(&f) & 0x7f800000) != 0x7f800000;
}

static DECOMP_NOINLINE bool Valid_1401F9060(const Vector* pos)
{
    return Finite(pos->x) && Finite(pos->y) && Finite(pos->z);
}

// @decomp va=0x140d02400 symbol=SetLocalTransform_140D02400 status=cleaned name=SetLocalTransform subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLocalTransform_140D02400(u8* entity, const Vector* position, const Vector* value)
{
    if (!Valid_1401F9060(position))
        return;
    int dirty = 0;
    {
        Vector local = *position;
        Vector& origin = *reinterpret_cast<Vector*>(entity + 0x554);
        if (local.x != origin.x || local.y != origin.y || local.z != origin.z)
        {
            dirty |= 1;
            NetworkStateChanged(entity);
            NetworkStateChanged(entity);
            origin.x = position->x;
            origin.y = position->y;
            origin.z = position->z;
            *reinterpret_cast<float*>(entity + 0x84) = g_entityList->time;
            OriginChanged_140D028A0(entity);
        }
    }
    Vector local = *value;
    Vector& angles = *reinterpret_cast<Vector*>(entity + 0x560);
    if (local.x != angles.x || local.y != angles.y || local.z != angles.z)
    {
        dirty |= 2;
        // Each component notifies the network state independently.
        NetworkStateChanged(entity);
        NetworkStateChanged(entity);
        NetworkStateChanged(entity);
        angles.x = value->x;
        angles.y = value->y;
        angles.z = value->z;
        *reinterpret_cast<float*>(entity + 0x84) = g_entityList->time;
    }
    if (dirty)
        Invalidate_140B5DFD0(entity, dirty);
}
} // namespace src_u11

// --- Merged from sw3_brush_spawn_large.cpp ---
namespace src_u12 {
// Server CFuncBrush helper: spawn func brush.
namespace BrushSpawn
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct ConVar { char pad[0x6c]; int value; };
extern ConVar* g_BrushCollision_14241F0A8;
struct Collision { char pad[0x28]; int flags; char gap[0x10]; float radius; };
struct Brush;
extern void SetSolid_140B72690(Collision*, int);
extern void SetSolidFlags_140B72A90(Collision*, int);
extern void SetModel_140B61AB0(Brush*, const char*);
extern void Disable_140D6AC70(Brush*);
extern void Init_140B5DB50(Brush*);
extern void Queue_140D649B0(Brush*);
struct Brush
{
    struct Methods { void* slots[0x6f8/8]; void (*Changed)(Brush*, void*); };
    Methods* methods;
    char pad[0x50];
    short index;
    char pad1[0x68 - 0x5a];
    const char* model;
    char pad2[0xe8 - 0x70];
    int sizeClass;
    char pad3[0x230 - 0xec];
    int flags, effects;
    void* parent;
    char pad4[0x328 - 0x240];
    Collision collision;
    char pad5[0x478 - 0x368];
    void* child;
    char pad6[0x20];
    int options;
    char pad7[0x5bc - 0x4a4];
    float maxDistance;
    float fade;
    float distance;
    char pad8[0xb10 - 0x5c8];
    int solidity, disabled;
    template<class T> void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            field = value;
        }
    }
    void SetSize(int value)
    {
        if (sizeClass != value)
        {
            sizeClass = value;
            Queue_140D649B0(this);
        }
    }
};
}
using namespace BrushSpawn;

// @decomp va=0x140d6a8d0 symbol=SpawnFuncBrush status=cleaned name=CFuncBrush::vfunc_23 subsys=server_and_world
extern "C" void SpawnFuncBrush(Brush* self)
{
    self->maxDistance = 1000000.0f;
    self->Set(self->distance, 1000000.0f);
    Collision* collision = &self->collision;
    SetSolid_140B72690(collision, 1);
    self->flags |= 0x40000;
    _ReadWriteBarrier();
    self->Set(self->options, self->options | 1);
    if (self->solidity == 1)
        SetSolidFlags_140B72A90(collision, collision->flags | 4);
    if (g_BrushCollision_14241F0A8->value)
        SetSolidFlags_140B72A90(collision, collision->flags | 0x1000);
    SetModel_140B61AB0(self, self->model ? self->model : "");
    if (self->disabled)
        Disable_140D6AC70(self);
    if (!self->parent || !self->child)
    {
        int effects = self->effects | 0x200000;
        if (self->effects != effects)
        {
            self->methods->Changed(self, &self->effects);
            self->effects = effects;
        }
    }
    SetSolidFlags_140B72A90(collision, collision->flags | 0x10000);
    Init_140B5DB50(self);
    if (self->collision.radius < 32.0f)
        self->SetSize(2);
    else if (self->collision.radius < 200.0f)
        self->SetSize(3);
}
} // namespace src_u12

// --- Merged from sw3_camera_targets_large.cpp ---
namespace src_u13 {
// Server check camera targets.
namespace CameraTargets
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
struct Vector { float x, y, z; };
struct Globals { char pad[16]; float time; };
extern Globals* gpGlobals_14D4EC368;
extern void Reset_140DD42F0(Entity*);
extern void SetThink_140B5CEC0(Entity*, float, void*);
extern void Calculate_140D00790(Entity*);
extern void* Move_14119E100(void*, const void*, size_t);
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value & 65535];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Entity
{
    struct Methods { void* pad[0x2e8/8]; bool (*IsPlayer)(Entity*); };
    Methods* methods;
    char pad[0x230 - 8];
    unsigned flags;
    char gap[0x450 - 0x234];
    Vector origin;
    char gap2[0xb1c - 0x45c];
    float maxDistanceSquared;
    Handle* targets;
    __int64 capacity, growth;
    int count;
    Output onLeave;
    const Vector& Origin()
    {
        if (static_cast<unsigned char>(flags >> 11) & 1)
            Calculate_140D00790(this);
        return origin;
    }
    void Remove(int index)
    {
        __int64 n = count - index - 1;
        if (n > 0)
            Move_14119E100(targets + index, targets + (index + 1), n * sizeof(Handle));
        --count;
    }
};
}
using namespace CameraTargets;

// @decomp va=0x140deabf0 symbol=CheckCameraTargets status=cleaned name=CheckCameraTargets subsys=server_and_world
extern "C" void CheckCameraTargets(Entity* self)
{
    for (int i = self->count - 1; i >= 0; --i)
    {
        Entity* target = self->targets[i].Get();
        if (target && target->methods->IsPlayer(target))
        {
            const Vector& a = self->Origin();
            const Vector& b = target->Origin();
            float x = b.x - a.x;
            float y = b.y - a.y;
            float z = b.z - a.z;
            if (x*x + y*y + z*z > self->maxDistanceSquared)
            {
                Reset_140DD42F0(target);
                self->Remove(i);
                Variant value;
                Fire_140D0D140(&self->onLeave, value, self, target, 0.0f);
            }
        }
    }
    if (self->count)
        SetThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 0.1f, nullptr);
}
} // namespace src_u13

// --- Merged from sw3_clear_target_offset_large.cpp ---
namespace src_u14 {
// Server clear player target offset.
namespace PlayerTargetReset
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Vector { float x, y, z; };
extern Vector g_Zero_167215060;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x6bfc - 0x5a];
    Handle target;
    Vector offset;
    float time;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
}
using namespace PlayerTargetReset;

// @decomp va=0x140dd42f0 symbol=ClearPlayerTargetOffset status=cleaned name=ClearPlayerTargetOffset subsys=server_and_world
extern "C" void ClearPlayerTargetOffset(Player* self)
{
    if (self->target.Get())
    {
        self->Changed();
        self->target.value = ~0u;
    }
    if (self->time != 0)
    {
        self->Changed();
        self->time = 0;
    }
    const Vector& zero = g_Zero_167215060;
    if (zero.x != self->offset.x || zero.y != self->offset.y || zero.z != self->offset.z)
    {
        self->Changed();
        self->offset.x = zero.x;
        self->offset.y = zero.y;
        self->offset.z = zero.z;
    }
}
} // namespace src_u14

// --- Merged from sw3_collision_values_large.cpp ---
namespace src_u15 {
// Server set collision value.

namespace CollisionFloat
{
struct Entity;
struct Collision
{
    void* table;
    Entity* owner;
    byte pad[0x20];
    bool dirty;
};
struct Entity
{
    void** table;
    byte pad[0x50];
    short index;
    byte gap[0x230 - 0x5a];
    u32 flags;
    byte gap2[0x328 - 0x234];
    Collision collision;
    byte gap3[0xd10 - 0x360];
    float values[3];
};

extern void Refresh_140B75390(Collision*);

static FORCEINLINE void Update(Collision* collision)
{
    Entity* owner = collision->owner;
    int index = u16(owner->index);
    if ((short(index) != -1 && index != 0) || (byte(owner->flags >> 9) & 1))
    {
        collision->dirty = true;
        Refresh_140B75390(collision);
    }
}
template<int Slot, int Offset>
static FORCEINLINE void Set(float* field, float value)
{
    Entity* owner = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(field) - Offset);
    if (*field != value)
    {
        using Change = void (*)(Entity*, float*);
        reinterpret_cast<Change>(owner->table[Slot / 8])(owner, field);
        *field = value;
    }
}
}
using namespace CollisionFloat;

// @decomp va=0x140def050 symbol=SetCollisionValue_140DEF050 status=cleaned name=SetCollisionValue subsys=server_and_world
extern "C" void SetCollisionValue_140DEF050(Entity* self, float value)
{
    Set<0x908, 0xd10>(&self->values[0], value);
    Update(&self->collision);
}

// @decomp va=0x140def0d0 symbol=SetCollisionValue_140DEF0D0 status=cleaned name=SetCollisionValue subsys=server_and_world
extern "C" void SetCollisionValue_140DEF0D0(Entity* self, float value)
{
    Set<0x920, 0xd14>(&self->values[1], value);
    Update(&self->collision);
}

// @decomp va=0x140def150 symbol=SetCollisionValue_140DEF150 status=cleaned name=SetCollisionValue subsys=server_and_world
extern "C" void SetCollisionValue_140DEF150(Entity* self, float value)
{
    Set<0x938, 0xd18>(&self->values[2], value);
    Update(&self->collision);
}
} // namespace src_u15

// --- Merged from sw3_detach_linked_large.cpp ---
namespace src_u16 {
// Server detach linked player.
namespace PlayerDetachParent
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x2f8 - 0x5a];
    int type, attachment;
    char gap2[0x1704 - 0x300];
    int mode;
    float time;
    char gap3[2];
    bool blocked;
    char gap4[0x633c - 0x170f];
    Handle owner;
    char gap5[0x6914 - 0x6340];
    int state;
    char gap6[0x6d44 - 0x6918];
    bool enabled, linked;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
    template<class T>
    void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
};
extern void Reset_140DC5320(Player*, bool);
extern void Update_140B55190(Player*, bool);
extern void Release_140B468C0(Entity*);
extern void Detach_140F937B0(Entity*);
extern void SetParent_140CE6680(Player*, Entity*, int, int);
extern void Finish_140DDCF50(Player*);
}
using namespace PlayerDetachParent;

// @decomp va=0x140ddc5d0 symbol=DetachLinkedPlayer status=cleaned name=DetachLinkedPlayer subsys=server_and_world
extern "C" void DetachLinkedPlayer(Player* self, bool keep)
{
    Reset_140DC5320(self, keep);
    if (!keep)
    {
        if (!self->blocked)
        {
            bool sameTime = self->time == -1;
            if (self->mode || !sameTime)
            {
                self->Set(self->mode, 0);
                self->Set(self->time, -1.0f);
                Update_140B55190(self, false);
            }
        }
        Entity* owner = self->owner.Get();
        if (owner)
        {
            Detach_140F937B0(owner);
        }
    }
    self->Set(self->enabled, false);
    self->Set(self->linked, false);
    int attachment = 0;
    if (!self->type)
        attachment = self->attachment;
    SetParent_140CE6680(self, nullptr, 0, attachment);
    Finish_140DDCF50(self);
    self->Changed();
    self->state = 0;
}
} // namespace src_u16

// --- Merged from sw3_enter_observer_mode_large.cpp ---
namespace src_u17 {
// Server enter observer mode.
namespace ObserverEnter
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    template<class T = int>
    __forceinline Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? T(65535) : T(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Collision { char pad[0x28]; unsigned flags; };
struct State
{
    struct Methods { void (*Changed)(State*, int*); };
    Methods* methods;
    int mode;
};
struct Entity
{
    struct Methods
    {
        void* gap[0x230/8];
        bool (*IsNPC)(Entity*);
        void* gap2[(0x6f8 - 0x238)/8];
        void (*FlagsChanged)(Entity*, int*);
        void* gap3[2];
        void (*GroundChanged)(Entity*, Handle*);
    };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0x234 - 0x5a];
    int flags;
    char gap3[0x308 - 0x238];
    unsigned char moveType;
    char gap4[0x328 - 0x309];
    Collision collision;
    char gap5[0x3c4 - 0x354];
    Handle ground;
    char gap6[0x4a8 - 0x3c8];
    int status;
    char gap7[0x16cc - 0x4ac];
    Handle weapons[3];
    char gap8[0x5a90 - 0x16d8];
    State state;
    char gap9[0x65f0 - 0x5aa0];
    int action;
    __forceinline void RemoveFlags(int mask)
    {
        int next = flags & ~mask;
        if (flags != next)
        {
            methods->FlagsChanged(this, &flags);
            flags = next;
        }
    }
    template<class T>
    __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

extern void Holster_141008170(Entity*, bool);
extern void SetMoveType_140CFA4A0(Entity*, int, int);
extern void Unlink_140BCC980(Entity*, Entity*);
extern void Link_140BCC7B0(Entity*, Entity*);
extern void Notify_140E8FCA0(Entity*, Entity*);
extern void SetMode_140DBCB00(Entity*, int);
extern void CollisionFlags_140B72A90(Collision*, unsigned);
inline void MakeNonSolid(Collision* collision)
{
    CollisionFlags_140B72A90(collision, collision->flags | 4);
}
}
using namespace ObserverEnter;

// @decomp va=0x140dbc760 symbol=EnterObserverMode status=cleaned name=EnterObserverMode subsys=server_and_world
extern "C" bool EnterObserverMode(Entity* self, int mode)
{
    for (Handle& weapon : self->weapons)
        if (Entity* entity = weapon.Get())
            Holster_141008170(entity, false);
    SetMoveType_140CFA4A0(self, 2, 0);
    if (self->ground.Get())
    {
        if (self->moveType == 12)
            SetMoveType_140CFA4A0(self, 2, 0);
        Entity* ground = self->ground.Get();
        if (self->ground.Get<unsigned>())
        {
            self->methods->GroundChanged(self, &self->ground);
            self->ground.value = ~0u;
        }
        Unlink_140BCC980(self, ground);
        if (!ground)
            Link_140BCC7B0(nullptr, self);
        if (self->methods->IsNPC(self))
            Notify_140E8FCA0(self, nullptr);
        self->RemoveFlags(1);
    }
    self->RemoveFlags(2);
    self->Set(self->action, 0);
    MakeNonSolid(&self->collision);
    SetMode_140DBCB00(self, mode);
    if (self->state.mode != 4)
    {
        self->state.methods->Changed(&self->state, &self->state.mode);
        self->state.mode = 4;
    }
    self->Set(self->status, 0);
    self->Set(self->status, self->status + 1);
    return true;
}
} // namespace src_u17

// --- Merged from sw3_gib_wait_till_land_large.cpp ---
namespace src_u18 {
// Server gib wait till land.
namespace GibThink
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Entity;
struct Entry { Entity* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    template<class T = int>
    __forceinline Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? T(65535) : T(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct Collision { char pad[0x28]; unsigned flags; };
struct Entity
{
    void* methods;
    char gap[0x30];
    void (*think)(Entity*);
    char network[0x18];
    short index;
    char gap2[0xdd - 0x5a];
    unsigned char renderMode;
    char gap3[5];
    unsigned char alpha;
    char gap4[0x230 - 0xe4];
    unsigned flags;
    char gap5[0x308 - 0x234];
    unsigned char moveType;
    char gap6[0x328 - 0x309];
    Collision collision;
    char gap7[0x3dc - 0x354];
    Vector velocity;
    char gap8[0x11f8 - 0x3e8];
    float life;
    int unused;
    Handle sprite;
    template<class T>
    __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};

struct Random
{
    struct Methods { void* pad[2]; float (*Float)(Random*, float, float); };
    Methods* methods;
};
extern Random g_Random_14241D000;
extern Vector g_Zero_167215060, g_Angles_167215070;
extern bool InWorld_140CF95F0(Entity*);
extern void Remove_140E37010(void*);
extern void Calc_140D00F10(Entity*);
extern void CollisionFlags_140B72A90(Collision*, unsigned);
extern void Angular_140D026B0(Entity*, const Vector&);
extern void Think_140B5CEC0(Entity*, float, const char*);
extern void Fade_140D04200(Entity*);
extern void SpriteFade_140C305F0(void*, float);
extern char g_EntityType_142895798, g_SpriteType_142896B18;
extern void* DynamicCast_14119FA5C(Entity*, int, void*, void*, int);
inline void MakeNonSolid(Collision* collision)
{
    CollisionFlags_140B72A90(collision, collision->flags | 4);
}
}
using namespace GibThink;

// @decomp va=0x140d631c0 symbol=GibWaitTillLand status=cleaned name=GibWaitTillLand subsys=server_and_world
extern "C" void GibWaitTillLand(Entity* self)
{
    if (!InWorld_140CF95F0(self))
    {
        if (self)
            Remove_140E37010(self->network);
        return;
    }
    unsigned char dirty = self->flags >> 12;
    _ReadWriteBarrier();
    if (dirty & 1)
        Calc_140D00F10(self);
    if (g_Zero_167215060.x == self->velocity.x && g_Zero_167215060.y == self->velocity.y && g_Zero_167215060.z == self->velocity.z)
    {
        self->Set(self->alpha, (unsigned char)255);
        self->Set(self->renderMode, (unsigned char)2);
        if (self->moveType != 7)
            MakeNonSolid(&self->collision);
        Angular_140D026B0(self, g_Angles_167215070);
        Think_140B5CEC0(self, gpGlobals_14D4EC368->time + self->life, nullptr);
        self->think = Fade_140D04200;
        if (self->sprite.Get())
        {
            void* sprite = DynamicCast_14119FA5C(self->sprite.Get<unsigned>(), 0, &g_EntityType_142895798, &g_SpriteType_142896B18, 0);
            if (sprite)
            {
                if (self->life == 0)
                    self->life = g_Random_14241D000.methods->Float(&g_Random_14241D000, 1, 3);
                SpriteFade_140C305F0(sprite, self->life);
            }
        }
    }
    else
        Think_140B5CEC0(self, gpGlobals_14D4EC368->time + 0.5f, nullptr);
}
} // namespace src_u18

// --- Merged from sw3_move_done_large.cpp ---
namespace src_u19 {
// Server CFuncMoveLinear helper: move linear done.
namespace LinearMotion
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() = default;

    void Assign(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
struct Entity;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, const Variant&, Entity*, Entity*, float);
struct Vector
{
    float x, y, z;
    bool operator==(const Vector& other) const { return x == other.x && y == other.y && z == other.z; }
};
struct Entity
{
    char pad[0x30];
    void (*onDone)(Entity*);
    void (*think)(Entity*);
    char gap[0x18];
    short index;
    char gap2[0x43c - 0x5a];
    float moveDoneTime;
    char gap3[0x554 - 0x440];
    Vector origin;
    char gap4[0xb20 - 0x560];
    Vector start, end;
    char gap5[0xb64 - 0xb38];
    Vector destination, angles;
    int mode;
    char gap6[0xbc8 - 0xb80];
    Output onOpen, onClose;
};
struct Edicts { char pad[0x40]; short flags[16384]; };
struct Globals { char pad[0x10]; float time; char gap[0x78 - 0x14]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
extern Vector g_Zero_167215060, g_NoAngles_167215070;
extern void StopSound_140D53230(Entity*);
extern void SetThink_140B5CEC0(Entity*, float, void*);
extern void SetAngles_140D02300(Entity*, const Vector&);
extern void SetAngularVelocity_140D026B0(Entity*, const Vector&);
extern void SetOrigin_140D02110(Entity*, const Vector&);
extern void SetVelocity_140D01D90(Entity*, const Vector&);
extern void UpdateMove_140B5D130(Entity*);
}
using namespace LinearMotion;

// @decomp va=0x140d53290 symbol=MoveLinearDone status=cleaned name=CFuncMoveLinear::vfunc_43 subsys=server_and_world
extern "C" void MoveLinearDone(Entity* self)
{
    self->think = StopSound_140D53230;
    SetThink_140B5CEC0(self, gpGlobals_14D4EC368->time + 0.1f, nullptr);
    switch (self->mode)
    {
    case 1:
        SetOrigin_140D02110(self, self->destination);
        SetVelocity_140D01D90(self, g_Zero_167215060);
        self->moveDoneTime = -1.0f;
        UpdateMove_140B5D130(self);
        break;
    case 2:
        SetAngles_140D02300(self, self->angles);
        SetAngularVelocity_140D026B0(self, g_NoAngles_167215070);
        self->moveDoneTime = -1.0f;
        UpdateMove_140B5D130(self);
        break;
    }
    if (self->mode != 0)
    {
        if (self->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
        self->mode = 0;
    }
    if (self->onDone)
        self->onDone(self);
    Variant values[2], arguments[2];
    if (self->end == self->origin)
    {
        Variant& value = values[0];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[0].Assign(value);
        Fire_140D0D140(&self->onOpen, arguments[0], self, self, 0);
    }
    else if (self->start == self->origin)
    {
        Variant& value = values[1];
        value.integer = 0;
        value.handle = ~0u;
        value.type = 0;
        arguments[1].Assign(value);
        Fire_140D0D140(&self->onClose, arguments[1], self, self, 0);
    }
}
} // namespace src_u19

// --- Merged from sw3_move_linear_large.cpp ---
namespace src_u20 {
// Server CFuncMoveLinear helper: spawn move linear.
namespace MoveLinear
{
struct Edicts { char pad[0x40]; short flags[16384]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector
{
    float x, y, z;
    Vector operator+(const Vector& v) const { return {x+v.x, y+v.y, z+v.z}; }
    Vector operator-(const Vector& v) const { return {x-v.x, y-v.y, z-v.z}; }
    Vector operator*(float f) const { return {x*f, y*f, z*f}; }
    Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    float DotAbs(const Vector& v) const
    {
        return float(fabs(double(x * v.x))) + float(fabs(double(y * v.y))) + float(fabs(double(z * v.z)));
    }
};
struct Collision { char pad[16]; Vector mins, maxs; };
struct Brush
{
    char pad[0x58];
    short index;
    char gap1[0x68 - 0x5a];
    const char* model;
    char gap2[0x328 - 0x70];
    Collision collision;
    char gap3[0x484 - 0x350];
    float speed;
    char gap4[8];
    void* touch;
    char gap5[0x554 - 0x498];
    Vector origin;
    char gap6[0xb1c - 0x560];
    float lip;
    Vector start, end;
    char gap7[0xb64 - 0xb38];
    Vector destination;
    char gap8[0xb90 - 0xb70];
    Vector direction;
    char gap9[0xbb0 - 0xb9c];
    void* callback;
    int reserved;
    float fraction, distance;
};
extern __declspec(noalias) void AngleVectors_14042C150(const Vector&, Vector*);
extern void SetMoveType_140CFA4A0(Brush*, int, int);
extern void SetModel_140B61AB0(Brush*, const char*);
extern void SetSolid_140B72690(Collision*, int);
}
using namespace MoveLinear;

// @decomp va=0x140d52f90 symbol=SpawnMoveLinear status=cleaned name=CFuncMoveLinear::vfunc_23 subsys=server_and_world
extern "C" void SpawnMoveLinear(Brush* self)
{
    Vector angles = {self->direction.x, self->direction.y, self->direction.z};
    Vector& dir = self->direction;
    AngleVectors_14042C150(angles, &dir);
    SetMoveType_140CFA4A0(self, 8, 0);
    SetModel_140B61AB0(self, self->model ? self->model : "");
    if (self->speed <= 0)
        self->speed = 100;
    if (self->distance <= 0)
    {
        Vector size = self->collision.maxs - self->collision.mins - Vector{2, 2, 2};
        self->distance = dir.DotAbs(size) - self->lip;
    }
    self->start = self->origin - dir * self->distance * self->fraction;
    self->end = self->start + dir * self->distance;
    const Vector& pos = self->origin;
    Vector& dest = self->destination;
    if (pos.x != dest.x || pos.y != dest.y || pos.z != dest.z)
    {
        if (self->index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[self->index], 0x200);
        dest = pos;
    }
    self->touch = nullptr;
    self->callback = nullptr;
    SetSolid_140B72690(&self->collision, 6);
}
} // namespace src_u20

// --- Merged from sw3_physics_step_large.cpp ---
namespace src_u21 {
// Server advance physics state.
namespace PhysicsStep
{
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
};
struct Quaternion { float x, y, z, w; };
struct Globals { char pad[0x40]; int tick; };
extern Globals* gpGlobals_14D4EC368;
struct State
{
    int tick;
    Vector origin;
    Quaternion rotation;
    float scale, cycle;
    int sequence;
};
struct History
{
    int frame;
    bool pending, dirty, active;
    State previous, current, interpolated, next;
    Vector angles, linear, reserved, angular;
    float cycle;
    int pad, sequence;
};
struct Animation { char pad[0xfe0]; int sequence; float cycle; };
struct Entity
{
    struct Methods
    {
        void* pad[0x188 / 8];
        Animation* (*Animating)(Entity*);
        void* gap[(0x618 - 0x190) / 8];
        Vector* (*Angles)(Entity*, Vector*);
    };
    Methods* methods;
    char pad[0xc4 - 8];
    int nextTick;
    char gap[0x22c - 0xc8];
    unsigned flags;
    bool Recording() const { return static_cast<unsigned char>(flags >> 2) & 1; }
};
struct Manager
{
    struct Methods
    {
        void* pad;
        History* (*Get)(Manager*, Entity*);
        void (*Add)(Manager*, Entity*);
    };
    Methods* methods;
};
extern Manager* g_Manager_14238DC98;
extern bool g_Recording_14D4EBF4C;
extern void ClearFlag_140BCC1D0(Entity*, int);
extern void Capture_140D81730(Entity*, State*, int);
extern void Move_140D82010(Entity*, float);
extern void Update_140B4A780(Animation*, float);
extern void Prepare_140BCEA50(Entity*, int);
}
using namespace PhysicsStep;

// @decomp va=0x140d817d0 symbol=AdvancePhysicsState status=cleaned name=AdvancePhysicsState subsys=server_and_world
extern "C" void AdvancePhysicsState(Entity* self, float delay)
{
    bool recording = self->Recording();
    if (g_Recording_14D4EBF4C)
    {
        if (!recording)
        {
            self->flags |= 4;
            if (g_Manager_14238DC98)
                g_Manager_14238DC98->methods->Add(g_Manager_14238DC98, self);
        }
    }
    else if (recording)
        ClearFlag_140BCC1D0(self, 2);

    History* history = nullptr;
    if (self->Recording() && g_Manager_14238DC98)
        history = g_Manager_14238DC98->methods->Get(g_Manager_14238DC98, self);
    if (history)
    {
        history->active = history->dirty = history->pending = true;
        history->frame = -1;
        history->linear.z = history->linear.y = history->linear.x = 0;
        history->angular.z = history->angular.y = history->angular.x = 0;
        history->previous = history->current;
        Capture_140D81730(self, &history->current, gpGlobals_14D4EC368->tick);
        Move_140D82010(self, delay);
        Animation* animation = self->methods->Animating(self);
        if (animation)
            Update_140B4A780(animation, delay);
        Prepare_140BCEA50(self, 1);
        if (animation)
        {
            history->sequence = animation->sequence;
            history->cycle = animation->cycle;
        }
        Capture_140D81730(self, &history->next, self->nextTick == -1 ? -1 : self->nextTick);
        Vector angles;
        history->angles = *self->methods->Angles(self, &angles);
    }
    else
    {
        Move_140D82010(self, delay);
        Animation* animation = self->methods->Animating(self);
        if (animation)
            Update_140B4A780(animation, delay);
        Prepare_140BCEA50(self, 1);
    }
}
} // namespace src_u21

// --- Merged from sw3_physics_think_large.cpp ---
namespace src_u22 {
// Server physics think tick.
namespace PhysicsThink
{
struct Edicts { char pad[0x40]; short flags[16384]; };
struct Globals
{
    char pad[0x10];
    float time;
    char gap[0x30 - 0x14];
    float frameTime;
    char gap2[0x40 - 0x34];
    int tick;
    float interval;
    char gap3[0x78 - 0x48];
    Edicts* edicts;
};
extern Globals* gpGlobals_14D4EC368;
struct Entity
{
    struct Methods { void* pad[0x5b0/8]; void (*Simulate)(Entity*, float); };
    Methods* methods;
    char pad[0x50];
    short index;
    char pad1[0x84 - 0x5a];
    float time;
    int reserved, lastTick;
    char pad2[0xc4 - 0x90];
    int nextTick;
    char pad3[0x230 - 0xc8];
    unsigned flags;

    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Prepare_140BCEA50(Entity*, int);
extern void Calculate_140D00790(Entity*);
extern void Advance_140D817D0(Entity*, float);
extern void Move_140D82010(Entity*, float);
extern void Finish_140CF8A70(Entity*, float);
}
using namespace PhysicsThink;

// @decomp va=0x140d819e0 symbol=PhysicsThinkTick status=cleaned name=PhysicsThinkTick subsys=server_and_world
extern "C" void PhysicsThinkTick(Entity* self)
{
    self->Changed();
    self->Changed();
    self->Changed();
    self->Changed();
    self->Changed();
    self->time = gpGlobals_14D4EC368->time;
    Prepare_140BCEA50(self, 2);
    int tick = self->nextTick == -1 ? -1 : self->nextTick;
    float next = float(tick) * gpGlobals_14D4EC368->interval;
    if (next <= 0.0f || next - gpGlobals_14D4EC368->time > 0.5f)
    {
        Move_140D82010(self, gpGlobals_14D4EC368->frameTime);
        Globals* globals = gpGlobals_14D4EC368;
        float now = globals->time;
        self->lastTick = now == -1.0f ? -1 : int(now / globals->interval + 0.5f);
        self->methods->Simulate(self, globals->frameTime);
        Finish_140CF8A70(self, gpGlobals_14D4EC368->frameTime);
    }
    else
    {
        if (static_cast<unsigned char>(self->flags >> 11) & 1)
            Calculate_140D00790(self);
        if (tick <= gpGlobals_14D4EC368->tick)
        {
            float now = gpGlobals_14D4EC368->time;
            float delay = (now > next ? now : next) - self->lastTick * gpGlobals_14D4EC368->interval;
            Advance_140D817D0(self, delay);
            Finish_140CF8A70(self, delay);
        }
    }
}
} // namespace src_u22

// --- Merged from sw3_play_attached_animation_large.cpp ---
namespace src_u23 {
// Server play attached animation.
namespace AttachedAnimation
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x10]; float time; char gap[0x64]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Vector { float x, y, z; };

struct Player;
struct Entry { Player* entity; unsigned serial; char gap[36]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    __forceinline Player* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};

struct View
{
    struct Methods { void (*Changed)(View*, float*); };
    Methods* methods;
    int index;
    float blend;
};
struct Player
{
    struct Methods { void* pad[0xf8/8]; void (*Reset)(Player*, Player*, int); };
    Methods* methods;
    char gap[0x50];
    short index;
    char gap2[0xd8 - 0x5a];
    int effects;
    char pad[0xfc - 0xdc];
    unsigned char active;
    char gap3[0x230 - 0xfd];
    unsigned flags;
    char gap4[0x2f8 - 0x234];
    int attachmentType, attachment;
    char gap14[0x450 - 0x300];
    Vector origin;
    char gap5[0xb60 - 0x45c];
    char animation[0xdbc - 0xb60];
    int options;
    short unused;
    unsigned char enabled;
    char gap11[0x1230 - 0xdc3];
    float start;
    char gap6[0x16cc - 0x1234];
    Handle owner;
    char gap7[0x1704 - 0x16d0];
    int state;
    float time;
    char gap8[0x5e60 - 0x170c];
    Vector angles;
    char gap12[0x6338 - 0x5e6c];
    Handle target;
    char gap9[0x6870 - 0x633c];
    View view;
    char gap10[0x6890 - 0x6880];
    Handle linked;
    char gap15[0x6914 - 0x6894];
    int mode;
    char gap13[0x6d54 - 0x6918];
    bool pending;
    template<class T>
    __forceinline void Set(T& field, T value)
    {
        if (field != value)
        {
            Changed();
            field = value;
        }
    }
    __forceinline void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
extern void Warning_1408DDB70(const char*, ...);
extern void StopFirstPerson_140BF5750(Player*);
extern void Reset_140BF0BA0(Player*);
extern void StopThirdPerson_140DDC3D0(Player*);
extern void StopLinked_140DDC420(Player*, bool);
extern void StopAttached_140DDC5D0(Player*, bool);
extern void StopSpecial_140F9CD60(Player*);

extern void Prepare_140BF1500(Player*);
extern void Update_140B55190(Player*, bool);
extern void Calc_140D00790(Player*);
extern void SetOrigin_140D01340(Player*, const Vector&);
extern void Clear_140C2F740(void*);
extern void GetAngles_140BE0A20(Player*, Vector*);
extern void SetAngles_140D018F0(Player*, const Vector&);
extern void Play_140B46D60(Player*, const char*);
extern void SetStart_140B47900(Player*, float);
extern void Update_140F93800(Player*);
extern void Attach_140DDA3A0(Player*, Player*);
extern Vector g_Origin_167215060, g_Angles_167215070;
extern void Transform_140D02400(Player*, const Vector&, const Vector&);
extern void GetAngles_140BF6D60(Player*, Vector*, const Vector&);
extern void Update_140CC91B0(Player*);
extern void Activate_140DD4800(Player*, bool);
extern void ResetBlend_140DDA650(Player*, float);
extern void Update_140DDC860(Player*, bool);
extern void Parent_140CE6680(Player*, Player*, int, int);
extern void Blend_140DD4C00(Player*, float);
}
using namespace AttachedAnimation;

// @decomp va=0x140ddbe10 symbol=PlayAttachedAnimation status=cleaned name=PlayAttachedAnimation subsys=server_and_world
extern "C" void PlayAttachedAnimation(Player* self, Player* parent, int attachment, const char* name, const char* playerName)
{
    bool changed = true;
    Player* target = self->target.Get();
    if (self->linked.Get() == target)
        changed = false;
    switch (self->mode)
    {
    case 1:
        StopFirstPerson_140BF5750(self);
        self->Changed();
        self->mode = 0;
        break;
    case 2: StopThirdPerson_140DDC3D0(self); break;
    case 3: StopLinked_140DDC420(self, true); break;
    case 4: StopAttached_140DDC5D0(self, true); break;
    case 5: StopSpecial_140F9CD60(self); break;
    }
    Reset_140BF0BA0(self);
    bool sameTime = self->time == -1;
    if (self->state != 1 || !sameTime)
    {
        self->Set(self->state, 1);
        self->Set(self->time, -1.0f);
        Update_140B55190(self, false);
    }
    float start = gpGlobals_14D4EC368->time;
    if (Player* owner = self->owner.Get())
        start = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(start), _mm_load_ss(&owner->start)));
    if (!attachment)
        attachment = -1;
    Clear_140C2F740(target->animation);
    target->methods->Reset(target, parent, attachment);
    Play_140B46D60(target, name);
    SetStart_140B47900(target, start);
    Update_140F93800(target);
    Attach_140DDA3A0(self, target);
    if (!changed)
        ResetBlend_140DDA650(self, 0);
    Update_140DDC860(self, true);
    Vector angles;
    GetAngles_140BF6D60(self, &angles, self->angles);
    angles.z = angles.x = 0;
    SetAngles_140D018F0(self, angles);
    if (attachment < 0)
    {
        attachment = 0;
        if (!self->attachmentType)
            attachment = self->attachment;
    }
    Parent_140CE6680(self, parent, 0, attachment);
    Play_140B46D60(self, playerName);
    SetStart_140B47900(self, start);
    Activate_140DD4800(self, true);
    self->pending = false;
    Blend_140DD4C00(self, 0.5f);
    self->Set(self->options, self->options & ~0x10);
    self->Changed();
    self->mode = 4;
}
} // namespace src_u23
