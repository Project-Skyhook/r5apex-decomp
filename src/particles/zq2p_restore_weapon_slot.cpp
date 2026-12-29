// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entity;
struct GlobalState
{
    byte pad[0x78];
    struct Registry
    {
        byte pad[0x40];
        short dirty[65536];
    }* registry;
};
struct Slot
{
    Entity* entity;
    unsigned serial;
    byte pad[36];
};
struct Entity
{
    struct Methods
    {
        void* reserved[0xb68 / 8];
        void (*Changed)(Entity*, void*);
    }* methods;
    unsigned handle;
    byte pad0c[0x4c];
    short index;
};
struct Handles
{
    struct Methods
    {
        void (*Changed)(Handles*, unsigned*);
    }* methods;
    byte pad[0x3c];
    unsigned values[8];
};
extern "C" GlobalState* g_Globals_14D4EC368;
extern "C" Slot g_Slots_14241F1A8[];
extern "C" void AssignSlot_140B524D0(Entity*, int, Entity*);
extern "C" void PrepareSlot_140B539D0(Entity*, int);
extern "C" void UpdateWeapon_140FFCAD0(Entity*);

template<class T>
static FORCEINLINE T& At(Entity* self, size_t offset)
{
    return *reinterpret_cast<T*>(reinterpret_cast<byte*>(self) + offset);
}

static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle != ~0u)
    {
        const auto& slot = g_Slots_14241F1A8[static_cast<u16>(handle)];
        if (slot.serial == handle >> 16)
            return slot.entity;
    }
    return nullptr;
}
static FORCEINLINE void MarkChanged(Entity* self, short mask)
{
    const short index = self->index;
    if (index != -1)
        _InterlockedOr16(&g_Globals_14D4EC368->registry->dirty[index], mask);
}
}

// The second argument's home slot holds the replicated handle. Its incoming value is unused.
// @decomp va=0x140bf4a30 symbol=RestoreWeaponSlot_140BF4A30 status=cleaned name=RestoreWeaponSlot subsys=particles
extern "C" DECOMP_NOINLINE void RestoreWeaponSlot_140BF4A30(Entity* self, volatile unsigned stored = 0)
{
    Entity* weapon = Resolve(At<unsigned>(self, 0x16cc));
    if (!weapon || static_cast<unsigned>(At<int>(weapon, 0x2750) - 1) > 4 || At<float>(weapon, 0x1ca4) == 0.0f)
        return;
    int slot = At<int>(weapon, 0x2754);
    if (!slot)
        return;

    volatile byte invalid = 0xff;
    auto& selected = At<byte>(self, 0x16ee);
    if (selected != 0xff)
    {
        self->methods->Changed(self, &selected);
        selected = 0xff;
        slot = At<int>(weapon, 0x2754);
    }
    AssignSlot_140B524D0(self, 0, nullptr);
    const short mask = 0x200;
    if (At<int>(weapon, 0x1220) != 2)
    {
        MarkChanged(weapon, mask);
        At<int>(weapon, 0x1220) = 2;
    }
    union { unsigned handle; struct { unsigned keyIndex:16; unsigned serial:16; }; };
    handle = weapon->handle;
    stored = handle;
    auto& field = At<unsigned>(self, 0x16cc + slot * sizeof(unsigned));
    if (field != handle)
    {
        auto& handles = At<Handles>(self, 0x1688);
        handles.methods->Changed(&handles, &field);
        field = handle;
    }
    At<int>(weapon, 0x2930) = At<int>(weapon, 0x2754);
    PrepareSlot_140B539D0(self, 0);
    const unsigned shift = At<byte>(weapon, 0x2754);
    const byte active = At<byte>(self, 0x170c);
    if (active & static_cast<byte>(1u << shift))
    {
        const byte cleared = active & ~(1u << shift);
        if (active != cleared)
        {
            MarkChanged(self, mask);
            At<byte>(self, 0x170c) = cleared;
        }
    }
    UpdateWeapon_140FFCAD0(weapon);
}
