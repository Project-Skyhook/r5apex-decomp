// Server measure proximity.
// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <immintrin.h>

namespace TriggerProximity
{
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    unsigned index() const { return value == ~0u ? 0xffff : value & 0xffff; }
    FORCEINLINE byte* Get() const
    {
        if (value == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[index()];
        return slot.serial == (value >> 16) ? slot.entity : nullptr;
    }
};

struct Vector { float x,y,z; };
struct Globals { byte pad[16]; float time; };
struct Touch
{
    Handle entity;
    byte pad[12];
    Touch* next;
};
struct TouchList;
struct TouchMethods
{
    void* unused;
    Touch* (*Lookup)(TouchList*, byte*);
};
struct TouchList { TouchMethods* methods; };
extern TouchList* list_14238DC90;
extern Globals* globals_14D4EC368;
extern void Fire_140D85500(byte*, float, byte*, byte*);
extern void Schedule_140B5CEC0(byte*, float, const char*);

template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}

static FORCEINLINE float Square(float v) { return v * v; }
}
using namespace TriggerProximity;

// @decomp va=0x140e2fbf0 symbol=MeasureProximity_140E2FBF0 status=cleaned name=MeasureProximity subsys=server_and_world
extern "C" DECOMP_NOINLINE void MeasureProximity_140E2FBF0(byte* self)
{
    Handle& target = Field<Handle>(self, 0xce0);
    if (target.Get() && Field<short>(target.Get(), 0x58) != -1)
    {
        byte* nearest = nullptr;
        float best = Field<float>(self, 0xcf0) + 100.f;
        if ((byte(Field<u32>(self, 0x22c) >> 1) & 1) && list_14238DC90)
        {
            Touch* head = list_14238DC90->methods->Lookup(list_14238DC90, self);
            if (head)
            {
                for (Touch* link = head->next; link != head; link = link->next)
                {
                    byte* entity = link->entity.Get();
                    using PassesFilter = bool (*)(byte*, byte*);
                    if (!entity || !(*reinterpret_cast<PassesFilter**>(self))[281](self, entity))
                        continue;
                    const Vector& a = Field<Vector>(entity, 0x554);
                    const Vector& b = Field<Vector>(target.Get(), 0x554);
                    float sum = Square(a.x-b.x) + Square(a.y-b.y) + Square(a.z-b.z);
                    float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(sum)));
                    if (distance < best)
                    {
                        best = distance;
                        nearest = entity;
                    }
                }
            }
        }
        float radius = Field<float>(self, 0xcf0);
        if (best <= radius)
        {
            float fraction = best / radius;
            if (fraction != Field<float>(self, 0xd00))
                Fire_140D85500(self + 0xcf8, fraction, nearest, self);
        }
        Schedule_140B5CEC0(self, globals_14D4EC368->time, nullptr);
    }
    else
    {
        Field<void*>(self, 0x38) = nullptr;
        Schedule_140B5CEC0(self, -1.f, nullptr);
    }
}
