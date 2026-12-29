// Server set pose parameter over time.
// @decomp-flags /fp:precise
#include "tier0/platform.h"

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
