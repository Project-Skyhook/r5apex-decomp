// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace SquadMovement
{
struct Vector
{
    float x, y, z;
    void copy(const Vector& v) { x = v.x; y = v.y; z = v.z; }
};
struct Entity;
extern void Update_140D00790(Entity*);
struct Entry { Entity* ptr; unsigned serial; byte pad[36]; };
extern Entry entries_14241F1A8[];
struct Entity
{
    struct Methods
    {
        void* prefix[0xb48 / 8];
        float (*RangeScale)(Entity*);
    }* methods;
    byte pad[0x230 - 8];
    unsigned flags;
    byte pad2[0x450 - 0x234];
    Vector origin;
    byte beforeSquad[0x5dd0 - 0x45c];
    void* squad;

    const Vector& position()
    {
        if (static_cast<byte>(flags >> 11) & 1)
            Update_140D00790(this);
        return origin;
    }
};
extern Vector* World_140C1C060(Vector*, Entity*, const Vector&);
}
using namespace SquadMovement;

extern "C" float g_NormalizeNumerator_1415BB7F4;
extern "C" float g_MinLength_163FEA524;

namespace SquadMovement
{
// Keep the local and transformed position addresses on separate paths.
template<typename T>
static FORCEINLINE T* PositionAddress(T* p)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
}

struct Goal
{
    byte beforeParent[0xd8];
    unsigned parent;
    int unused;
    Vector local, world;

    const Vector& position()
    {
        unsigned handle = parent;
        if (handle == ~0u)
            return PositionAddress(this)->local;
        Entry& entry = entries_14241F1A8[static_cast<unsigned short>(handle)];
        if (entry.serial != (handle >> 16))
            return PositionAddress(this)->local;
        if (Entity* entity = entry.ptr)
        {
            Vector temp;
            world.copy(*World_140C1C060(&temp, entity, local));
            return world;
        }
        return PositionAddress(this)->local;
    }
};
struct Motor { byte prefix[0xc0]; float speedScale; };
struct Navigator
{
    void* methods;
    Entity* owner;
    byte beforeMotor[0x10];
    Motor* motor;
    byte beforeGoal[0x18];
    Goal* goal;
    byte beforeActive[0xbe - 0x48];
    bool active;
};
struct Range { byte prefix[0x68]; float value; };
extern Range* g_Range_1427C3838;
extern "C" const Vector& Center_140CA4600(void*);
}

// @decomp va=0x140f10f60 symbol=UpdateSquadSpeed_140F10F60 status=cleaned name=UpdateSquadSpeed subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void UpdateSquadSpeed_140F10F60(Navigator* nav)
{
    Entity* actor = nav->owner;
    if (!nav->active)
        return;
    void* squad = actor->squad;
    if (!squad)
        return;
    const Vector& start = actor->position();
    const Vector& center = Center_140CA4600(squad);
    float x = center.x - start.x, y = center.y - start.y, z = center.z - start.z;
    const float length = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(y*y + x*x + z*z)));
    const float inverse = g_NormalizeNumerator_1415BB7F4 / _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(length), _mm_load_ss(&g_MinLength_163FEA524)));
    float dx = inverse*x;
    float dy = inverse*y;
    float dz = inverse*z;
    const float range = g_Range_1427C3838->value;
    if (nav->owner->methods->RangeScale(nav->owner) * range > length)
        nav->motor->speedScale = 1.0f;
    else
    {
        const Vector& end = nav->goal->position();
        float dot = (end.y-start.y)*dy + (end.x-start.x)*dx + (end.z-start.z)*dz;
        if (dot > 0.0f)
            nav->motor->speedScale = 1.2f;
        else
            nav->motor->speedScale = 0.8f;
    }
}
