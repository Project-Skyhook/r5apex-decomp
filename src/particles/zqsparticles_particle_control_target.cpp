#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vector { float x, y, z; };
#pragma pack(push, 4)
struct Position { u64 xy; u32 z; };
#pragma pack(pop)
struct Target { byte pad[8]; unsigned handle; };
struct ParticleSystem
{
    struct Methods
    {
        void* reserved[0xf8 / 8];
        void (*Attach)(ParticleSystem*, Target*, int);
    }* methods;
    byte pad[0x58 - 8];
    short index;
    byte pad5a[0x78 - 0x5a];
    const char* classname;
    byte pad80[0xb60 - 0x80];
    Position positions[5];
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
extern "C" const Vector g_ZeroOrigin_167215060;
extern "C" const Vector g_ZeroAngles_167215070;
extern "C" void SetOrigin_140D02110(ParticleSystem*, const Vector*);
extern "C" void SetAngles_140D02300(ParticleSystem*, const Vector*);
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

// @decomp va=0x140b82bf0 symbol=SetParticleControlTarget_140B82BF0 status=cleaned name=SetParticleControlTarget subsys=particles
extern "C" DECOMP_NOINLINE void SetParticleControlTarget_140B82BF0(ParticleSystem* self, int slot, Target* target)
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
        self->methods->Attach(self, target, -1);
        SetOrigin_140D02110(self, &g_ZeroOrigin_167215060);
        SetAngles_140D02300(self, &g_ZeroAngles_167215070);
        return;
    }
    if (static_cast<unsigned>(index - 1) <= 4)
    {
        MarkChanged(self, 0x200);
        const auto positionIndex = _mm_cvtsi128_si64(_mm_cvtsi64_si128(index - 1));
        self->positions[positionIndex].xy = 0;
        self->positions[positionIndex].z = 0;
        MarkChanged(self, 0x200);
        self->handles[index - 1] = target ? target->handle : ~0u;
        MarkChanged(self, 0x200);
        self->states[index - 1] = 1;
        MarkChanged(self, 0x200);
        self->pending[index - 1] = false;
    }
    else
        Report_1408DDB70("Cannot set control point %d (max %d)", slot, 6);
}




