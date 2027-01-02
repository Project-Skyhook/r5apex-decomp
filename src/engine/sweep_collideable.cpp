#include "mathlib/vector.h"
#include <intrin.h>

namespace
{
struct Object { void** methods; };
template<int Offset, class Ret, class T, class... Args>
static FORCEINLINE Ret Call(T* self, Args... args)
{
    using Fn = Ret (*)(T*, Args...);
    return reinterpret_cast<Fn>(self->methods[Offset / 8])(self, args...);
}
struct Matrix { float m[3][4]; };
struct alignas(16) Ray
{
    Vector start;
    int startPad;
    Vector delta;
    int deltaPad;
    Vector offset;
    int offsetPad;
    Vector extent;
    float radius;
    Vector axis;
    int axisPad;
    Matrix* transform;
    float collisionRadius;
    bool isRay, isSwept;
    int type, flags;
};
static_assert(sizeof(Ray) == 0x70, "Ray layout");

static DECOMP_NOINLINE void InitRay_1401F9730(Ray* ray, const Vector* start, const Vector* end, Vector* mins, Vector* maxs)
{
    ray->delta = {end->x - start->x, end->y - start->y, end->z - start->z};
    ray->transform = nullptr;
    ray->isSwept = ray->delta.Dot(ray->delta) != 0.f;
    ray->extent = {(maxs->x - mins->x) * .5f, (maxs->y - mins->y) * .5f, (maxs->z - mins->z) * .5f};
    ray->radius = ray->extent.z - ray->extent.x;
    ray->axis = {0.f, 0.f, 1.f};
    ray->axisPad = 0;
    ray->type = ray->flags = 0;
    ray->collisionRadius = 0.0f;
    ray->isRay = ray->extent.Dot(ray->extent) < 1e-6;
    ray->offset = {(mins->x + maxs->x) * .5f, (mins->y + maxs->y) * .5f, (mins->z + maxs->z) * .5f};
    ray->start = {start->x + ray->offset.x, start->y + ray->offset.y, start->z + ray->offset.z};
    ray->offset = {-ray->offset.x, -ray->offset.y, -ray->offset.z};
    ray->startPad = ray->deltaPad = ray->offsetPad = 0;
}

}

// @decomp va=0x1402217c0 symbol=SweepCollideable_1402217C0 status=cleaned name=SweepCollideable subsys=engine_core
extern "C" DECOMP_NOINLINE void SweepCollideable_1402217C0(
    Object* trace, Object* body, const Vector* start, const Vector* end, int mask, void* filter, void* result)
{
    Ray ray;
    ray.transform = nullptr;
    const Vector* minsSource = Call<8, const Vector*>(body);
    Vector mins = *minsSource;
    const Vector* maxsSource = Call<0x10, const Vector*>(body);
    Vector maxs = *maxsSource;
    if (Call<0x90, int>(body) != 10 && Call<0x90, int>(body) != 11)
    {
        float width = maxs.x - mins.x;
        float height = maxs.y - mins.y;
        float extent = _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(width), _mm_set_ss(height)));
        float dx = (extent - width) * 0.5f;
        float dy = (extent - height) * 0.5f;
        mins.x -= dx;
        mins.y -= dy;
        maxs.x += dx;
        maxs.y += dy;
    }
    InitRay_1401F9730(&ray, start, end, &mins, &maxs);
    ray.collisionRadius = Call<0x28, float>(body);
    ray.type = Call<0x90, int>(body);
    Matrix transform;
    if (Call<0x98, u32>(body) & 0x100)
        ray.transform = Call<0xd8, Matrix*>(body, &transform);
    ray.flags = (Call<0x98, u32>(body) >> 12) & 2;
    Call<0x18, void>(trace, &ray, mask, filter, result);
}
