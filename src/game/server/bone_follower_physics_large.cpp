// Server CBoneFollower physics processing callbacks.
#include "game/server/entity_handle_lookup.h"

namespace
{
struct Owner
{
    struct Methods
    {
        void* pad[175];
        void (*SetPhysicsObject)(Owner*, void*);
        void* reserved[2];
        void (*Process178)(Owner*, int, void**);
        void* unused;
        void (*Process180)(Owner*, int, void**);
        void (*Process181)(Owner*, void*, float, s32, s32);
    }* methods;
    u8 pad[0x3b0];
    void* physicsObject;
};

struct BoneFollower
{
    u8 pad[0x3a0];
    u32 owner;
};

extern "C" void InitPhysicsObject_140B5D5E0(Owner*, void*);

static FORCEINLINE Owner* ResolveOwner(u32 handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return entry.serial == (handle >> 16) ? reinterpret_cast<Owner*>(entry.entity) : nullptr;
}

static FORCEINLINE void* BeginProcessing(Owner* owner, void* object)
{
    void* saved = owner->physicsObject;
    if (saved)
        owner->methods->SetPhysicsObject(owner, object);
    else
        InitPhysicsObject_140B5D5E0(owner, object);
    return saved;
}
}

// @decomp va=0x140d7bd20 symbol=BoneFollower_Process180_140D7BD20 status=cleaned name=CBoneFollower::Process180 subsys=server_and_world
extern "C" DECOMP_NOINLINE void BoneFollower_Process180_140D7BD20(BoneFollower* self, int index, void** objects)
{
    Owner* owner = ResolveOwner(self->owner);
    if (!owner)
        return;

    void* saved = BeginProcessing(owner, objects[index]);
    owner->methods->Process180(owner, index, objects);
    owner->methods->SetPhysicsObject(owner, saved);
}

// @decomp va=0x140d7bdd0 symbol=BoneFollower_Process178_140D7BDD0 status=cleaned name=CBoneFollower::Process178 subsys=server_and_world
extern "C" DECOMP_NOINLINE void BoneFollower_Process178_140D7BDD0(BoneFollower* self, int index, void** objects)
{
    Owner* owner = ResolveOwner(self->owner);
    if (!owner)
        return;

    void* saved = BeginProcessing(owner, objects[index]);
    owner->methods->Process178(owner, index, objects);
    owner->methods->SetPhysicsObject(owner, saved);
}

// @decomp va=0x140d7be80 size=191 status=cleaned symbol=BoneFollower_Process181_140D7BE80 name=CBoneFollower::Process181 subsys=server_and_world
extern "C" DECOMP_NOINLINE void BoneFollower_Process181_140D7BE80(
    BoneFollower* self, void* object, float time, s32 flags, s32 mask)
{
    Owner* owner = ResolveOwner(self->owner);
    if (!owner)
        return;

    void* saved = BeginProcessing(owner, object);
    owner->methods->Process181(owner, object, time, flags, mask);
    owner->methods->SetPhysicsObject(owner, saved);
}
