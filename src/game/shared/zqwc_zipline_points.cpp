// Weapons and combat: retrieves zipline control points, segment lengths, and point count.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
    Vector& operator=(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct Zipline
{
    struct Methods
    {
        void* slots[0x310 / 8];
        bool (*IsZipline)(Zipline*);
        void* reserved;
        bool (*IsAlternate)(Zipline*);
    }* methods;
    byte pad[0xb2c - 8];
    int alternateCount;
    byte pad1[0xb88 - 0xb30];
    Vector alternate[16];
    byte pad2[0xd38 - 0xc48];
    int count;
    byte pad3[0xf54 - 0xd3c];
    Vector points[16];
    float lengths[15];
};
}

// @decomp va=0x140fd8a90 symbol=GetZiplinePoints_140FD8A90 status=cleaned name=GetZiplinePoints subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GetZiplinePoints_140FD8A90(Zipline* self, Vector* points, float* lengths, int* count)
{
    if (self->methods->IsZipline(self))
    {
        *count = self->count;
        for (int i = 0; i < *count; ++i)
        {
            points[i] = self->points[i];
        }
        int segments = *count - 1;
        if (lengths)
            for (int i = 0; i < segments; ++i)
                lengths[i] = self->lengths[i];
    }
    else if (self->methods->IsAlternate(self))
    {
        *count = self->alternateCount;
        for (int i = 0; i < *count; ++i)
        {
            points[i] = self->alternate[i];
        }
        int segments = _mm_cvtsi128_si32(_mm_cvtsi32_si128(*count));
        if (lengths)
            for (int i = 0; i < segments - 1; ++i)
                lengths[i] = -1.f;
    }
    else
        *count = 0;
}


