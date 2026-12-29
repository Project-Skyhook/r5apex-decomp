// Server set ambient segment.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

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
