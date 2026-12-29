// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

struct Vector
{
    float x, y, z;
};

struct Source
{
    unsigned flags;
    Vector center;
    float radius;
    byte pad[60];
};

struct Result
{
    byte pad[76];
    unsigned packed;
};

struct Candidate
{
    unsigned index;
    float distance;
};

extern "C" unsigned g_Active_14B37BD20;
extern "C" Source g_Sources_16073A2C0[];

// @decomp va=0x1402434e0 symbol=SelectNearest_1402434E0 status=matched name=sub_1402434e0 subsys=engine_core
extern "C" void SelectNearest_1402434E0(const Vector* origin, float radius, Result* result, unsigned required, unsigned excluded)
{
    Candidate candidates[5];
    unsigned count = 0;
    unsigned mask = g_Active_14B37BD20;
    while (mask)
    {
        unsigned long index;
        _BitScanForward(&index, mask);
        mask &= ~(1u << index);
        const Source& source = g_Sources_16073A2C0[int(index)];
        if ((source.flags & excluded) || (source.flags & required) != required)
            continue;
        float dx = source.center.x - origin->x;
        float dy = source.center.y - origin->y;
        float dz = source.center.z - origin->z;
        float d = dx * dx + dy * dy + dz * dz;
        float range = radius + source.radius;
        if (d > range * range)
            continue;
        candidates[count].index = index;
        candidates[count].distance = d;
        if (count < 4)
        {
            ++count;
            continue;
        }
        for (size_t i = 1; i < 5; ++i)
        {
            if (candidates[i].distance >= candidates[i - 1].distance)
                continue;
            Candidate item = candidates[i];
            size_t j = i;
            do
            {
                candidates[j] = candidates[j - 1];
                --j;
            } while (j && candidates[j - 1].distance > item.distance);
            candidates[j] = item;
        }
    }
    unsigned packed = 0;
    for (unsigned i = 0; i < count; ++i)
        packed = (packed << 8) | candidates[i].index | 0x80;
    result->packed = packed;
}
