#include "game/server/entity_slot_handle.h"
#include "mathlib/vmatrix.h"
#include "tier0/pointer_bits.h"

namespace
{
struct BoneStudioHeader
{
    u8 reserved[8];
    void* model;
};
struct BoneCollisionFields
{
    u8 reserved[0x78];
};
struct BoneCollisionEntity
{
    u8 reserved0[0xde];
    s16 modelIndex;
    u8 reserved1[0x328 - 0xe0];
    BoneCollisionFields collision;
    ServerHandles::SlotHandle owner;
    u8 reserved2[0xb14 - 0x3a4];
    int bone;
    u8 reserved3[0xfd8 - 0xb18];
    BoneStudioHeader* studioHeader;
};
struct BoneModelInfo
{
    virtual void Reserved() = 0;
    virtual void* GetModel(int) = 0;
};
struct BoneTrace
{
    u8 reserved[0x30];
    float fraction;
};
struct BoneTraceEngine
{
    struct Methods
    {
        void* reserved[0x80 / 8];
        void (*ClipRayToBone)(BoneTraceEngine*, const void*, const matrix3x4_t*, void*, int, BoneTrace*);
    }* methods;
};
extern "C" BoneModelInfo* g_pModelInfo_14D4EC360;
extern "C" BoneTraceEngine* g_pEngineTrace_14D4EC380;
extern "C" void LockStudioHdr_140B4F170(BoneCollisionEntity*);
extern "C" const matrix3x4_t* GetCollisionTransform_140B72D70(BoneCollisionFields*, matrix3x4_t*);
}

// @decomp va=0x140d7bf40 size=259 status=cleaned symbol=BoneFollower_TestCollision_140D7BF40 name=CBoneFollower::TestCollision subsys=server_and_world
extern "C" DECOMP_NOINLINE bool BoneFollower_TestCollision_140D7BF40(
    BoneCollisionEntity* self, const void* ray, u32, BoneTrace* trace)
{
    // Collision queries require a registered owner and a usable studio header.
    auto* owner = reinterpret_cast<BoneCollisionEntity*>(self->owner.Resolve<false>());
    if (!owner->studioHeader && g_pModelInfo_14D4EC360->GetModel(owner->modelIndex))
        LockStudioHdr_140B4F170(owner);
    auto* header = owner->studioHeader;
    if (!header || !header->model)
        header = nullptr;

    auto* methods = g_pEngineTrace_14D4EC380->methods;
    void* model = header->model;
    matrix3x4_t matrix;
    const auto* transform = GetCollisionTransform_140B72D70(&self->collision, &matrix);
    auto* engine = g_pEngineTrace_14D4EC380;
    const int bone = self->bone;
    methods->ClipRayToBone(engine, ray, PointerOps::ThroughSimd(transform), model, bone, trace);
    return 1.0f > trace->fraction;
}
