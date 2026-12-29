// @decomp-flags /fp:precise
// CTempEntsSystem beam effect builders and dispatchers.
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

struct EntityBeam : Beam { int start, end; };
struct BeamFollow : Beam { int entity; };
struct PointBeam : Beam { Vector start, end; };
struct BeamRing : Beam
{
    Vector center;
    float startRadius, endRadius;
};

extern "C" EntityBeam g_beamEnts_165C56320;
extern "C" EntityBeam g_beamLaser_165C56AD0;
extern "C" EntityBeam g_beamRing_165D2CC30;
extern "C" BeamFollow g_beamFollow_165D2D510;
extern "C" PointBeam g_beam_165C56990;
extern "C" BeamRing g_beamRing_165C56900;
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

// @decomp va=0x140e10cf0 symbol=TempEnts_BeamEnts_140E10CF0 status=cleaned name=CTempEntsSystem::BeamEnts subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BeamEnts_140E10CF0(System* system, void* filter, int start, int end,
    int model, int halo, int startFrame, int frameRate, float life, float width, float endWidth,
    int fadeLength, float amplitude, int red, int green, int blue, int alpha, int speed)
{
    if (system->Suppressed(filter))
        return;
    EntityBeam& beam = g_beamEnts_165C56320;
    Set(beam.start, (start & 0xfff) | 0x1000);
    Set(beam.end, (end & 0xfff) | 0x1000);
    SetProperties(beam, model, halo, startFrame, frameRate, life, width, endWidth,
        fadeLength, amplitude, red, green, blue, alpha, speed);
    Dispatch_140D0C790(&beam, filter);
}

// @decomp va=0x140e10ee0 symbol=TempEnts_BeamFollow_140E10EE0 status=cleaned name=CTempEntsSystem::BeamFollow subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BeamFollow_140E10EE0(System* system, void* filter, int entity, int model,
    int halo, float life, float width, float endWidth, float fadeLength, float red, float green, float blue, float alpha)
{
    if (system->Suppressed(filter))
        return;
    BeamFollow& beam = g_beamFollow_165D2D510;
    Set(beam.entity, (entity & 0xfff) | 0x1000);
    Set(beam.model, model);
    Set(beam.halo, halo);
    Set(beam.startFrame, 0);
    Set(beam.frameRate, 0);
    Set(beam.life, life);
    Set(beam.width, width);
    Set(beam.endWidth, endWidth);
    Set(beam.fadeLength, int(fadeLength));
    Set(beam.red, int(red));
    Set(beam.green, int(green));
    Set(beam.blue, int(blue));
    Set(beam.alpha, int(alpha));
    Dispatch_140D0C790(&beam, filter);
}

// @decomp va=0x140e11050 symbol=TempEnts_BeamPoints_140E11050 status=cleaned name=CTempEntsSystem::BeamPoints subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BeamPoints_140E11050(System* system, void* filter, const Vector* start, const Vector* end,
    int model, int halo, int startFrame, int frameRate, float life, float width, float endWidth,
    int fadeLength, float amplitude, int red, int green, int blue, int alpha, int speed)
{
    if (system->Suppressed(filter))
        return;
    PointBeam& beam = g_beam_165C56990;
    SetPoint(beam.start, start);
    SetPoint(beam.end, end);
    SetProperties(beam, model, halo, startFrame, frameRate, life, width, endWidth,
        fadeLength, amplitude, red, green, blue, alpha, speed);
    Dispatch_140D0C790(&beam, filter);
}

// @decomp va=0x140e112b0 symbol=TempEnts_BeamLaser_140E112B0 status=cleaned name=CTempEntsSystem::BeamLaser subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BeamLaser_140E112B0(System* system, void* filter, int start, int end,
    int model, int halo, int startFrame, int frameRate, float life, float width, float endWidth,
    int fadeLength, float amplitude, int red, int green, int blue, int alpha, int speed)
{
    if (system->Suppressed(filter))
        return;
    EntityBeam& beam = g_beamLaser_165C56AD0;
    Set(beam.start, (start & 0xfff) | 0x1000);
    Set(beam.end, (end & 0xfff) | 0x1000);
    SetProperties(beam, model, halo, startFrame, frameRate, life, width, endWidth,
        fadeLength, amplitude, red, green, blue, alpha, speed);
    Dispatch_140D0C790(&beam, filter);
}

// @decomp va=0x140e114a0 symbol=TempEnts_BeamRing_140E114A0 status=cleaned name=CTempEntsSystem::BeamRing subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BeamRing_140E114A0(System* system, void* filter, int start, int end,
    int model, int halo, int startFrame, int frameRate, float life, float width, float spread, float amplitude, int red, int green, int blue, int alpha, int speed, int flags)
{
    if (system->Suppressed(filter))
        return;
    EntityBeam& beam = g_beamRing_165D2CC30;
    Set(beam.start, (start & 0xfff) | 0x1000);
    Set(beam.end, (end & 0xfff) | 0x1000);
    SetProperties(beam, model, halo, startFrame, frameRate, life, width, width,
        0, amplitude, red, green, blue, alpha, speed);
    Set(beam.flags, flags);
    Dispatch_140D0C790(&beam, filter);
}

// @decomp va=0x140e11690 symbol=TempEnts_BeamRingPoint_140E11690 status=cleaned name=CTempEntsSystem::BeamRingPoint subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BeamRingPoint_140E11690(System* system, void* filter, const Vector* center, float startRadius, float endRadius,
    int model, int halo, int startFrame, int frameRate, float life, float width, float spread, float amplitude, int red, int green, int blue, int alpha, int speed, int flags)
{
    if (system->Suppressed(filter))
        return;
    BeamRing& beam = g_beamRing_165C56900;
    SetPoint(beam.center, center);
    Set(beam.startRadius, startRadius);
    Set(beam.endRadius, endRadius);
    SetProperties(beam, model, halo, startFrame, frameRate, life, width, width,
        0, amplitude, red, green, blue, alpha, speed);
    Set(beam.flags, flags);
    Dispatch_140D0C790(&beam, filter);
}
