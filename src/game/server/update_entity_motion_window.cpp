#include "tier0/pointer_bits.h"
// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// @decomp va=0x140cfbcc0 symbol=UpdateEntityMotionWindow_140CFBCC0 status=cleaned name=UpdateEntityMotionWindow subsys=server_and_world
#include "tier0/platform.h"
#include <intrin.h>
#include "mathlib/vector.h"
#include <cmath>

namespace MotionWindow
{
struct Entity
{
    void** methods;
    template<class T> FORCEINLINE T& Field(unsigned offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<u8*>(this) + offset);
    }
    template<class R, class... A> FORCEINLINE R Call(unsigned offset, A... args)
    {
        return reinterpret_cast<R(*)(Entity*, A...)>(methods[offset / 8])(this, args...);
    }
};
struct Globals { u8 padding[16]; float time; u8 gap[0x64]; short* flags; };
extern "C" Globals* g_MotionWindowGlobals_14D4EC368;
extern "C" void CalcAbsPosition_140D00790(Entity*);
extern "C" void UpdateMotionExtents_140B46170(Entity*, Vector*, Vector*);
extern "C" void AngleQuaternion_14042EB10(const Vector*, Quaternion*);

// Network fields carry a fixed displacement from their shared change sink.
template<unsigned Offset, class T>
static FORCEINLINE void Notify(T& field)
{
    auto* sink = reinterpret_cast<Entity*>(reinterpret_cast<uintptr_t>(&field) - Offset);
    sink->Call<void>(0, &field);
}

static FORCEINLINE void Flag(Entity* entity, const Globals*& current)
{
    const short index = entity->Field<short>(88);
    if (index != -1)
    {
        _InterlockedOr16(current->flags + index + 32, 0x200);
        current = g_MotionWindowGlobals_14D4EC368;
    }
}
static FORCEINLINE void NetworkFloat(Entity* entity, const Globals*& globals, unsigned offset, float value)
{
    float& target = entity->Field<float>(offset);
    if (target != value)
    {
        Flag(entity, globals);
        target = value;
    }
}
static FORCEINLINE float NormalizeAngle(float value)
{
    float angle = fmodf(value, 360.0f);
    if (angle > 180.0f)
        angle -= 360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;
    return angle;
}
}

extern "C" void UpdateEntityMotionWindow_140CFBCC0(MotionWindow::Entity* entity, float duration)
{
    using namespace MotionWindow;
    const Globals* globals = g_MotionWindowGlobals_14D4EC368;
    float& start = entity->Field<float>(728);
    if (start != globals->time)
    {
        float now = globals->time;
        const short index = entity->Field<short>(88);
        if (index != -1)
        {
            _InterlockedOr16(globals->flags + index + 32, 0x200);
            now = globals->time;
            globals = g_MotionWindowGlobals_14D4EC368;
        }
        start = now;
    }
    NetworkFloat(entity, globals, 732, start + duration);
    NetworkFloat(entity, globals, 736, entity->Field<float>(1364));
    NetworkFloat(entity, globals, 740, entity->Field<float>(1368));
    NetworkFloat(entity, globals, 744, entity->Field<float>(1372));
    const float pitch = NormalizeAngle(_mm_cvtss_f32(_mm_load_ss(&entity->Field<float>(1376))));
    const float yaw = NormalizeAngle(entity->Field<float>(1380));
    const float roll = NormalizeAngle(entity->Field<float>(1384));
    NetworkFloat(entity, globals, 748, pitch);
    NetworkFloat(entity, globals, 752, yaw);
    NetworkFloat(entity, globals, 756, roll);

    Entity* owner = entity->Call<Entity*>(392);
    if (!owner || !owner->Field<u8>(3520))
        return;

    Vector& minimum = owner->Field<Vector>(3716);
    Vector& maximum = owner->Field<Vector>(3728);
    Notify<88>(maximum);
    Notify<76>(minimum);
    UpdateMotionExtents_140B46170(owner, &minimum, &maximum);

    const Globals* ownerGlobals = PointerOps::ThroughCarry(g_MotionWindowGlobals_14D4EC368);
    float& ownerStart = owner->Field<float>(3744);
    if (ownerStart != ownerGlobals->time)
    {
        Notify<104>(ownerStart);
        const auto* current = PointerOps::ThroughCarry(ownerGlobals);
        ownerGlobals = PointerOps::ThroughCarry(g_MotionWindowGlobals_14D4EC368);
        ownerStart = current->time;
    }
    float& ownerEnd = owner->Field<float>(3748);
    duration += ownerGlobals->time;
    if (ownerEnd != duration)
    {
        Notify<108>(ownerEnd);
        ownerEnd = duration;
    }

    struct alignas(4) Position { float x, y, z; };
    Position scratch;
    const Position value = *entity->Call<const Position*>(1360, &scratch);
    Vector& target = owner->Field<Vector>(3648);
    if (value.x != target.x || value.y != target.y || value.z != target.z)
    {
        Notify<8>(target);
        target.x = value.x;
        target.y = value.y;
        target.z = value.z;
    }
    Quaternion& angles = owner->Field<Quaternion>(3672);
    Notify<32>(angles);
    if (u8(entity->Field<u32>(560) >> 11) & 1)
        CalcAbsPosition_140D00790(entity);
    AngleQuaternion_14042EB10(&entity->Field<Vector>(1116), &angles);
}
