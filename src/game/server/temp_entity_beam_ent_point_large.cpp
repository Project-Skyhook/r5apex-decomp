// @decomp-flags /fp:precise
// Server CTempEntsSystem BeamEntPoint temporary entity emitter.
#include "tier0/platform.h"

namespace TempBeam
{
struct System
{
    virtual void Unknown() = 0;
    virtual bool Suppressed(void*) = 0;
};

struct Vector { float x, y, z; };

struct Beam
{
    u8 base[0x18];
    int model, halo, startFrame, frameRate;
    float life, width, endWidth;
    int fadeLength;
    float amplitude;
    int red, green, blue, alpha, speed, flags, padding;
};

struct EntityPointBeam : Beam
{
    int start;
    Vector startPoint;
    int end;
    Vector endPoint;
};

extern "C" EntityPointBeam g_beamEntPoint_165D2CDD0;
extern "C" const Vector g_origin_167215060;
extern "C" void Dispatch_140D0C790(Beam*, void*);

template<class T>
static FORCEINLINE void Set(T& field, const T& value)
{
    if (field != value)
        field = value;
}

static FORCEINLINE void SetProperties(Beam& beam, int model, int halo, int startFrame, int frameRate,
    float life, float width, float endWidth, int fadeLength, float amplitude,
    int red, int green, int blue, int alpha, int speed)
{
    Set(beam.model, model);
    Set(beam.halo, halo);
    Set(beam.startFrame, startFrame);
    Set(beam.frameRate, frameRate);
    Set(beam.life, life);
    Set(beam.width, width);
    Set(beam.endWidth, endWidth);
    Set(beam.fadeLength, fadeLength);
    Set(beam.amplitude, amplitude);
    Set(beam.speed, speed);
    Set(beam.red, red);
    Set(beam.green, green);
    Set(beam.blue, blue);
    Set(beam.alpha, alpha);
}

static FORCEINLINE void SetPoint(Vector& field, const Vector* value)
{
    if (value->x != field.x || value->y != field.y || value->z != field.z)
    {
        field.x = value->x;
        field.y = value->y;
        field.z = value->z;
    }
}
}
using namespace TempBeam;

// @decomp va=0x140e10a20 symbol=TempEnts_BeamEntPoint_140E10A20 status=cleaned name=CTempEntsSystem::vfunc_2 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BeamEntPoint_140E10A20(System* system, void* filter,
    int start, const Vector* startPoint, int end, const Vector* endPoint,
    int model, int halo, int startFrame, int frameRate, float life, float width, float endWidth,
    int fadeLength, float amplitude, int red, int green, int blue, int alpha, int speed)
{
    if (system->Suppressed(filter))
        return;
    EntityPointBeam& beam = g_beamEntPoint_165D2CDD0;
    Set(beam.start, start > 0 ? (start & 0xfff) | 0x1000 : 0);
    Set(beam.end, end > 0 ? (end & 0xfff) | 0x1000 : 0);
    SetPoint(beam.startPoint, startPoint ? startPoint : &g_origin_167215060);
    SetPoint(beam.endPoint, endPoint ? endPoint : &g_origin_167215060);
    SetProperties(beam, model, halo, startFrame, frameRate, life, width, endWidth,
        fadeLength, amplitude, red, green, blue, alpha, speed);
    Dispatch_140D0C790(&beam, filter);
}
