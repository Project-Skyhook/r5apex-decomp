#include "tier0/pointer_bits.h"
#include "game/client/client_rumble.h"
#include <cstring>

namespace
{
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);
struct Collision
{
    u8 pad_00[0x28];
    u32 flags;
    u8 dirty;
    u8 pad_2D[0x0B];
    u8 disableCount;
    u8 pad_39[5];
    u16 spatialNode;
};
struct EntityMethods { u8 pad_00[0x110]; void* (*GetAnim)(void* self); };
struct ClientEntity { EntityMethods* vtbl; u8 pad_08[0x450]; Collision collision; };
extern "C" ClientEntity* FindChild_1405F77D0(void* anim, const char* name);
extern "C" void CollisionChanged_1407F12F0(void* net);
extern "C" void DisableCollision_1407F15D0(void* net, s32 zero);
extern "C" void RemoveSpatialNode_1402EE9D0(void* mgr, u16 idx);
extern "C" u8 g_CollisionList_14C01BAA0[];
}

template<bool separateRead = false>
static FORCEINLINE void SetCollisionFlags(Collision* net, u32 newFlags)
{
    u32 oldFlags = net->flags;
    if (separateRead)
        _addcarry_u32(0, oldFlags, 0, &oldFlags);
    if (newFlags != oldFlags)
    {
        u32 diff = oldFlags ^ newFlags;
        net->flags = newFlags;
        if (diff & 0x80)
            CollisionChanged_1407F12F0(net);
    }
}

// @decomp va=0x1407719c0 symbol=FindAndDisableChildCollision_1407719C0 status=cleaned name=FindAndDisableChildCollision subsys=client_entities
extern "C" DECOMP_NOINLINE ClientEntity* FindAndDisableChildCollision_1407719C0(ClientEntity* ent, const char* name)
{
    if (!ent)
    {
        ScriptError_1408DDB70("Is not an entity.\n");
        return nullptr;
    }
    void* anim = ent->vtbl->GetAnim(ent);
    if (!anim)
    {
        ScriptError_1408DDB70("Entity is not C_BaseAnimating() type.\n");
        return nullptr;
    }
    ClientEntity* child = FindChild_1405F77D0(anim, name);
    if (!child)
        return nullptr;
    Collision* net = &child->collision;
    SetCollisionFlags(net, net->flags | 0x4000);
    u8 oldCnt = net->disableCount;
    net->disableCount = oldCnt + 1;
    if (!oldCnt && net->spatialNode)
        DisableCollision_1407F15D0(net, 0);
    if (net->spatialNode)
    {
        RemoveSpatialNode_1402EE9D0(g_CollisionList_14C01BAA0, net->spatialNode);
        net->spatialNode = 0;
    }
    return child;
}

extern "C" ClientEntity* GetClientEntity_140693900();

// @decomp va=0x140771930 symbol=DisableClientCollision_140771930 status=cleaned name=DisableClientCollision subsys=client_entities
extern "C" DECOMP_NOINLINE ClientEntity* DisableClientCollision_140771930()
{
    ClientEntity* child = GetClientEntity_140693900();
    if (!child)
        return nullptr;
    Collision* net = &child->collision;
    SetCollisionFlags(net, net->flags | 0x4000);
    u8 oldCnt = net->disableCount;
    net->disableCount = oldCnt + 1;
    if (!oldCnt && net->spatialNode)
        DisableCollision_1407F15D0(net, 0);
    if (net->spatialNode)
    {
        RemoveSpatialNode_1402EE9D0(g_CollisionList_14C01BAA0, net->spatialNode);
        net->spatialNode = 0;
    }
    return child;
}

namespace
{
extern "C" void InitializeEntityBase_1406161B0(void*);
extern "C" void* g_Vtable_14144E1F8[];
extern "C" void* g_RenderableVtable_141452D60[];
extern "C" void* g_NetworkVtable_14144ED98[];
extern "C" void* g_ThinkableVtable_141455D10[];
extern "C" void* g_EntityVtable_14144CE90[];
static_assert(offsetof(ClientRumble::Globals, time) == 0x10, "Unexpected client time offset");
static_assert(sizeof(ClientRumble::Globals::time) == sizeof(u32), "Expected 32-bit client time");

template<class T>
static FORCEINLINE T& Field(void* p, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + offset);
}
}

// @decomp va=0x14087a460 status=cleaned symbol=InitializeCollisionEntity_14087A460 name=InitializeCollisionEntity subsys=client_entities
extern "C" u8* InitializeCollisionEntity_14087A460(u8* self)
{
    InitializeEntityBase_1406161B0(self);
    Field<void*>(self, 0x00) = g_Vtable_14144E1F8;
    Collision* collision = &reinterpret_cast<ClientEntity*>(self)->collision;
    Field<void*>(self, 0x10) = g_RenderableVtable_141452D60;
    Field<void*>(self, 0x18) = g_NetworkVtable_14144ED98;
    Field<void*>(self, 0x20) = g_ThinkableVtable_141455D10;
    Field<void*>(self, 0x28) = g_EntityVtable_14144CE90;
    _ReadWriteBarrier();
    const ClientRumble::Globals* globals = ClientRumble::g_Globals_14171F448;
    Field<u64>(self, 0xA08) = ~0ULL;
    Field<u64>(self, 0xA10) = ~0ULL;
    Field<u64>(self, 0xA18) = ~0ULL;
    Field<u64>(self, 0xA20) = ~0ULL;
    Field<u32>(self, 0xCD4) = ~0u;
    Field<u32>(self, 0xCF0) = ~0u;
    std::memcpy(&Field<u32>(self, 0xCD8), &PointerOps::ThroughSimd(globals)->time, sizeof(u32));

    if (collision->dirty)
    {
        CollisionChanged_1407F12F0(collision);
        collision->dirty = 0;
    }
    SetCollisionFlags<true>(collision, collision->flags | 4u);
    Field<f32>(self, 0xCC0) = -1.0f;
    Field<u32>(self, 0xCC8) = 0;
    Field<u32>(self, 0xCCC) = 0;
    Field<f32>(self, 0xCC4) = -1.0f;
    Field<u32>(self, 0xCD0) = ~0u;
    return self;
}
