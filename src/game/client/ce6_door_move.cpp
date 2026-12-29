#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: DoorMover_Client::vfunc_108 (DoorMover_Move).
// ---------------------------------------------------------------------------

namespace
{
struct DoorMover
{
    struct Methods
    {
        void* reserved[259];
        void (*Move)(DoorMover*, float, void*, float);
    }* methods;
    byte pad[0x1434];
    int moveMode;
};

extern "C" int BaseMover_Move_1405F4D40(DoorMover*, float, void*, float);
extern "C" void DoorMover_FinishMove_140A16380(DoorMover*);
}

// @decomp va=0x14088eb70 symbol=DoorMover_Move status=cleaned name=DoorMover_Client::vfunc_108 subsys=client_entities
extern "C" DECOMP_NOINLINE int DoorMover_Move(DoorMover* door, float frameTime, void* movement, float fraction)
{
    if (door->moveMode == 3)
        door->methods->Move(door, frameTime, movement, fraction);
    int result = BaseMover_Move_1405F4D40(door, frameTime, movement, fraction);
    if (result)
        DoorMover_FinishMove_140A16380(door);
    return result;
}
