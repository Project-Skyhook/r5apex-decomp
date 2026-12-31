// @decomp-ltcg
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct GlobalVars
{
    byte pad00[0x30];
    float frametime; // +0x30
};

struct Constraint
{
    byte pad00[0x14];
    float threshold; // +0x14
    u16 idxA;        // +0x18
    u16 idxB;        // +0x1a
    byte sub1C[0x0c];
    void* userData;  // +0x28
};
static_assert(sizeof(Constraint) == 0x30, "Constraint size");

struct ObjB
{
    byte pad00[0x18];
    float val18; // +0x18
};

struct ObjA
{
    byte pad00[0x24];
    float val24; // +0x24
    float val28; // +0x28
    byte pad2C[0x02];
    u16 prop2E;  // +0x2e
    u16 prop30;  // +0x30
    byte pad32[0x06];
    u16 prop38;  // +0x38
};

struct Secondary
{
    byte data[0x0c];
    u32 idx;        // +0x0c
    void* userData; // +0x10
};
static_assert(sizeof(Secondary) == 0x18, "Secondary size");

struct Registry
{
    struct Methods
    {
        void* pad[0x30 / 8];
        void* (*GetObj)(Registry*, u32);
        void* (*GetProp)(Registry*, u16);
    }* methods;
};

struct PhysicsHook
{
    byte pad00[0x08];
    Constraint* constraints; // +0x08
    byte pad10[0x10];
    int constraintCount;     // +0x20
    byte pad24[0x04];
    Secondary* secondaries;  // +0x28
    byte pad30[0x10];
    int secondaryCount;      // +0x40
    byte pad44[0x24];
    float accumTime;         // +0x68
};

extern "C" GlobalVars* g_Globals_14D4EC368;
extern "C" Registry* g_Registry_14171F278;

extern "C" volatile uintptr_t g_PhysicsDispatchSink;
static DECOMP_NOINLINE void Dispatch_14103E640(void* unused, void* data, void* prop, void* userData)
{
    (void)unused;
    g_PhysicsDispatchSink = reinterpret_cast<uintptr_t>(data) ^ reinterpret_cast<uintptr_t>(prop) ^ reinterpret_cast<uintptr_t>(userData);
}
}

extern "C" __declspec(dllexport) void Keep_Dispatch_14103E640(void* unused, void* data, void* prop, void* userData)
{
    Dispatch_14103E640(unused, data, prop, userData);
}

// @decomp va=0x140d77660 symbol=PhysicsHook_Update_140D77660 status=cleaned name=CPhysicsHook::vfunc_16 subsys=server_and_world
extern "C" __declspec(dllexport) DECOMP_NOINLINE void PhysicsHook_Update_140D77660(PhysicsHook* self)
{
    self->accumTime += g_Globals_14D4EC368->frametime;
    if (self->accumTime <= 0.05f)
        return;

    for (int i = self->constraintCount - 1; i >= 0; --i)
    {
        Constraint& c = self->constraints[i];
        ObjA* a = static_cast<ObjA*>(g_Registry_14171F278->methods->GetObj(g_Registry_14171F278, c.idxA));
        if (a->prop30 == 0)
            continue;
        ObjB* b = static_cast<ObjB*>(g_Registry_14171F278->methods->GetObj(g_Registry_14171F278, c.idxB));
        u16 propIdx = a->prop30;
        if (b && a->prop2E && (b->val18 < a->val24 || (a->val28 > 0.0f && a->val28 > c.threshold)))
            propIdx = a->prop2E;
        void* prop = g_Registry_14171F278->methods->GetProp(g_Registry_14171F278, propIdx);
        Dispatch_14103E640(self, c.sub1C, prop, c.userData);
    }

    self->constraintCount = 0;
    self->accumTime = 0.0f;
    _ReadWriteBarrier();

    for (int i = self->secondaryCount - 1; i >= 0; --i)
    {
        Secondary& s = self->secondaries[i];
        ObjA* a = static_cast<ObjA*>(g_Registry_14171F278->methods->GetObj(g_Registry_14171F278, s.idx));
        void* prop = g_Registry_14171F278->methods->GetProp(g_Registry_14171F278, a->prop38);
        Dispatch_14103E640(self, s.data, prop, s.userData);
    }

    self->secondaryCount = 0;
}
