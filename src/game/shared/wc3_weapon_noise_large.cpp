// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: EmitWeaponNoise implementation.
#include "tier0/platform.h"

extern "C" byte* g_WeaponGlobals_14D4EC368;
#include <intrin.h>
#include <cstring>

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}



static DECOMP_NOINLINE float EffectiveTime_1410038B0(byte* self)
{
    byte* globals = g_WeaponGlobals_14D4EC368;
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        return Field<float>(self, 0x1200);
    return Field<float>(globals, 0x28);
}

static FORCEINLINE void Changed(byte* self)
{
    short index = Field<short>(self, 0x58);
    if (index != -1)
        _InterlockedOr16(Field<short*>(g_WeaponGlobals_14D4EC368, 0x78) + 0x20 + index, 0x200);
}

static FORCEINLINE void SetTime(byte* self, size_t offset, float time)
{
    if (Field<float>(self, offset) != time)
    {
        Changed(self);
        Field<float>(self, offset) = time;
    }
}
namespace
{
struct EntityEntry { byte* entity; u32 serial; byte pad[36]; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}




struct RandomStream
{
    struct Methods
    {
        void (*Seed)(RandomStream*, int);
        int (*GetSeed)(RandomStream*);
    }* methods;
};
extern "C" RandomStream g_Random_14241D000;
extern "C" bool Suppress_140FFD790(byte*);
extern "C" bool Ignore_140B55BB0(byte*);
extern "C" void UpdatePosition_140D00790(byte*);
extern "C" void Emit_140E06BD0(int, byte*, int, float, byte*, int, void*);

// @decomp va=0x141010fc0 symbol=EmitWeaponNoise_141010FC0 status=cleaned name=EmitWeaponNoise subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void EmitWeaponNoise_141010FC0(byte* self, float radius, float duration, bool update)
{
    RandomStream* stream = &g_Random_14241D000;
    int seed = stream->methods->GetSeed(stream);
    byte* owner = Resolve(Field<u32>(self, 0x11f0));
    if (update && !Suppress_140FFD790(self) && owner)
    {
        using IsPlayer = bool(*)(byte*);
        if (Field<IsPlayer*>(owner, 0)[0x2e8 / 8](owner) && Ignore_140B55BB0(owner))
            return;
        SetTime(owner, 0x15c0, EffectiveTime_1410038B0(self));
        if (Resolve(Field<u32>(owner, 0x15c4)) != self)
        {
            Changed(owner);
            Field<u32>(owner, 0x15c4) = Field<u32>(self, 8);
        }
    }
    byte* source = Resolve(Field<u32>(self, 0x11f0));
    if (source)
    {
        if (byte(Field<u32>(source, 0x230) >> 11) & 1)
            UpdatePosition_140D00790(source);
    }
    else
    {
        if (byte(Field<u32>(self, 0x230) >> 11) & 1)
            UpdatePosition_140D00790(self);
        source = self;
    }
    Emit_140E06BD0(0x200001, source + 0x450, int(radius), duration, owner, 1, nullptr);
    stream->methods->Seed(stream, seed);
}
