// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: Server projectile callbacks.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct ThinkSlot
{
    void (*callback)(byte*);
    byte pad[16];
    int tick;
};
struct GlobalState
{
    byte pad[0x10];
    float time;
    byte reserved[0x30];
    float interval;
};
}

extern "C" GlobalState* g_ThinkGlobals_14D4EC368;
extern "C" int FindThink_140B5CCB0(byte*, const char*);
extern "C" int RegisterThink_140B5CD50(byte*, const char*);
extern "C" void SetThinkActive_140B5D0B0(byte*, bool);
// The notification reads the entity in RDX and ignores the flags in ECX.
extern "C" void Notify_140D36A30(unsigned, byte*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE int GetIndex(byte* self, const char* name)
{
    int index = FindThink_140B5CCB0(self, name);
    if (index == -1)
        index = RegisterThink_140B5CD50(self, name);
    return index;
}

extern "C" void ProjectileThink_140FABD80(byte*);
extern "C" void Warn_140464C60(const char*, ...);
extern "C" const char* g_Velocity_14172C2F8;
extern "C" const char* g_Position_14172C310;

// @decomp va=0x140fab010 symbol=ProjectileCallbacks_140FAB010 status=cleaned name=ProjectileCallbacks subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ProjectileCallbacks_140FAB010(byte* self)
{
    byte*& def = Field<byte*>(self, 0x1228);
    if (def)
    {
        Field<void*>(self, 0x2398) = Field<void*>(def, 0x230);
        _ReadWriteBarrier();
        Field<void*>(self, 0x23a0) = Field<void*>(def, 0x238);
        Field<void*>(self, 0x23a8) = Field<void*>(def, 0x240);
        Field<void* volatile>(self, 0x23b0) = Field<void*>(def, 0x248);
        void* position = Field<void*>(def, 0x250);
        Field<void*>(self, 0x23b8) = position;
        _ReadWriteBarrier();
        if (Field<void*>(self, 0x23b0) && position)
        {
            Warn_140464C60("Weapon %s has both %s and %s defined; pick one", def + 6, g_Velocity_14172C2F8, g_Position_14172C310);
            Field<void*>(self, 0x23b0) = nullptr;
        }
    }
    else
    {
        Field<void*>(self, 0x2398) = nullptr;
        Field<void*>(self, 0x23a0) = nullptr;
        Field<void*>(self, 0x23a8) = nullptr;
        Field<void*>(self, 0x23b0) = nullptr;
        Field<void*>(self, 0x23b8) = nullptr;
        _ReadWriteBarrier();
    }
    if (!Field<void*>(self, 0x23b0) && !Field<void*>(self, 0x23b8))
    {
        int index = GetIndex(self, "PST");
        Field<ThinkSlot*>(self, 0x98)[index].callback = nullptr;
        index = GetIndex(self, "PST");
        int& tick = Field<ThinkSlot*>(self, 0x98)[index].tick;
        if (tick != -1)
            tick = -1;
        SetThinkActive_140B5D0B0(self, false);
    }
    else
    {
        int index = GetIndex(self, "PST");
        Field<ThinkSlot*>(self, 0x98)[index].callback = ProjectileThink_140FABD80;
        float time = g_ThinkGlobals_14D4EC368->time;
        int next = time == -1.f ? -1 : int(time / g_ThinkGlobals_14D4EC368->interval + 0.5f);
        index = GetIndex(self, "PST");
        int& tick = Field<ThinkSlot*>(self, 0x98)[index].tick;
        if (tick != next)
            tick = next;
        unsigned flags = Field<unsigned>(self, 0x230);
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(flags >> 22)) & 1)
        {
            if (next != -1)
                Field<unsigned>(self, 0x230) = (flags &= ~(1u << 22));
        }
        else if (next == -1 && Field<int>(self, 0xc4) < 0)
        {
            for (int i = 0; i < Field<int>(self, 0xb0); ++i)
                if (Field<ThinkSlot*>(self, 0x98)[i].tick >= 0)
                    goto done;
            Field<unsigned>(self, 0x230) = (flags |= 1 << 22);
        }
    done:
        Notify_140D36A30(flags, self);
    }
}


