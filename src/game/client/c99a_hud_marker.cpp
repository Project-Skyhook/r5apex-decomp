// @decomp-flags /fp:precise
#include <math.h>
// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace {
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Time {
    byte pad[16];
    float current;
};
struct Random {
    struct Methods {
        void* slots[2];
        float (*Range)(Random*, float, float);
    }* methods;
};
extern "C" Time* time_14171F448;
extern "C" Random* random_14D415020;
extern "C" float minimum_163FEA524;
extern "C" float originX_167215060, originY_167215064, originZ_167215068;
struct Vector {
    float x, y, z;

    FORCEINLINE void Normalize()
    {
        float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
        float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(minimum_163FEA524)));
        x *= scale;
        y *= scale;
        z *= scale;
    }
};
extern "C" Vector origins_164323548[];
extern "C" void* Realloc_140461330(void*, size_t);
struct Marker {
    float strength, end, start;
    Vector direction;
};
struct Hud {
    byte pad[0x284];
    float spread;
    byte pad2[0x1c];
    float duration;
    byte pad3[0x28];
    Marker* data;
    s64 capacity;
    s64 grow;
    int count;
    byte pad4[0x24];
    int client;

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            s64 prior = nNewSize - 1;
            nGrowSize -= prior % nGrowSize;
            unsigned __int64 val;
            _addcarry_u64(0, nGrowSize, prior, &val);
            nAllocationCount = val;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 2;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (grow < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(capacity, grow, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        capacity = nNew;
        Marker*& storage = data;
        if (storage)
            data = static_cast<Marker*>(Realloc_140461330(data, capacity * sizeof(Marker)));
        else
        {
            size_t bytes = nNew * sizeof(Marker);
            data = static_cast<Marker*>(Memory()->Allocate(bytes));
        }
    }
};
}

// @decomp va=0x1409762f0 symbol=Hud_Marker_1409762F0 status=cleaned name=HudElement::AddMarker subsys=hud_and_rui
extern "C" void Hud_Marker_1409762F0(Hud* self, const Vector* position, float strength)
{
    if (originX_167215060 == position->x && originY_167215064 == position->y && originZ_167215068 == position->z)
        return;
    Marker marker;
    marker.strength = strength;
    marker.start = time_14171F448->current;
    marker.end = marker.start + self->duration;
    const Vector& origin = origins_164323548[self->client];
    Vector direction;
    direction.x = position->x - origin.x;
    direction.y = position->y - origin.y;
    direction.z = position->z - origin.z;
    float l2 = direction.y * direction.y;
    l2 += direction.x * direction.x;
    l2 += direction.z * direction.z;
    float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(l2)));
    float scale = 1.0f / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_set_ss(minimum_163FEA524)));
    direction.x = direction.x * scale + random_14D415020->methods->Range(random_14D415020, -self->spread, self->spread);
    direction.y = direction.y * scale + random_14D415020->methods->Range(random_14D415020, -self->spread, self->spread);
    direction.z = direction.z * scale + random_14D415020->methods->Range(random_14D415020, -self->spread, self->spread);
    marker.direction = direction;
    marker.direction.Normalize();
    int index = self->count;
    s64 needed = index + 1;
    if (needed - self->capacity > 0)
        self->EnsureCapacity(needed);
    ++self->count;
    self->data[index] = marker;
}
