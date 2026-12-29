// Server CBoneFollower physics processing callbacks.
#include "tier0/platform.h"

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
    }* methods;
    u8 pad[0x3b0];
    void* physicsObject;
};

struct BoneFollower
{
    u8 pad[0x3a0];
    u32 owner;
};

struct Entry
{
    Owner* entity;
    u32 serial;
    u8 pad[0x24];
};

extern "C" Entry g_Entities_14241F1A8[];
extern "C" void InitPhysicsObject_140B5D5E0(Owner*, void*);
}

// @decomp va=0x140d7bd20 symbol=BoneFollower_Process180_140D7BD20 status=cleaned name=CBoneFollower::Process180 subsys=server_and_world
extern "C" DECOMP_NOINLINE void BoneFollower_Process180_140D7BD20(BoneFollower* self, int index, void** objects)
{
    u32 handle = self->owner;
    if (handle == ~0u)
        return;
    u64 slot = u16(handle) * (sizeof(Entry) / sizeof(u64));
    Entry* base = g_Entities_14241F1A8;
    u32 serial = handle >> 16;
    Entry& entry = *reinterpret_cast<Entry*>(reinterpret_cast<u64*>(base) + slot);
    if (entry.serial != serial)
        return;
    Owner* owner = entry.entity;
    if (!owner)
        return;

    void* object = objects[index];
    void* saved = owner->physicsObject;
    if (saved)
        owner->methods->SetPhysicsObject(owner, object);
    else
        InitPhysicsObject_140B5D5E0(owner, object);

    owner->methods->Process180(owner, index, objects);
    owner->methods->SetPhysicsObject(owner, saved);
}

// @decomp va=0x140d7bdd0 symbol=BoneFollower_Process178_140D7BDD0 status=cleaned name=CBoneFollower::Process178 subsys=server_and_world
extern "C" DECOMP_NOINLINE void BoneFollower_Process178_140D7BDD0(BoneFollower* self, int index, void** objects)
{
    u32 handle = self->owner;
    if (handle == ~0u)
        return;
    u64 slot = u16(handle) * (sizeof(Entry) / sizeof(u64));
    Entry* base = g_Entities_14241F1A8;
    u32 serial = handle >> 16;
    Entry& entry = *reinterpret_cast<Entry*>(reinterpret_cast<u64*>(base) + slot);
    if (entry.serial != serial)
        return;
    Owner* owner = entry.entity;
    if (!owner)
        return;

    void* object = objects[index];
    void* saved = owner->physicsObject;
    if (saved)
        owner->methods->SetPhysicsObject(owner, object);
    else
        InitPhysicsObject_140B5D5E0(owner, object);

    owner->methods->Process178(owner, index, objects);
    owner->methods->SetPhysicsObject(owner, saved);
}
