// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Vector
{
    float x, y, z;
};
struct Obstacle
{
    int type;
    int handle;
    Vector position;
    float start;
    float expiration;
    float height;
    float radius;
};
struct ObstacleList
{
    Obstacle* elements;
    size_t capacity, grow;
    int count;
};
struct Entity
{
    byte reserved[8];
    int handle;
};
struct Globals
{
    byte reserved[16];
    float curtime;
};
extern "C" Globals* gpGlobals_14D4EC368;
extern "C" void Grow_140F3E6D0(ObstacleList*, int);
}

extern "C" void* Move_14119E100(void*, const void*, size_t);

// @decomp va=0x140eff600 symbol=AddStaticObstacle_140EFF600 status=cleaned name=AddStaticObstacle subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void AddStaticObstacle_140EFF600(ObstacleList* list, const Vector& position,
    float radius, float duration, float height)
{
    for (int i = 0; i < list->count; ++i)
    {
        Obstacle& obstacle = list->elements[i];
        const Vector& v = obstacle.position;
        union { float dx; unsigned xBits; };
        dx = position.x - v.x;
        float dy = position.y - v.y;
        float dz = position.z - v.z;
        if (0.0009765625f > dx * dx + dy * dy + dz * dz)
        {
            float timeLeft = obstacle.expiration - gpGlobals_14D4EC368->curtime;
            duration = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(duration), _mm_set_ss(timeLeft)));
            s64 tail = list->count - i - 1;
            if (tail > 0)
                Move_14119E100(&list->elements[i], &list->elements[i + 1], sizeof(Obstacle) * tail);
            --list->count;
            break;
        }
    }
    int index = list->count;
    Grow_140F3E6D0(list, 1);
    Globals* globals = gpGlobals_14D4EC368;
    list->elements[index].handle = -1;
    Obstacle* elements = list->elements;
    auto& item = elements[index];
    item.type = 0;
    item.handle = -1;
    item.position.x = position.x;
    item.position.y = position.y;
    item.position.z = position.z;
    const_cast<volatile float&>(item.radius) = radius;
    item.start = globals->curtime;
    item.expiration = reinterpret_cast<Globals*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(globals))))->curtime + duration;
    item.height = height;
}
