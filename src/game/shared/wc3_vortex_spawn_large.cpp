// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: CVortexSphere::SpawnVortexSphere implementation.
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

static FORCEINLINE void MarkChanged(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(g_ThinkGlobals_14D4EC368->flags + index + 32, 0x200);
}

extern "C" void BaseSpawnVortex_140CFA810(byte*);
extern "C" void SetSolid_140B72690(byte*, int);
extern "C" void SetFlags_140B72A90(byte*, int);
extern "C" void UpdateCollision_140B75390(byte*);
extern "C" void UpdateBounds_140B75090(byte*);
extern "C" void UpdatePartition_140B74D70(byte*);

// @decomp va=0x140fbf830 symbol=SpawnVortexSphere_140FBF830 status=cleaned name=CVortexSphere::SpawnVortexSphere subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void SpawnVortexSphere_140FBF830(byte* self)
{
    BaseSpawnVortex_140CFA810(self);
    byte* collision = self + 0x328;
    SetSolid_140B72690(collision, 5);
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 15);
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 0x1000);
    if (collision[0x34])
    {
        using Notify = void (*)(byte*, byte*);
        Field<Notify>(Field<byte*>(collision, 0), 0x110)(collision, collision + 0x34);
        collision[0x34] = 0;
    }

    byte* entity = Field<byte*>(collision, 8);
    short index = Field<short>(entity, 0x58);
    if ((index == -1 ? false : int(index) != 0) || (byte(Field<u32>(entity, 0x230) >> 9) & 1))
    {
        collision[0x30] = 1;
        UpdateCollision_140B75390(collision);
    }
    SetFlags_140B72A90(collision, Field<int>(collision, 0x28) | 0x4000);
    UpdateBounds_140B75090(collision);
    UpdatePartition_140B74D70(collision);

    if ((byte(Field<u32>(self, 0x5b4) >> 3) & 1) && Field<float>(self, 0xb18) == 0.f)
    {
        float diameter = 2.f * Field<float>(self, 0xb14);
        if (Field<float>(self, 0xb18) != diameter)
        {
            MarkChanged(self);
            Field<float>(self, 0xb18) = diameter;
        }
    }
}
