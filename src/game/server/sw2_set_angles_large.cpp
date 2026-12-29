// Server set angles.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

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
