// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry
{
    byte* entity;
    u32 serial;
    byte pad[20];
};
extern "C" Entry g_ClientEntries_141F33F58[];
extern "C" byte* g_ClientGlobals_14171F448;
extern "C" bool IsDisabled_140A55B60(byte*);
extern "C" float Zoom_140865D90(byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE byte* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const Entry& entry = g_ClientEntries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE void Increase(byte* self, byte* player, size_t offset)
{
    float delta, maximum;
    if (!Resolve(Field<u32>(player, 0x3dc)))
    {
        delta = Field<float>(self, 0x2008 + offset);
        maximum = Field<float>(self, 0x2020 + offset);
    }
    else if (Field<int>(player, 0x262c) == 2)
    {
        delta = Field<float>(self, 0x2000 + offset);
        maximum = Field<float>(self, 0x2018 + offset);
    }
    else
    {
        delta = Field<float>(self, 0x1ff8 + offset);
        maximum = Field<float>(self, 0x2010 + offset);
    }
    float next = Field<float>(self, 0x1380 + offset) + delta;
    Field<float>(self, 0x1380 + offset) = _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(maximum), _mm_set_ss(next)));
}
}

// @decomp va=0x140a44c70 size=392 symbol=IncreaseWeaponSpread_140a44c70 status=cleaned name=IncreaseWeaponSpread subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void IncreaseWeaponSpread_140a44c70(byte* self, byte* player)
{
    if (IsDisabled_140A55B60(self))
        return;
    float time = Field<float>(g_ClientGlobals_14171F448, 0x28);
    if ((Field<int>(self, 0x18a4) > 0 || (!Field<int>(self, 0x27e0) && !self[0x19f1])) && Field<int>(self, 0x2a4c) > 0)
        time = Field<float>(self, 0x1310);
    Field<float>(self, 0x1388) = time;
    if (Zoom_140865D90(player) < 0.5f)
        Increase(self, player, 0);
    Increase(self, player, 4);
}
