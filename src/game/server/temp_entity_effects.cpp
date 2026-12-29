// @decomp-flags /fp:precise
// Server CTempEntsSystem dispatchers for break model, explosion, vector, and indexed effects.
#include "tier0/platform.h"

namespace TempEffects
{
struct System
{
    virtual void Unknown() = 0;
    virtual bool Suppressed(void*) = 0;
};

struct Vector { float x, y, z; };

struct Effect { u8 base[0x18]; };
extern "C" void Explosion_140E1FF70(void*, const Vector*, float, int, int, int, int, int, int, int,
    const Vector*, u8, u8*, u8*);

struct BreakModel : Effect
{
    Vector origin, size, velocity, angles;
    int model, randomization, count;
    float duration;
    int flags;
};
struct VectorEffect : Effect
{
    Vector a, b, c, d;
    float x, y, z;
    int flags;
};
struct IndexedEffect : Effect
{
    Vector a, b, c;
    int index, type, value, flags;
};
extern "C" BreakModel g_break_1427AA430;
extern "C" VectorEffect g_vector_1427B96F0;
extern "C" IndexedEffect g_indexed_14279F430;
extern "C" void Dispatch_140D0C790(Effect*, void*);

template<class T>
static FORCEINLINE void Set(T& field, const T& value)
{
    if (field != value)
        field = value;
}

static FORCEINLINE void SetPoint(Vector& field, const Vector* value)
{
    if (value->x != field.x || value->y != field.y || value->z != field.z)
    {
        field.x = value->x;
        field.y = value->y;
        field.z = value->z;
    }
}
}
using namespace TempEffects;

// @decomp va=0x140e119d0 symbol=TempEnts_BreakModel_140E119D0 status=cleaned name=CTempEntsSystem::vfunc_10 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_BreakModel_140E119D0(System* system, void* filter, const Vector* origin, const Vector* angles,
    const Vector* size, const Vector* velocity, int randomization, int model, int count, float duration, int flags)
{
    if (system->Suppressed(filter))
        return;
    BreakModel& effect = g_break_1427AA430;
    SetPoint(effect.origin, origin);
    SetPoint(effect.angles, angles);
    SetPoint(effect.size, size);
    SetPoint(effect.velocity, velocity);
    Set(effect.randomization, randomization);
    Set(effect.model, model);
    Set(effect.count, count);
    Set(effect.duration, duration);
    Set(effect.flags, flags);
    Dispatch_140D0C790(&effect, filter);
}

// @decomp va=0x140e11be0 symbol=TempEnts_Explosion_140E11BE0 status=cleaned name=CTempEntsSystem::vfunc_11 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_Explosion_140E11BE0(System* system, void* filter, const Vector* origin, float scale,
    int model, int frameRate, int flags, int radius, int magnitude, int type, int index,
    const Vector* normal, u8 material, u8* owner, u8* target)
{
    if (system->Suppressed(filter))
        return;
    Explosion_140E1FF70(filter, origin, scale, model, frameRate, flags, radius, magnitude,
        type, index, normal, material, owner, target);
}

// @decomp va=0x140e11cb0 symbol=TempEnts_VectorEffect_140E11CB0 status=cleaned name=CTempEntsSystem::vfunc_12 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_VectorEffect_140E11CB0(System* system, void* filter, const Vector* a, const Vector* b,
    const Vector* c, const Vector* d, float x, float y, float z, int flags)
{
    if (system->Suppressed(filter))
        return;
    VectorEffect& effect = g_vector_1427B96F0;
    SetPoint(effect.a, a);
    SetPoint(effect.b, b);
    SetPoint(effect.c, c);
    SetPoint(effect.d, d);
    Set(effect.x, x);
    Set(effect.y, y);
    Set(effect.z, z);
    Set(effect.flags, flags);
    Dispatch_140D0C790(&effect, filter);
}

// @decomp va=0x140e11eb0 symbol=TempEnts_IndexedEffect_140E11EB0 status=cleaned name=CTempEntsSystem::vfunc_13 subsys=server_and_world
extern "C" DECOMP_NOINLINE void TempEnts_IndexedEffect_140E11EB0(System* system, void* filter, int index, int type, const Vector* a,
    const Vector* b, const Vector* c, int value, int flags)
{
    if (system->Suppressed(filter))
        return;
    IndexedEffect& effect = g_indexed_14279F430;
    SetPoint(effect.a, a);
    SetPoint(effect.b, b);
    SetPoint(effect.c, c);
    Set(effect.index, index);
    Set(effect.type, type);
    Set(effect.value, value);
    Set(effect.flags, flags);
    Dispatch_140D0C790(&effect, filter);
}
