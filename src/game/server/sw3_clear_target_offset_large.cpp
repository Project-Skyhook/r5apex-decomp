// Server clear player target offset.
// @decomp-flags /fp:precise
#include <intrin.h>
namespace PlayerTargetReset
{
struct Edicts { char pad[0x40]; short flags[65536]; };
struct Globals { char pad[0x78]; Edicts* edicts; };
extern Globals* gpGlobals_14D4EC368;
struct Entity { void* methods; unsigned handle; char gap[0x58 - 0xc]; short index; };
struct Entry { Entity* entity; unsigned serial; char gap[0x30 - 0xc]; };
extern Entry g_Entries_14241F1A8[];
struct Handle
{
    unsigned value;
    Entity* Get() const
    {
        if (value == ~0u)
            return nullptr;
        Entry& entry = g_Entries_14241F1A8[value == ~0u ? 65535 : int(value & 65535)];
        return entry.serial == value >> 16 ? entry.entity : nullptr;
    }
};
struct Vector { float x, y, z; };
extern Vector g_Zero_167215060;
struct Player
{
    char pad[0x58];
    short index;
    char gap[0x6bfc - 0x5a];
    Handle target;
    Vector offset;
    float time;
    void Changed()
    {
        if (index != -1)
            _InterlockedOr16(&gpGlobals_14D4EC368->edicts->flags[index], 0x200);
    }
};
}
using namespace PlayerTargetReset;

// @decomp va=0x140dd42f0 symbol=ClearPlayerTargetOffset status=cleaned name=ClearPlayerTargetOffset subsys=server_and_world
extern "C" void ClearPlayerTargetOffset(Player* self)
{
    if (self->target.Get())
    {
        self->Changed();
        self->target.value = ~0u;
    }
    if (self->time != 0)
    {
        self->Changed();
        self->time = 0;
    }
    const Vector& zero = g_Zero_167215060;
    if (zero.x != self->offset.x || zero.y != self->offset.y || zero.z != self->offset.z)
    {
        self->Changed();
        self->offset.x = zero.x;
        self->offset.y = zero.y;
        self->offset.z = zero.z;
    }
}
