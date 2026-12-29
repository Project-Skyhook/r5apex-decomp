// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: GetWeaponPattern implementation.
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

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}


namespace
{
struct Pattern
{
    byte header[32];
    float values[12];
};
struct Owner
{
    void* reserved[0x2e8/8];
    bool (*IsPlayer)(byte*);
};
}
extern "C" int g_PatternCount_14D4E6FBC;
extern "C" Pattern g_Patterns_14D4E7390[];
extern "C" float Zoom_140BEE700(byte*);

static FORCEINLINE Pattern* Lookup(int index)
{
    return index > 0 && index < g_PatternCount_14D4E6FBC ? g_Patterns_14D4E7390 + index : nullptr;
}

static DECOMP_NOINLINE float Blend_14101A5C0(byte* self)
{
    float duration = Field<float>(self, 0x1de8);
    float current = Field<float>(self, 0x128c);
    if (duration == 0.f)
        return current;
    float time = Field<float>(g_WeaponGlobals_14D4EC368, 0x28);
    if ((Field<int>(self, 0x1814) > 0 || (!Field<int>(self, 0x2750) && !self[0x1961])) && Field<int>(self, 0x29bc) > 0)
        time = Field<float>(self, 0x1200);
    float start = Field<float>(self, 0x1288);
    if (start > time)
        return current;
    float value = current + (time - start) * float(1.0 / duration);
    return value < 0.f ? 0.f : value > 1.f ? 1.f : value;
}

// @decomp va=0x141019ec0 symbol=GetWeaponPattern_141019EC0 status=cleaned name=GetWeaponPattern subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool GetWeaponPattern_141019EC0(byte* self, float* out)
{
    byte* player = Resolve(Field<u32>(self, 0x11f0));
    if (!player || !Field<Owner*>(player, 0)->IsPlayer(player))
        player = nullptr;
    Pattern* source = Lookup(Field<int>(self, 0x1dd8));
    if (!source)
        return false;
    Pattern* target = Lookup(Field<int>(self, 0x1ddc));
    Pattern blended;
    if (target && source != target)
    {
        float t = Blend_14101A5C0(self);
        blended.values[0] = (target->values[0] - source->values[0]) * t + source->values[0];
        blended.values[1] = (target->values[1] - source->values[1]) * t + source->values[1];
        blended.values[2] = (target->values[2] - source->values[2]) * t + source->values[2];
        blended.values[3] = (target->values[3] - source->values[3]) * t + source->values[3];
        blended.values[4] = (target->values[4] - source->values[4]) * t + source->values[4];
        blended.values[5] = (target->values[5] - source->values[5]) * t + source->values[5];
        blended.values[7] = (target->values[7] - source->values[7]) * t + source->values[7];
        blended.values[6] = (target->values[6] - source->values[6]) * t + source->values[6];
        blended.values[8] = (target->values[8] - source->values[8]) * t + source->values[8];
        blended.values[10] = (target->values[10] - source->values[10]) * t + source->values[10];
        blended.values[9] = (target->values[9] - source->values[9]) * t + source->values[9];
        blended.values[11] = (target->values[11] - source->values[11]) * t + source->values[11];
        source = &blended;
    }
    float zoom = Zoom_140BEE700(player);
    out[0] = (source->values[6] - source->values[0]) * zoom + source->values[0];
    out[1] = (source->values[7] - source->values[1]) * zoom + source->values[1];
    out[2] = (source->values[8] - source->values[2]) * zoom + source->values[2];
    out[3] = (source->values[9] - source->values[3]) * zoom + source->values[3];
    out[4] = (source->values[10] - source->values[4]) * zoom + source->values[4];
    out[5] = (source->values[11] - source->values[5]) * zoom + source->values[5];
    return true;
}
