// @decomp-ltcg
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>
#include <math.h>

namespace ClientTrace
{
struct Weapon
{
    template<class T> FORCEINLINE T& Field(int offset) {return *reinterpret_cast<T*>(reinterpret_cast<byte*>(this) + offset);}
    byte pad[0x1708];
    void* callbacks[34];
};

struct Vec { float x, y, z; };
struct alignas(16) Ray
{
    Vec start;
    int pad;
    Vec delta;
    int zeros[9];
    __m128 axis;
    void* transform;
    int flags;
    bool line;
    bool swept;
    short unused;
    void* user;
};
struct Filter
{
    void** table;
    int group;
    void* ignore;
    void* second;
    int flags;
};
struct Trace
{
    byte unused[16];
    Vec end;
    byte rest[0x164];
};
struct Engine
{
    void (**table)(Engine*, Ray*, int, Filter*, Trace*);
};

extern "C" Engine* g_Trace_14D413E80;
extern "C" void* g_Filter_141478F30;
extern "C" byte* g_Debug_14232E468;
extern "C" void DrawTrace_1405A9CA0(Trace*, const Vec*);

// @decomp va=0x140a51ab0 symbol=TraceOrigin_140A51AB0 status=cleaned name=TraceOrigin subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec* TraceOrigin_140A51AB0(Weapon* self, Vec* result, byte* owner, const Vec* end)
{
    if (self->Field<byte*>(0x16b8)[0x281])
    {
        Vec temp = *end;
        *result = temp;
        return result;
    }
    using Origin = void (*)(byte*, Vec*);
    Vec start;
    (*reinterpret_cast<Origin**>(owner))[0x638 / 8](owner, &start);
    float x = start.x - end->x;
    float y = start.y - end->y;
    float z = start.z - end->z;
    float distance = y * y + x * x + z * z;
    if (float(fabs(double(distance))) <= 0.0009765625f)
    {
        Vec temp = *end;
        _ReadWriteBarrier();
        *result = temp;
        return result;
    }
    Filter filter;
    filter.table = &g_Filter_141478F30;
    filter.ignore = owner;
    filter.second = nullptr;
    filter.flags = 15;
    Ray ray;
    ray.delta = {end->x - start.x, end->y - start.y, end->z - start.z};
    ray.swept = ray.delta.y * ray.delta.y + ray.delta.x * ray.delta.x + ray.delta.z * ray.delta.z != 0.f;
    *reinterpret_cast<u64*>(&ray.zeros[6]) = 0;
    *reinterpret_cast<u64*>(&ray.zeros[4]) = 0;
    ray.zeros[8] = 0;

    ray.transform = nullptr;
    ray.flags = 0;
    ray.user = nullptr;
    *reinterpret_cast<u64*>(&ray.zeros[2]) = 0;
    *reinterpret_cast<u64*>(&ray.zeros[0]) = 0;
    ray.pad = 0;
    filter.group = 0;
    Engine* engine = g_Trace_14D413E80;
    auto* table = engine->table;
    ray.axis = _mm_setr_ps(0,0,1,0);
    ray.line = true;
    ray.start.x = start.x;
    ray.start.y = start.y;
    ray.start.z = start.z;

    Trace trace;
    table[3](engine, &ray, 0x200420b, &filter, &trace);
    if (*reinterpret_cast<int*>(g_Debug_14232E468 + 0x6c))
        DrawTrace_1405A9CA0(&trace, end);
    Vec temp = trace.end;
    *result = temp;
    return result;
}
}


