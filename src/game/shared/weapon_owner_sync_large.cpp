// Source Engine: Synchronizes networked weapon owner references with change notifications.
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponOwner
{
struct Globals
{
    u8 pad[0x10];
    float time;
    u8 pad2[0x14];
    float curtime;
    u8 pad3[0x78 - 0x2c];
    short* flags;
};
extern Globals* g_Globals_14D4EC368;
static FORCEINLINE void NetworkStateChanged(u8* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
}
template<class T>
static FORCEINLINE T& Field(u8* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
template<class T>
static FORCEINLINE void Set(u8* self, size_t offset, T value)
{
    T& field = Field<T>(self, offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}

struct Entry
{
    u8* entity;
    u32 serial;
    u8 reserved[36];
};
extern Entry g_Entities_14241F1A8[];
static FORCEINLINE u8* Resolve(u32 handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_Entities_14241F1A8[u16(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}
}
using namespace WeaponOwner;

using IsPlayerFn = bool (*)(u8*);
extern "C" void Reset_140C2F740(u8*);
extern "C" void SetOwnerField_140CCB730(u8*, int);

// @decomp va=0x140f93800 symbol=Weapon_SyncOwner_140F93800 status=cleaned name=Weapon_SyncOwner subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_SyncOwner_140F93800(u8* self)
{
    if (Field<int>(self, 0x4c4) != 1)
    {
        Set(self, 0x4c4, 1);
        Reset_140C2F740(self + 0xb60);
    }
    u8* owner = Resolve(Field<u32>(self, 0x11f0));
    if (owner && Field<IsPlayerFn*>(owner, 0)[0x2e8 / 8](owner))
    {
        Set(self, 0xb2c, Field<int>(owner, 0xb2c));
        Set(self, 0xb30, Field<u16>(owner, 0xb30));
        SetOwnerField_140CCB730(self, Field<int>(owner, 0xb38));
    }
}
