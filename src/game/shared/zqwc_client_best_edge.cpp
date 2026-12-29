// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"

namespace ClientBestEdge
{
struct Vector
{
    float x,y,z;
    FORCEINLINE float LengthSquared() const
    {
        return x*x+y*y+z*z;
    }
};
struct Face
{
    int count;
    byte pad[16];
};
struct Hull
{
    byte pad[8];
    int count;
    byte reserved[12];
    Vector* vertices;
    byte gap[8];
    byte* indices;
    byte tail[0x14];
    Face faces[1];
};

// @decomp va=0x140a7fcb0 symbol=FindHullEdge_140A7FCB0 status=cleaned name=FindHullEdge subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE byte FindHullEdge_140A7FCB0(Hull* hull, byte id, const Vector& dir, float* score)
{
    int count = hull->count;
    const Face* face = hull->faces;
    const byte* indices = hull->indices;
    byte best = 255;
    float maximum = 0.f;
    *score = 0.f;
    do
    {
        int n = face->count;
        const byte* index = indices;
        byte prev = indices[n-1];
        do
        {
            byte curr = *index;
            if (curr == id || prev == id)
            {
                const Vector& b = hull->vertices[prev];
                const Vector& a = hull->vertices[curr];
                Vector edge = {a.x-b.x,a.y-b.y,a.z-b.z};
                Vector cross = {dir.y*edge.z-dir.z*edge.y, dir.z*edge.x-dir.x*edge.z, dir.x*edge.y-dir.y*edge.x};
                float value = cross.LengthSquared()/edge.LengthSquared();
                if (value > maximum)
                {
                    maximum = value;
                    best = id == curr ? prev : curr;
                }
            }
            ++index;
            prev = curr;
        } while (--n);
        ++face;
        indices += 32;
    } while (--count);
    *score = maximum;
    return maximum > 0.f ? best : 255;
}
}


