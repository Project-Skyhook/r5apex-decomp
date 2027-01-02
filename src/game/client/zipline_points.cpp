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
        void* slots[0x4e0 / 8];
        bool (*IsZipline)(Zipline*);
        void* reserved;
        bool (*IsAlternate)(Zipline*);
    }* methods;
    byte pad[0xa18 - 8];
    Vector alternate[80];
    int alternateCount;
    byte pad1[0xe40 - 0xddc];
    int count;
    Vector points[32];
    float lengths[31];
};
}

// @decomp va=0x140a14070 size=414 symbol=GetZiplinePoints_140A14070 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void GetZiplinePoints_140A14070(Zipline* self, Vector* points, float* lengths, int* __restrict count)
{
    if (self->methods->IsZipline(self))
    {
        *count = self->count;
        for (int i = 0; i < *count; ++i)
            points[i] = self->points[i];
        _ReadBarrier();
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
        _WriteBarrier();
        int segments = *count;
        if (lengths)
            for (int i = 0; i < segments - 1; ++i)
                lengths[i] = -1.f;
    }
    else
        *count = 0;
}
