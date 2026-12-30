#include "tier0/platform.h"
template<size_t Size, bool UseDirectRealloc> struct CUtlVectorSized;

namespace
{
struct PhysicsManager
{
    struct Methods
    {
        void* pad[4];
        void (*Remove)(PhysicsManager*, void*);
    }* methods;
};

struct PhysicsBody
{
    struct Methods
    {
        void* pad[13];
        void (*SetGameData)(PhysicsBody*, void*);
    }* methods;
};

struct DeferredState
{
    void* first;
    void* second;
};

struct Entity
{
    byte pad[0x230];
    u32 flags;
};

extern "C" PhysicsManager g_BodyRegistry_142392EE8;
extern "C" PhysicsManager* g_PhysicsManager_14D4EA6B0;
extern "C" DeferredState* g_DeferredState_14172C018;
extern "C" bool g_DeferPhysics_14D4ECF95;
extern "C" bool g_DeferDestruction_14D4ECF96;
extern "C" CUtlVectorSized<8, true> g_DeferredBodies_165DB6B28;
extern "C" s32 AppendPhysicsPointer_140AA6BA0(CUtlVectorSized<8, true>*, void* const*);
extern "C" void BodyFallback_140F629A0(PhysicsBody*);
}

// @decomp va=0x140bd6260 symbol=PhysObj_Unlink_140BD6260 status=cleaned subsys=particles
extern "C" DECOMP_NOINLINE void PhysObj_Unlink_140BD6260(PhysicsBody* body, Entity* owner)
{
    g_BodyRegistry_142392EE8.methods->Remove(&g_BodyRegistry_142392EE8, body);
    if (body)
        body->methods->SetGameData(body, nullptr);
    g_PhysicsManager_14D4EA6B0->methods->Remove(g_PhysicsManager_14D4EA6B0, body);
    if (owner && (owner->flags & 1))
        g_PhysicsManager_14D4EA6B0->methods->Remove(g_PhysicsManager_14D4EA6B0, owner);

    // Keep the queued pointer local to the deferred path.
    {
        auto state = g_DeferredState_14172C018;
        void* saved = body;
        if (!((state && state->first && state->second && g_DeferPhysics_14D4ECF95) || g_DeferDestruction_14D4ECF96))
            goto immediate;
        AppendPhysicsPointer_140AA6BA0(&g_DeferredBodies_165DB6B28, &saved);
        return;
    }
immediate:
    BodyFallback_140F629A0(body);
}
