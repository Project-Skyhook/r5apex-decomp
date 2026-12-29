// @decomp-flags /fp:precise
// Server networked interval, pair, triple, target, and next-tick vector setters.
#include "tier0/platform.h"
#include <intrin.h>

namespace NetworkValues
{
struct EntityList
{
    u8 reserved[0x10];
    float time;
    u8 reserved2[0x2c];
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


template<typename T>
static FORCEINLINE void Set(u8* entity, size_t offset, T next)
{
    T& field = *reinterpret_cast<T*>(entity + offset);
    if (field != next)
    {
        NetworkStateChanged(entity);
        field = next;
    }
}

struct Vector { float x, y, z; };

static FORCEINLINE void SetVector(u8* entity, size_t offset, const Vector* next)
{
    Vector& field = *reinterpret_cast<Vector*>(entity + offset);
    if (next->x != field.x || next->y != field.y || next->z != field.z)
    {
        NetworkStateChanged(entity);
        field.x = next->x;
        field.y = next->y;
        field.z = next->z;
    }
}

static FORCEINLINE void SetTimeValue(u8* entity, EntityList*& globals, size_t offset, float value)
{
    float& field = *reinterpret_cast<float*>(entity + offset);
    if (field != value)
    {
        int index = *reinterpret_cast<u16*>(entity + 0x58);
        if ((short)index != -1)
        {
            _InterlockedOr16(globals->flags + (short)index + 32, 0x200);
            globals = g_entityList;
        }
        field = value;
    }
}

extern "C" u8* g_target_14D4ECEF8;
}
using namespace NetworkValues;

// @decomp va=0x140e05ce0 symbol=SetNetworkInterval_140E05CE0 status=cleaned name=SetNetworkInterval subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkInterval_140E05CE0(u8* entity, float a, float b, float c, float delay, float duration)
{
    EntityList* globals = g_entityList;
    SetTimeValue(entity, globals, 0xca0, delay + globals->time - duration);
    SetTimeValue(entity, globals, 0xca4, delay + globals->time);
    SetTimeValue(entity, globals, 0xca8, a);
    SetTimeValue(entity, globals, 0xcac, b);
    SetTimeValue(entity, globals, 0xcb0, c);
}

// @decomp va=0x140e333a0 symbol=SetNetworkPair_140E333A0 status=cleaned name=SetNetworkPair subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkPair_140E333A0(u8* entity, float a, float b)
{
    Set(entity, 0xd28, a);
    Set(entity, 0xd24, b);
}

// @decomp va=0x140e33420 symbol=SetNetworkTriple_140E33420 status=cleaned name=SetNetworkTriple subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkTriple_140E33420(u8* entity, float a, float b, float c)
{
    Set(entity, 0xd2c, a);
    Set(entity, 0xd30, b);
    Set(entity, 0xd34, c);
}

// @decomp va=0x140e3f2d0 symbol=SetNextTickVector_140E3F2D0 status=cleaned name=SetNextTickVector subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNextTickVector_140E3F2D0(u8* entity, const Vector* position)
{
    Vector copy = {position->x, position->y, position->z};
    SetVector(entity, 0x1268, &copy);
    Set(entity, 0x1274, g_entityList->tick + 1);
}

// @decomp va=0x140e48910 symbol=SetNetworkTarget_140E48910 status=cleaned name=SetNetworkTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetNetworkTarget_140E48910(const Vector* position, float a, float b, float c, float d)
{
    u8* entity = g_target_14D4ECEF8;
    Set(entity, 0xb3c, u8(1));
    SetVector(entity, 0xb40, position);
    Set(entity, 0xb4c, a);
    Set(entity, 0xb50, b);
    Set(entity, 0xb54, c);
    Set(entity, 0xb58, d);
}
