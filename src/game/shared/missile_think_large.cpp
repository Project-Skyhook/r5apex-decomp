// @decomp-flags /fp:precise
// Source Engine: Missile entity virtual tick/state update (CMissile::vfunc_66).
#include "tier0/platform.h"
#include <intrin.h>

namespace MissileThink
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
using namespace MissileThink;

using ThinkFn = void (*)(u8*);
using ChangedFn = void (*)(u8*, void*);
extern "C" void MissileThink_140FC8720(u8*);
extern "C" void Update_140D00790(u8*);
extern "C" void SetNextThink_140B5CEC0(u8*, float, const char*);

// @decomp va=0x140fc85d0 symbol=Missile_VFunc66_140FC85D0 status=cleaned name=CMissile::vfunc_66 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Missile_VFunc66_140FC85D0(u8* self)
{
    Set(self, 0x4a4, byte(0));
    u32& flags = Field<u32>(self, 0x234);
    u32 value = flags & ~0x800u;
    if (flags != value)
    {
        Field<ChangedFn*>(self, 0)[0x6f8 / 8](self, &flags);
        flags = value;
    }
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        Update_140D00790(self);
    Field<ThinkFn>(self, 0x38) = MissileThink_140FC8720;
    SetNextThink_140B5CEC0(self, g_Globals_14D4EC368->time, nullptr);
    Globals* globals = g_Globals_14D4EC368;
    Field<float>(self, 0x24a0) = globals->time + 1.5f;
    Field<float>(self, 0x24a4) = float(globals->time + 0.75);
}
