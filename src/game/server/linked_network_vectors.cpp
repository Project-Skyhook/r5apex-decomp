// Server linked networked vector value setters.
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace LinkedValues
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


struct Slot
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern "C" Slot g_slots_14241F1A8[];

static FORCEINLINE void SetLink(u8* entity, size_t offset, u8* linked)
{
    u32& field = *reinterpret_cast<u32*>(entity + offset);
    u32 handle = field;
    u8* current;
    if (handle != 0xffffffff)
    {
        Slot& slot = g_slots_14241F1A8[u16(handle)];
        if (slot.serial == handle >> 16)
            current = slot.entity;
        else
            current = nullptr;
    }
    else
        current = nullptr;
    if (current != linked)
    {
        NetworkStateChanged(entity);
        if (linked)
            field = *reinterpret_cast<u32*>(linked + 8);
        else
            field = 0xffffffff;
    }
}
}
using namespace LinkedValues;

// @decomp va=0x140dd4100 symbol=SetLinkedValues_140DD4100 status=cleaned name=SetLinkedValues subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetLinkedValues_140DD4100(u8* entity, u8* linked, const Vector* position, float a, float b, float c)
{
    SetLink(entity, 0x6bfc, linked);
    SetVector(entity, 0x6c00, position);
    Set(entity, 0x6c0c, a);
    Set(entity, 0x6c10, b);
    Set(entity, 0x6c14, c);
    Set(entity, 0x6c18, u8(0));
}
