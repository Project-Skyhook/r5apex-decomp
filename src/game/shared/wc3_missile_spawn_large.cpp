// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CMissile::SpawnMissile implementation.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte unused[0x30];
    float interval;
    byte gap[0x30];
    short* flags;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

using Think = void (*)(byte*);
extern "C" void SetMoveType_140CFA4A0(byte*, int, int);
extern "C" void MissileIgnite_140FC9010(byte*);
extern "C" void SetNextThink_140B5CEC0(byte*, float, const char*);

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

extern "C" void ProjectileSpawn_140FAA330(byte*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void MissileTouch_140FC8DC0(byte*, void*);
extern "C" void UpdateTransform_140D00790(byte*);

template<class Fn>
static FORCEINLINE Fn Method(byte* self, int offset)
{
    return Field<Fn>(Field<byte*>(self, 0), offset);
}

// @decomp va=0x140fc83c0 symbol=SpawnMissile_140FC83C0 status=cleaned name=CMissile::SpawnMissile subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SpawnMissile_140FC83C0(byte* self)
{
    Method<Think>(self, 0xc0)(self);
    ProjectileSpawn_140FAA330(self);
    SetSolid_140B72690(self + 0x328, 2);
    if (Field<int>(self, 0x3a4) != 15)
    {
        MarkChanged(self);
        Field<int>(self, 0x3a4) = 15;
    }
    Field<decltype(&MissileTouch_140FC8DC0)>(self, 0x490) = MissileTouch_140FC8DC0;
    SetMoveType_140CFA4A0(self, 5, 3);
    Field<Think>(self, 0x38) = MissileIgnite_140FC9010;
    SetNextThink_140B5CEC0(self, g_ThinkGlobals_14D4EC368->time + 0.3f, nullptr);
    Method<void (*)(byte*, float)>(self, 0x4a0)(self, 200.f);

    if (self[0x4a4])
    {
        MarkChanged(self);
        self[0x4a4] = 0;
    }
    using Notify = void (*)(byte*, byte*);
    int flags = Field<int>(self, 0x234) & ~0x800;
    if (Field<int>(self, 0x234) != flags)
    {
        Method<Notify>(self, 0x6f8)(self, self + 0x234);
        Field<int>(self, 0x234) = flags;
    }
    if (Field<int>(self, 0x4a8))
    {
        MarkChanged(self);
        Field<int>(self, 0x4a8) = 0;
    }
    if (Field<int>(self, 0x488) != 100)
    {
        Method<Notify>(self, 0x7a0)(self, self + 0x488);
        Field<int>(self, 0x488) = 100;
    }
    if (Field<int>(self, 0x48c) != Field<int>(self, 0x488))
    {
        Method<Notify>(self, 0x7b8)(self, self + 0x48c);
        Field<int>(self, 0x48c) = Field<int>(self, 0x488);
    }
    Field<float>(self, 0x24ec) = 0.f;
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        UpdateTransform_140D00790(self);
    Field<float>(self, 0x238c) = Field<float>(self, 0x450);
    Field<float>(self, 0x2390) = Field<float>(self, 0x454);
    Field<float>(self, 0x2394) = Field<float>(self, 0x458);
}
