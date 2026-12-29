// Server ammo pool set capacity.
#include <intrin.h>
namespace PlayerAmmo
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x5e70 - 0x5a];
    int capacity;
    void Set(int value)
    {
        if (capacity != value)
        {
            if (index != -1)
                _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
            capacity = value;
        }
    }
};
extern void Warning_1408DDB70(const char*, ...);
}
using namespace PlayerAmmo;

// @decomp va=0x140dc58c0 symbol=AmmoPool_SetCapacity status=cleaned name=AmmoPool_SetCapacity subsys=server_and_world
extern "C" void AmmoPool_SetCapacity(Player* self, int capacity)
{
    if (capacity < 0)
    {
        Warning_1408DDB70("AmmoPool_SetCapacity: Cannot set a negative ammo pool capacity.");
        self->Set(0);
        return;
    }
    int bits = 0;
    for (unsigned value = capacity; value; value >>= 1)
        ++bits;
    if (bits > 16)
    {
        Warning_1408DDB70("AmmoPool_SetCapacity: capacity (%d) exceeded PLAYER_AMMO_POOL_CAPACITY_BITS\n", capacity);
        self->Set(65535);
        return;
    }
    self->Set(capacity);
}
