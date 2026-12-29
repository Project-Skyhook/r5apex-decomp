// Server limit pose offset.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <cmath>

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
