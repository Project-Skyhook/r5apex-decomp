#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"

namespace
{
struct ParticleSystem
{
    void** methods;
    byte pad[0x58 - 8];
    short index;
    byte pad5a[0x78 - 0x5a];
    const char* classname;
    byte pad80[0xb60 - 0x80];
    Vector positions[5];
    unsigned handles[5];
    int states[5];
    bool pending[5];
    byte padbc9[3];
    int attached;
};
struct Globals
{
    byte pad[0x78];
    struct State
    {
        byte pad[0x40];
        short dirty[65536];
    }* state;
};
extern "C" Globals* g_Globals_14D4EC368;
extern "C" void Report_1408DDB70(const char*, ...);

static FORCEINLINE void MarkChanged(ParticleSystem* self, short flag)
{
    const short index = static_cast<short>(_mm_cvtsi128_si32(_mm_cvtsi32_si128(static_cast<u16>(self->index))));
    if (index != -1)
        _InterlockedOr16(&g_Globals_14D4EC368->state->dirty[index], flag);
}

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    const auto* a = reinterpret_cast<const byte*>(left);
    const auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}
}

extern "C" void Detach_140CFC360(ParticleSystem*);
extern "C" void SetOrigin_140D01340(ParticleSystem*, const Vector*);

// @decomp va=0x140b828a0 symbol=SetParticleControlPoint_140B828A0 status=cleaned name=SetParticleControlPoint subsys=particles
extern "C" DECOMP_NOINLINE void SetParticleControlPoint_140B828A0(ParticleSystem* self, int slot, const Vector* pos)
{
    if (!self || Compare_140466D30(self->classname ? self->classname : "", "info_particle_system"))
    {
        Report_1408DDB70("Entity is not a particle system");
        return;
    }
    const ptrdiff_t index = slot;
    if (!index)
    {
        if (self->attached != 1)
        {
            MarkChanged(self, 0x200);
            self->attached = 1;
        }
        Detach_140CFC360(self);
        SetOrigin_140D01340(self, pos);
        return;
    }
    if (static_cast<unsigned>(index - 1) <= 4)
    {
        MarkChanged(self, 0x200);
        self->pending[index - 1] = false;
        MarkChanged(self, 0x200);
        const __m128i address = _mm_cvtsi64_si128(reinterpret_cast<s64>(pos));
        pos = reinterpret_cast<const Vector*>(_mm_cvtsi128_si64(address));
        Vector& v = self->positions[index - 1];
        v.x = pos->x;
        v.y = pos->y;
        v.z = pos->z;
        MarkChanged(self, 0x200);
        self->states[index - 1] = 11;
    }
    else
        Report_1408DDB70("Cannot set control point %d (max %d)", slot, 6);
}
