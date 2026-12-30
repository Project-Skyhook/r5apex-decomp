#include "tier0/platform.h"

namespace
{
extern "C" void ScriptError_1408DDB70(const char* fmt, ...);
struct Collision
{
    u8 pad_00[0x28];
    u32 flags;
    u8 pad_2C[0x0C];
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

static FORCEINLINE void SetCollisionFlags(Collision* net, u32 newFlags)
{
    u32 oldFlags = net->flags;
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
