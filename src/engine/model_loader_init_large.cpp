// Source Engine: Initializes CModelLoader storage and notification hooks.
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void free(void*) = 0;
};

extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();

struct Storage
{
    void* data;
    ptrdiff_t capacity, grow;
    int size;

    FORCEINLINE void Purge()
    {
        size = 0;
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->free(data);
            data = nullptr;
        }
        capacity = 0;
    }
};

struct ModelLoader
{
    void* methods;
    byte cache[0x60];
    Storage models;
    void* current;
};

struct Notifications
{
    struct Methods
    {
        void* pad[49];
        void (*install)(Notifications*, void(*)(), void(*)());
    }* methods;
};

extern "C" void InitCache_140269D60(void*);
extern "C" void* g_SurfaceProps_14171F278;
extern "C" void* g_Collision_14171F270;
extern "C" void* (*g_PhysicsFactory_14B383530)(const char*, int*);
extern "C" void Report_140295820(const char*, ...);
extern "C" Notifications* g_Notifications_14D40B328;
extern "C" void OnLoad_140253320();
extern "C" void OnUnload_140253350();
}

// @decomp va=0x1402533a0 symbol=InitModelLoader_1402533A0 status=cleaned name=CModelLoader::vfunc_0 subsys=engine_core
extern "C" DECOMP_NOINLINE void InitModelLoader_1402533A0(ModelLoader* __restrict loader)
{
    InitCache_140269D60(loader->cache);
    loader->models.Purge();
    loader->current = nullptr;
    if (!g_SurfaceProps_14171F278)
    {
        g_SurfaceProps_14171F278 = g_PhysicsFactory_14B383530("VPhysicsSurfaceProps001", nullptr);
        g_Collision_14171F270 = g_PhysicsFactory_14B383530("VPhysicsCollision007", nullptr);
        if (!g_SurfaceProps_14171F278 || !g_Collision_14171F270)
            Report_140295820("CollisionBSPData_PreLoad: Can't link physics");
    }
    g_Notifications_14D40B328->methods->install(g_Notifications_14D40B328, OnLoad_140253320, OnUnload_140253350);
}
