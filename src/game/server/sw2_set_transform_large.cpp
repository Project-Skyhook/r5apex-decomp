// Server set local transform.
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
