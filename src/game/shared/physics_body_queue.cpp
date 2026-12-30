#include "tier0/platform.h"
namespace
{
struct BodyState { void* first; void* second; };
extern "C" BodyState* g_BodyState_1417242E8;
extern "C" byte g_Enqueue_14D4DD016;
extern "C" byte g_AlwaysQueue_14D4DD017;
extern "C" byte g_BodyQueue_1657152A8[];
extern "C" void BodyFallback_140A87DA0(void*);
extern "C" BodyState* g_BodyState_14172C018;
extern "C" byte g_Enqueue_14D4ECF95;
extern "C" byte g_AlwaysQueue_14D4ECF96;
extern "C" byte g_BodyQueue_165DB6B28[];
extern "C" void BodyFallback_140F629A0(void*);
extern "C" void AppendPhysicsPointer_140AA6BA0(void*, void**);
}

// @decomp va=0x140a87fa0 size=83 status=cleaned symbol=BodyLink_EnqueueOrRun
extern "C" DECOMP_NOINLINE void BodyLink_EnqueueOrRun(void* self)
{
    {
        BodyState* state = g_BodyState_1417242E8;
        void* local = self;
        if (!(state && state->first && state->second && g_Enqueue_14D4DD016) && !g_AlwaysQueue_14D4DD017)
            goto immediate;
        AppendPhysicsPointer_140AA6BA0(g_BodyQueue_1657152A8, &local);
        return;
    }
immediate:
    BodyFallback_140A87DA0(self);
}

// @decomp va=0x140f62ba0 size=83 status=cleaned symbol=ServerBodyLink_EnqueueOrRun
extern "C" DECOMP_NOINLINE void ServerBodyLink_EnqueueOrRun(void* self)
{
    {
        BodyState* state = g_BodyState_14172C018;
        void* local = self;
        if (!(state && state->first && state->second && g_Enqueue_14D4ECF95) && !g_AlwaysQueue_14D4ECF96)
            goto immediate;
        AppendPhysicsPointer_140AA6BA0(g_BodyQueue_165DB6B28, &local);
        return;
    }
immediate:
    BodyFallback_140F629A0(self);
}
