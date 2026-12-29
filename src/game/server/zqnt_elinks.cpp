// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ServerLinks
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

extern EntityList* list_14D4EC368;


static FORCEINLINE void NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
        _InterlockedOr16(list_14D4EC368->flags + (short)index + 32, 0x200);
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
struct Slot { u8* entity; unsigned serial; byte pad[36]; };
extern Slot slots_14241F1A8[];

static FORCEINLINE u8* Resolve(const unsigned& h)
{
    if (h == ~0u)
        return nullptr;
    Slot& slot = slots_14241F1A8[h == ~0u ? 65535 : int(h & 65535)];
    if (slot.serial == h >> 16)
        return slot.entity;
    return nullptr;
}

static FORCEINLINE void SetEntity(u8* self, unsigned& field, u8* entity)
{
    if (Resolve(field) != entity)
    {
        NetworkStateChanged(self);
        if (entity)
            field = *reinterpret_cast<unsigned*>(entity + 8);
        else
            field = ~0u;
    }
}
}
using namespace ServerLinks;

// @decomp va=0x140e334e0 symbol=SetEntityLinks_140E334E0 status=cleaned name=SetEntityLinks subsys=server_and_world
extern "C" DECOMP_NOINLINE void SetEntityLinks_140E334E0(u8* self, u8* start, u8* end, const Vector* position, float value)
{
    SetEntity(self, *reinterpret_cast<unsigned*>(self + 0xd44), start);
    SetEntity(self, *reinterpret_cast<unsigned*>(self + 0xd48), end);
    const Vector next = *position;
    auto& current = *reinterpret_cast<Vector*>(self + 0xd4c);
    if (next.x != current.x || next.y != current.y || next.z != current.z)
    {
        NetworkStateChanged(self);
        current.x = next.x;
        current.y = next.y;
        current.z = next.z;
    }
    Set(self, 0xd20, value);
}
