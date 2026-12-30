#include <intrin.h>
#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
struct Position
{
    float x, y, z;
};

struct DoorMover
{
    byte pad[0x41c];
    Position origin;
    byte reserved[0xfd8];
    Position cachedOrigin;
};

extern "C" void BaseMover_Update_1405F65F0(DoorMover*);
extern "C" void Entity_InvalidateTransform_1407D7E40(DoorMover*, int);
}

// @decomp va=0x140892560 symbol=DoorMover_UpdateOrigin status=cleaned name=DoorMover_Client::UpdateOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE void DoorMover_UpdateOrigin(DoorMover* door)
{
    BaseMover_Update_1405F65F0(door);
    if (door->cachedOrigin.x != door->origin.x ||
        door->cachedOrigin.y != door->origin.y ||
        door->cachedOrigin.z != door->origin.z)
    {
        door->cachedOrigin.x = door->origin.x;
        _ReadWriteBarrier();
        u32 flags;
        _addcarry_u32(0, 4, 0, &flags);
        _ReadWriteBarrier();
        door->cachedOrigin.y = door->origin.y;
        door->cachedOrigin.z = door->origin.z;
        Entity_InvalidateTransform_1407D7E40(door, flags);
    }
}
