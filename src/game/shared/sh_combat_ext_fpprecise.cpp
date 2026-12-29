// @decomp-flags /fp:precise
// Source Engine game/shared: TraceVolumeTest implementation.
#include "tier0/platform.h"

namespace
{
struct Entity { void* methods; };
struct EntityEntry { Entity* entity; u32 serial; byte pad[36]; };
struct Vector { float x, y, z; };
}
extern "C" EntityEntry g_Entries_14241F1A8[];
extern "C" void UpdatePosition_140D00790(byte*);
extern "C" Vector* GetOrientation_140FC1840(byte*, Vector*);
extern "C" void AngleVectors_14042C3A0(const Vector*, Vector*, Vector*, Vector*);
extern "C" bool TestOriented_14031B990(void*, const Vector*, const Vector*, float, float, void*);
extern "C" bool TestVertical_14031BEF0(void*, const Vector*, float, float, void*);

template<class T>
static FORCEINLINE T& Field(byte* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

static FORCEINLINE Entity* Resolve(const u32& handle)
{
    if (handle == ~0u)
        return nullptr;
    const EntityEntry& entry = g_Entries_14241F1A8[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool IsOriented(byte* self)
{
    Entity* parent = Resolve(Field<u32>(self, 0x310));
    using Method = bool(*)(Entity*);
    return parent && reinterpret_cast<Method*>(parent->methods)[0x3c0 / 8](parent);
}

static FORCEINLINE const Vector& Position(byte* self)
{
    if (byte(Field<u32>(self, 0x230) >> 11) & 1)
        UpdatePosition_140D00790(self);
    return Field<Vector>(self, 0x450);
}

// @decomp va=0x140fc0020 symbol=TraceVolumeTest_140FC0020 status=cleaned name=TraceVolumeTest subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TraceVolumeTest_140FC0020(byte* self, void* ray, void* trace)
{
    Vector center, up;
    if (IsOriented(self))
    {
        center = Position(self);
        Vector angles;
        GetOrientation_140FC1840(self, &angles);
        if (!(byte(Field<u32>(self, 0x5b4) >> 4) & 1))
        {
            AngleVectors_14042C3A0(&angles, nullptr, nullptr, &up);
            float height = Field<float>(self, 0xb18);
            center.x += up.x * .5f * height;
            center.y += up.y * .5f * height;
            center.z += up.z * .5f * height;
        }
        return TestOriented_14031B990(ray, &center, &angles, Field<float>(self, 0xb14), Field<float>(self, 0xb18), trace);
    }
    center = Position(self);
    float height = Field<float>(self, 0xb18);
    float z = byte(Field<u32>(self, 0x5b4) >> 4) & 1 ? center.z : height * .5f + center.z;
    up = {center.x, center.y, z};
    return TestVertical_14031BEF0(ray, &up, Field<float>(self, 0xb14), height, trace);
}
