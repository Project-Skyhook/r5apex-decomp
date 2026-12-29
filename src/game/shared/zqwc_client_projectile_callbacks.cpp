// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: Client projectile callbacks.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Callback
{
    void (*function)(byte*);
    u64 data;
    int flags;
};
struct ThinkSlot
{
    Callback callback;
    byte reserved[12];
    int tick;
    byte pad[8];
};
struct GlobalState
{
    byte pad[0x10];
    float time;
};
}

extern "C" GlobalState* g_ThinkGlobals_14171F448;
extern "C" int FindThink_1407D6F10(byte*, const char*);
extern "C" int RegisterThink_1407D6FA0(byte*, const char*);
extern "C" void UpdateThink_1407D7290(byte*, float, const char*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_1407D6F10(self, name);
    if (index == -1)
        index = RegisterThink_1407D6FA0(self, name);
    return index;
}

static FORCEINLINE void Schedule(byte* self, const char* name, void (*callback)(byte*))
{
    Callback thunk = {callback, 0, 0};
    int index = GetIndex(self, name);
    Field<ThinkSlot*>(self, 0x788)[index].callback = thunk;
    UpdateThink_1407D7290(self, g_ThinkGlobals_14171F448->time, name);
}

extern "C" void ProjectileThink_1409E54A0(byte*);
extern "C" void Warn_140464C60(const char*, ...);
extern "C" const char* g_Velocity_14172C2F8;
extern "C" const char* g_Position_14172C310;

// @decomp va=0x1409e46d0 symbol=ProjectileCallbacks_1409E46D0 status=cleaned name=ProjectileCallbacks subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileCallbacks_1409E46D0(byte* self)
{
    byte*& def = Field<byte*>(self, 0x1330);
    if (def)
    {
        Field<void*>(self, 0x24a0) = Field<void*>(def, 0x230);
        Field<void*>(self, 0x24a8) = Field<void*>(def, 0x238);
        Field<void*>(self, 0x24b0) = Field<void*>(def, 0x240);
        Field<void* volatile>(self, 0x24b8) = Field<void*>(def, 0x248);
        Field<void*>(self, 0x24c0) = Field<void*>(def, 0x250);
        if (Field<void*>(self, 0x24b8) && Field<void*>(self, 0x24c0))
        {
            Warn_140464C60("Weapon %s has both %s and %s defined; pick one", def + 6, g_Velocity_14172C2F8, g_Position_14172C310);
            Field<void*>(self, 0x24b8) = nullptr;
        }
    }
    else
    {
        Field<void*>(self, 0x24a0) = nullptr;
        Field<void*>(self, 0x24a8) = nullptr;
        Field<void*>(self, 0x24b0) = nullptr;
        Field<void*>(self, 0x24b8) = nullptr;
        Field<void*>(self, 0x24c0) = nullptr;
    }
    using Query = bool (*)(byte*);
    if (!Field<Query*>(self, 0)[0x3c0/8](self))
        return;
    if (!Field<void*>(self, 0x24b8) && !Field<void*>(self, 0x24c0))
    {
        Callback thunk = {nullptr, 0, -1};
        int index = GetIndex(self, "PST");
        Field<ThinkSlot*>(self, 0x788)[index].callback = thunk;
        int& tick = Field<ThinkSlot*>(self, 0x788)[GetIndex(self, "PST")].tick;
        if (tick != -1)
            tick = -1;
        unsigned& flags = Field<unsigned>(self, 0x58);
        if (!(_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> 22)) & 1) && Field<int>(self, 0x50c) < 0)
        {
            for (int i = 0; i < Field<int>(self, 0x7a0); ++i)
                if (Field<ThinkSlot*>(self, 0x788)[i].tick >= 0)
                    return;
            flags |= 1 << 22;
        }
    }
    else
        Schedule(self, "PST", ProjectileThink_1409E54A0);
}


