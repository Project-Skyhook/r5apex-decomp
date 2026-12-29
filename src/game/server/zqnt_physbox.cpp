// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>

namespace PhysBox
{
struct Vector { float x, y, z; };
struct Solid
{
    byte padding[0x620];
    float mass;
    byte properties[8];
    float inertia;
    byte trailing[0x28];
};
struct Mesh { byte padding[8]; void** shapes; };
struct Object { void** methods; };
struct ModelInfo
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual Mesh* GetMesh(int) = 0;
};
struct Box
{
    byte head[0xde];
    short model;
    byte beforeCollision[0x350 - 0xe0];
    int collisionGroup;
    byte collisionType;
    byte beforeFlags[0x5b4 - 0x355];
    unsigned flags;
    byte beforePhysics[0xc10 - 0x5b8];
    int type;
    float massScale;
    const char* solidKeys;
    int forceThreshold;
    float damageThreshold;
};

extern "C" ModelInfo* modelInfo_14D4EC360;
extern "C" Object* collision_14171F270;
extern "C" char boundsTransform_141312B00[];
extern "C" void FillSolid_140BD5E70(Solid*, Box*, Mesh*, int);
extern "C" void SetSolidParameters_140D77C50(Box*, Mesh*, Solid*);
extern "C" void ParseSolidKeys_140D77970(Solid*, const char*);
extern "C" Object* CreatePhysics_140B5D850(Box*, int, int, bool, Solid*, byte);

static FORCEINLINE Mesh* FindMesh(Box* box)
{
    return modelInfo_14D4EC360->GetMesh(box->model);
}
}

// @decomp va=0x140d8b3b0 symbol=InitializePhysicsBox_140D8B3B0 status=cleaned name=InitializePhysicsBox subsys=server_and_world
extern "C" bool InitializePhysicsBox_140D8B3B0(PhysBox::Box* box, byte activate)
{
    using namespace PhysBox;
    const unsigned startActive = activate;
    Solid solid;
    int model = box->model;
    _ReadBarrier();
    auto* modelInfo = modelInfo_14D4EC360;
    Mesh* mesh = modelInfo->GetMesh(model);
    if (mesh)
        FillSolid_140BD5E70(&solid, box, mesh, -1);
    if (box->massScale > 0.0f)
        solid.mass *= box->massScale;
    mesh = FindMesh(box);
    SetSolidParameters_140D77C50(box, mesh, &solid);
    ParseSolidKeys_140D77970(&solid, box->solidKeys);
    if (solid.inertia < 1.0f)
    {
        Vector maximum, minimum;
        reinterpret_cast<void(*)(Object*, Vector*, Vector*, void*, char*)>(
            collision_14171F270->methods[8])(
            collision_14171F270, &minimum, &maximum, mesh->shapes[0], boundsTransform_141312B00);
        float lengths[3] = {
            maximum.x - minimum.x, maximum.y - minimum.y, maximum.z - minimum.z
        };
        int longest = 0;
        float longestLength = lengths[0];
        for (int axis = 1; axis < 3; ++axis)
        {
            if (lengths[axis] > longestLength)
            {
                longestLength = lengths[axis];
                longest = axis;
            }
        }
        lengths[longest] = 0.0f;
        float shortLengthSquared = lengths[0] * lengths[0] + lengths[1] * lengths[1] +
                                   lengths[2] * lengths[2];
        float shortLength = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(shortLengthSquared)));
        if (shortLength > 0.0f && longestLength / shortLength > 9.0f)
            solid.inertia = 1.0f;
    }
    const int collisionType = box->collisionType;
    u64 address;
    _addcarry_u64(0, reinterpret_cast<u64>(&solid), 0, &address);
    Solid* settings = reinterpret_cast<Solid*>(address);
    _ReadBarrier();
    const int collisionGroup = box->collisionGroup;
    Object* physics = CreatePhysics_140B5D850(box, collisionType, collisionGroup,
                                             true, settings, startActive);
    if (box->type == 1)
    {
        unsigned short flags = reinterpret_cast<unsigned short(*)(Object*)>(physics->methods[18])(
            physics);
        reinterpret_cast<void(*)(Object*, unsigned short)>(physics->methods[17])(physics, flags | 1);
    }
    unsigned flags = box->flags;
    unsigned lowFlags = flags >> 12;
    _ReadWriteBarrier();
    if ((static_cast<byte>(lowFlags) & 1) == 0)
    {
        reinterpret_cast<void(*)(Object*)>(physics->methods[23])(physics);
        flags = box->flags;
    }
    unsigned highFlags = flags >> 15;
    _ReadWriteBarrier();
    if ((static_cast<byte>(highFlags) & 1) != 0 || box->forceThreshold > 0 || box->damageThreshold > 0.0f)
        reinterpret_cast<void(*)(Object*, bool)>(physics->methods[12])(physics, false);
    return true;
}
