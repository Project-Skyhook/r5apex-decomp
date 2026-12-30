// @decomp-flags /fp:precise
#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Rope
{
    struct Methods { void* pad[116]; void (*SetTime)(Rope*, float); }* methods;
    byte pad[0xb50 - 8];
    u32 flags;
    byte gap[0xb68 - 0xb54];
    Vector* points;
    byte space[0xdd8 - 0xb70];
    int count;
    byte reserved[0xe68 - 0xddc];
    float velocity;
};
struct Entry { Rope* rope; int previous; int next; };
struct Engine
{
    struct Methods { void* pad[246]; bool (*IsPaused)(Engine*); }* methods;
};
extern "C" Entry* g_Entries_1422D7D10;
extern "C" int g_First_1422D7D28;
extern "C" Engine* g_Engine_14D415040;
}

// @decomp va=0x1406c22c0 symbol=ApplyRopeImpulse_1406C22C0 status=cleaned name=ApplyRopeImpulse subsys=client_entities
extern "C" DECOMP_NOINLINE void ApplyRopeImpulse_1406C22C0(const Vector& center, float radius, float strength)
{
    for (int index = g_First_1422D7D28; index != -1; index = g_Entries_1422D7D10[index].next)
    {
        Rope* rope = g_Entries_1422D7D10[index].rope;
        if (g_Engine_14D415040->methods->IsPaused(g_Engine_14D415040) || (u8(rope->flags >> 10) & 1))
            continue;
        int count = rope->count;
        bool hit = false;
        if (count <= 0)
            continue;
        for (u32 i = 0; i < u32(count); ++i)
        {
            _ReadWriteBarrier();
            const Vector& p = rope->points[i];
            float x = p.x - center.x;
            float y = p.y - center.y;
            float z = p.z - center.z;
            float weight = 1.0f - _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x*x + y*y + z*z))) / radius;
            if (weight >= 0)
            {
                hit = true;
                rope->velocity -= weight * strength;
            }
        }
        if (hit)
            rope->methods->SetTime(rope, -1293.0f);
    }
}
