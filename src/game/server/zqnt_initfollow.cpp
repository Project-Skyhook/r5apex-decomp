#include <intrin.h>
// @decomp-ltcg
#include "tier0/platform.h"

namespace PhysicsFollowers
{
struct Slot { byte* entity; u32 serial; byte pad[36]; };
extern Slot slots_14241F1A8[];
struct Handle
{
    unsigned value;
    byte* Get() const
    {
        unsigned v;
        _addcarry_u32(0, value, 0, &v);
        if (v == ~0u)
            return nullptr;
        auto& slot = slots_14241F1A8[u16(v)];
        return slot.serial == (v >> 16) ? slot.entity : nullptr;
    }
};
struct Follower { int bone; Handle handle; };
struct List { Follower* elements; s64 capacity, grow; int count; };
struct Studio { void* pad; byte* header; };
struct Vector { float x, y, z; };
struct Matrix { float m[3][4]; };
struct Prop
{
    byte pad[0x12f0];
    bool disabled;
    byte gap[7];
    int count;
    List list;
};
template<typename T>
static FORCEINLINE T& Field(byte* p, size_t offset)
{
    return *reinterpret_cast<T*>(p + offset);
}
extern Studio* GetStudio_140B38A40(byte*);
extern void Grow_1401EE690(List*, int);
extern void SetSolidFlags_140B72A90(byte*, int);
extern void InitPhysics_140B5D9A0(byte*, int);
extern byte* modelInfo_14D4EC360;
extern void LockStudio_140B4F170(byte*);
extern bool GetSolid_140BD5E70(byte*, byte*, byte*, int);
extern int Compare_140466D30(const char*, const char*);
extern void MatrixAngles_14042AAA0(const Matrix&, Vector&);
extern byte* Factory_140E36520();
extern short preferredIndex_141725748;
extern void Register_140D37B30(Slot*, byte*);
extern void Setup_140D7B790(byte*, byte*, const char*, byte*, int, const Vector&, const Vector&);
extern void Error_1408DDB70(const char*, ...);

static DECOMP_NOINLINE bool CreateFollower_140D7AB20(Prop*, byte* entity, Follower* follower, int bone)
{
    using Lookup = byte* (*)(byte*, int);
    auto& studio = Field<Studio*>(entity, 0xfd8);
    short model = Field<short>(entity, 0xde);
    if (!studio && (*reinterpret_cast<Lookup**>(modelInfo_14D4EC360))[1](modelInfo_14D4EC360, model))
        LockStudio_140B4F170(entity);

    byte* header = studio->header;
    byte* info = header + Field<int>(header, 0xa4) + 0xb8 * bone;
    byte* collision = (*reinterpret_cast<Lookup**>(modelInfo_14D4EC360))[5](modelInfo_14D4EC360, model);
    byte solid[0x630];
    if (!collision || !GetSolid_140BD5E70(solid, entity, collision, Field<int>(info, 0xa0)) ||
        Compare_140466D30(reinterpret_cast<char*>(info + Field<int>(info, 0)), reinterpret_cast<char*>(solid)))
        return false;
    follower->bone = bone;
    Matrix matrix;
    using GetMatrix = void (*)(byte*, int, Matrix&);
    (*reinterpret_cast<GetMatrix**>(entity))[285](entity, bone, matrix);
    Vector angles;
    MatrixAngles_14042AAA0(matrix, angles);
    Vector origin = {matrix.m[0][3], matrix.m[1][3], matrix.m[2][3]};
    const char* name = Field<const char*>(entity, 0x68);
    byte* factory = Factory_140E36520();
    using Create = byte* (*)(byte*, const char*);
    byte* networkable = (*reinterpret_cast<Create**>(factory))[1](factory, "phys_bone_follower");
    preferredIndex_141725748 = -1;
    byte* child = nullptr;
    if (networkable)
    {
        child = Field<byte*>(networkable, 8);
        Register_140D37B30(slots_14241F1A8, child);
        if (child)
            Setup_140D7B790(child, entity, name ? name : "", solid, follower->bone, origin, angles);
    }
    follower->handle.value = child ? Field<u32>(child, 8) : ~0u;
    if (byte* result = follower->handle.Get())
    {
        auto& flags = Field<u32>(result, 0x230);
        flags = (flags & ~0x2000000u) | (Field<u32>(entity, 0x230) & 0x2000000u);
        return true;
    }
    Error_1408DDB70("CreatePhysicsFollower failed to create follower");
    return false;
}
static FORCEINLINE void AddFlags(byte* entity, int flags)
{
    byte* collision = entity + 0x328;
    SetSolidFlags_140B72A90(collision, Field<int>(collision, 0x28) | flags);
}
}
using namespace PhysicsFollowers;

// @decomp va=0x140df8d50 symbol=InitFollowers_140DF8D50 status=cleaned name=InitFollowers subsys=server_and_world
extern "C" DECOMP_NOINLINE bool InitFollowers_140DF8D50(byte* entity)
{
    if (entity[0x354] == 6)
    {
        Prop* self = reinterpret_cast<Prop*>(entity);
        if (!self->disabled && !self->count)
        {
            Studio* studio = GetStudio_140B38A40(entity);
            if (studio && studio->header)
            {
                byte* header = studio->header;
                int* bones = reinterpret_cast<int*>(header + Field<int>(header, 0x1ec));
                for (int i = 0; i < Field<int>(header, 0x1e8); ++i)
                {
                    int bone = bones[i];
                    ++self->count;
                    int index = self->list.count;
                    Grow_1401EE690(&self->list, 1);
                    self->list.elements[index].handle.value = ~0u;
                    CreateFollower_140D7AB20(self, entity, self->list.elements + index, bone);
                }
            }
        }
        if (self->count)
        {
            if (entity[0x350] & 4)
            {
                for (int i = 0; i < self->count; ++i)
                {
                    Follower* follower = i >= 0 && i < self->count ? self->list.elements + i : nullptr;
                    if (byte* child = follower->handle.Get())
                        AddFlags(child, 4);
                }
            }
            AddFlags(entity, 4);
            AddFlags(entity, 3);
        }
        else
        {
            using Init = void (*)(byte*);
            (*reinterpret_cast<Init**>(entity))[174](entity);
            InitPhysics_140B5D9A0(entity, 0);
        }
    }
    return true;
}
