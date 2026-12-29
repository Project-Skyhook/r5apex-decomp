// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>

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
