// @decomp-flags /fp:precise
// Source Engine: Updates networked weapon fire-mode state with change notification.
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponFireMode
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
static FORCEINLINE void Set(u8* self, size_t offset, const T& value)
{
    T& field = Field<T>(self, offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}
using namespace WeaponFireMode;

struct ChangeTracker
{
    virtual void Changed(void*) = 0;
};
extern "C" bool IsActive_140FFD790(u8*);
extern "C" void PlayEvent_141010310(u8*, const char*, const char*, bool);

// @decomp va=0x141011200 symbol=Weapon_UpdateFireMode_141011200 status=cleaned name=Weapon_UpdateFireMode subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_UpdateFireMode_141011200(u8* self)
{
    if (self[0x2730] && !self[0x1584])
        return;

    float time = g_Globals_14D4EC368->curtime;
    if ((Field<int>(self, 0x1814) > 0 ||
        (Field<int>(self, 0x2750) == 0 && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);

    float& last = Field<float>(self, 0x1318);
    if (last != time)
    {
        reinterpret_cast<ChangeTracker*>(self + 0x1258)->Changed(&last);
        last = time;
    }

    const char* event = Field<const char*>(self, 0x2670);
    if (*event)
        PlayEvent_141010310(self, event, "", !IsActive_140FFD790(self));
    Set(self, 0x1584, byte(0));
}
