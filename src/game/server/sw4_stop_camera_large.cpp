// Server stop camera.
#include "tier0/platform.h"

namespace TriggerCamera
{
struct Variant
{
    union
    {
        float scalar;
        struct { int x, y, z; } position;
        int integer;
        const char* string;
    };
    unsigned handle;
    int type;

    Variant() : integer(0), handle(~0u), type(0) {}

    Variant(const Variant& __restrict rhs)
    {
        position = rhs.position;
        integer = rhs.integer;
        handle = rhs.handle;
        type = rhs.type;
    }
};
struct Output { void* methods; Variant value; void* connections; };
using Entity = byte;
struct Input { Entity* activator; Entity* caller; };
extern void Fire_140D0D140(Output*, Variant, Entity*, Entity*, float);
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Globals { byte pad[16]; float time; };
extern Globals* globals_14D4EC368;
extern float zero_167215070[3];
extern void SetView_140DD4540(byte*, byte*, bool);
extern void SetSolidFlags_140B72A90(byte*, u32);
extern void RestoreMode_140B60A40(byte*, byte);
extern void SetVelocity_140D026B0(byte*, const float*);

struct Handle
{
    u32 value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == value >> 16 ? slot.entity : nullptr;
    }
};
static FORCEINLINE void RemoveFlag(u32* field, u32 mask)
{
    u32 next = *field & ~mask;
    if (*field != next)
    {
        byte* entity = reinterpret_cast<byte*>(field) - 0x234;
        using Notify = void (*)(byte*, u32*);
        (*reinterpret_cast<Notify**>(entity))[223](entity, field);
        *field = next;
    }
}
}
using namespace TriggerCamera;



// @decomp va=0x140e2e860 symbol=StopCamera_140E2E860 status=cleaned name=StopCamera subsys=server_and_world
extern "C" DECOMP_NOINLINE void StopCamera_140E2E860(byte* self)
{
    Handle& owner = *reinterpret_cast<Handle*>(self + 0xb10);
    if (owner.Get())
    {
        byte* player = owner.Get();
        if (!player[0x499])
        {
            if (byte(*reinterpret_cast<u32*>(self + 0x5b4) >> 5) & 1)
            {
                byte* collision = player + 0x328;
                SetSolidFlags_140B72A90(collision, *reinterpret_cast<u32*>(collision + 0x28) & ~4u);
            }
            SetView_140DD4540(player, nullptr, true);
            RemoveFlag(reinterpret_cast<u32*>(player + 0x234), 16);
            RemoveFlag(reinterpret_cast<u32*>(owner.Get() + 0x234), 32);
            if (player[0x5afc] != 1)
            {
                using Notify = void (*)(byte*, byte*);
                (*reinterpret_cast<Notify**>(player + 0x5a90))[0](player + 0x5a90, player + 0x5afc);
                player[0x5afc] = 1;
            }
        }
        RestoreMode_140B60A40(owner.Get(), self[0xb84]);
        player[0x6201] = 1;
    }
    *reinterpret_cast<int*>(self + 0xb34) = 0;
    *reinterpret_cast<void**>(self + 0x38) = nullptr;
    SetVelocity_140D026B0(self, zero_167215070);
}
