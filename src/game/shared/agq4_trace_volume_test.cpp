// @decomp-flags /fp:precise
// Oriented and vertical capsule trace volume test.
#include "tier0/platform.h"

namespace
{
struct Entity { void* methods; };
struct EntityEntry { Entity* entity; u32 serial; byte pad[20]; };
struct Vector { float x, y, z; };
}
extern "C" EntityEntry g_Entries_141F33F58[];
extern "C" const Vector& Position_1409FDAC0(byte*);
extern "C" const Vector& Rotation_1409FDC10(byte*);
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
    const EntityEntry& entry = g_Entries_141F33F58[handle == ~0u ? 65535 : int(handle & 65535)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool IsOriented(byte* self)
{
    Entity* parent = Resolve(Field<u32>(self, 0x118));
    using Method = bool(*)(Entity*);
    return parent && reinterpret_cast<Method*>(parent->methods)[0x5f0 / 8](parent);
}

static FORCEINLINE void GetOrientation(byte* self, Vector* angles)
{
    Entity* owner = Resolve(Field<u32>(self, 0x43c));
    Entity* parent = Resolve(Field<u32>(self, 0x118));
    if (owner && parent)
    {
        using Orient = void(*)(Entity*, Vector*);
        reinterpret_cast<Orient*>(owner->methods)[0x648 / 8](owner, angles);
    }
    else
    {
        *angles = { 0.f, Rotation_1409FDC10(self).y, 0.f };
    }
}

// @decomp va=0x1409fc410 symbol=TraceVolumeTest_1409FC410 status=cleaned name=sub_1409fc410 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool TraceVolumeTest_1409FC410(byte* self, void* ray, void* trace)
{
    struct { Vector angles; int pad0; Vector up; } frame;
    if (IsOriented(self))
    {
        const Vector& __restrict origin = Position_1409FDAC0(self);
        Vector center = origin;
        GetOrientation(self, &frame.angles);
        if (!(byte(Field<u32>(self, 0x94) >> 4) & 1))
        {
            AngleVectors_14042C3A0(&frame.angles, nullptr, nullptr, &frame.up);
            float height = Field<float>(self, 0xa08);
            center.x += frame.up.x * .5f * height;
            center.y += frame.up.y * .5f * height;
            center.z += frame.up.z * .5f * height;
        }
        return TestOriented_14031B990(ray, &center, &frame.angles, Field<float>(self, 0xa04), Field<float>(self, 0xa08), trace);
    }
    const Vector& __restrict p = Position_1409FDAC0(self);
    frame.angles = p;
    float height = Field<float>(self, 0xa08);
    float z = byte(Field<u32>(self, 0x94) >> 4) & 1 ? frame.angles.z : height * .5f + frame.angles.z;
    frame.up = { frame.angles.x, frame.angles.y, z };
    return TestVertical_14031BEF0(ray, &frame.up, Field<float>(self, 0xa04), height, trace);
}
