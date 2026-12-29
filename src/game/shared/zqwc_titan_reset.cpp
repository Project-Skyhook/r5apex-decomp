// Titan NPC: stops active behavior and resets CNPC_Titan animation/activity state.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* ResolveSlot(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

namespace
{
struct Handle
{
    unsigned int value;
    FORCEINLINE int GetIndex() const { return int(value & 65535); }
    FORCEINLINE byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        const EntityEntry& entry = g_Entries_14241F1A8[GetIndex()];
        return entry.serial == (value >> 16) ? entry.entity : nullptr;
    }
};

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

using Inventory = byte*(*)(byte*);
using Clear = void(*)(byte*, int);
}
extern "C" void Fire_140D0D140(byte*, Variant, byte*, byte*, float);
extern "C" void Stop_140EDD280(byte*);
extern "C" void NotifyCharge_140B53D70(byte*, byte*);
extern "C" int FindActivity_140CCEBD0(byte*, int);
extern "C" void StartActivity_140CCED40(byte*, int, float, float);
extern "C" byte g_Fallback_1427C0300[];
extern "C" void Reset_140EC8D90(byte*, float);
extern "C" void Detach_140CA3DE0(byte*, byte*, bool);

static FORCEINLINE byte* WeaponAt(byte* self, int offset, size_t slot)
{
    byte* table = Field<Inventory*>(self, 0)[offset / 8](self);
    byte* weapon = ResolveSlot(Field<u32>(table, slot));
    return weapon && unsigned(Field<int>(weapon, 0x2750) - 1) <= 4 ? weapon : nullptr;
}

// @decomp va=0x141031780 symbol=TitanReset_141031780 status=cleaned name=CNPC_Titan::vfunc_387 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void TitanReset_141031780(byte* self)
{
    if (Field<float>(self, 0x6aa4) > 0.f)
    {
        Field<volatile float>(self, 0x6aa4) = 0.f;
        byte* active = Field<Handle>(self, 0x6ab4).Get();
        size_t slot = 0x44 + size_t(Field<int>(active, 0x2754)) * 4;
        byte* weapon = WeaponAt(self, 0xa58, slot);
        if (weapon && WeaponAt(self, 0xa60, slot))
            NotifyCharge_140B53D70(self, weapon);
        int activity = FindActivity_140CCEBD0(self, 0x31a);
        if (activity != -1)
            StartActivity_140CCED40(self, activity, 0.2f, 0.f);
    }
    if (Field<void*>(self, 0x5a08))
        Field<void*>(self, 0x5a08) = nullptr;
    for (int i = 0; i < Field<int>(self, 0x5a28); ++i)
    {
        byte* item = Field<byte**>(self, 0x5a10)[i];
        Field<Clear*>(item, 0)[0x98 / 8](item, 0);
    }
    if (!self[0x5dfd])
    {
        int index = Field<int>(self, 0x5df4);
        self[0x5dfd] = 1;
        if (index != -1)
        {
            byte* info = Field<byte*>(Field<byte*>(self, 0x5c28), 0x38);
            byte* entry;
            if (index >= 0 && index < Field<int>(info, 0x1068))
                entry = Field<byte**>(info, 0x1070)[index];
            else if (!Field<int>(info, 0x1068))
                entry = g_Fallback_1427C0300;
            else
                entry = Field<byte**>(info, 0x1070)[0];
            Field<float>(entry, 0x84) = Field<float>(g_WeaponGlobals_14D4EC368, 0x10);
            Field<int>(self, 0x5df4) = -1;
        }
        if (!(byte(Field<u32>(self, 0x230) >> 3) & 1))
        {
            Variant value;
            Fire_140D0D140(self + 0x4f0, value, nullptr, self, 0.f);
        }
        Stop_140EDD280(self);
        if (Field<byte*>(self, 0x5dd0))
        {
            Reset_140EC8D90(self, 0.f);
            Detach_140CA3DE0(Field<byte*>(self, 0x5dd0), self, true);
            Field<byte*>(self, 0x5dd0) = nullptr;
        }
    }
}
