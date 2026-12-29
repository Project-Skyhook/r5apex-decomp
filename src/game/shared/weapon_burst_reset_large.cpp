// @decomp-flags /fp:precise
// Source Engine: Resets the networked weapon burst timer state.
#include "tier0/platform.h"
#include <intrin.h>

namespace WeaponBurst
{
struct Globals
{
    u8 pad[0x78];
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
extern "C" float GetRate_14101BE50(u8*);
extern "C" void SetAttackTime_140E85E50(u8*, float);
}
using namespace WeaponBurst;

// @decomp va=0x141004970 symbol=Weapon_ResetBurstTime_141004970 status=cleaned name=Weapon_ResetBurstTime subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Weapon_ResetBurstTime_141004970(u8* self)
{
    float first = Field<float>(self, 0x11f8);
    float second = Field<float>(self, 0x11fc);
    float time = first > second ? first : second;
    float rate = GetRate_14101BE50(self);
    float interval = rate != 0.0f ? 1.0f / rate : 0.0f;
    SetAttackTime_140E85E50(self, (time + Field<float>(self, 0x1818)) - (interval + Field<float>(self, 0x180c)));
    Set(self, 0x155c, Field<int>(self, 0x1814));
    Set(self, 0x1560, 0);
}
