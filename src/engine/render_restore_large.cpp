// Source Engine: Restores or reloads cached render resources through the material context.
#include "tier0/platform.h"

namespace
{
struct Context
{
    struct Methods
    {
        void* first;
        void (*release)(Context*);
        void (*bind)(Context*, void*, void*);
    }* methods;
};
struct ScopedContext
{
    Context* context;
    ScopedContext(Context* p) : context(p) {}
    ~ScopedContext()
    {
        context->methods->release(context);
    }
    Context* operator->() const { return context; }
    operator Context*() const { return context; }
};
struct MaterialSystem
{
    struct Methods
    {
        void* pad[126];
        Context* (*acquire)(MaterialSystem*);
    }* methods;
};
struct RenderResources
{
    u8 pad[0xb8];
    void* target;
    u8 reserved[0xb8];
    void* material;
};
struct RenderEntry
{
    int handle;
    u8 reserved[28];
};
}

extern "C" MaterialSystem* g_materials_14D40B378;
extern "C" RenderResources* g_resources_141740D58;
extern "C" void* g_target_14B37DA68;
extern "C" int g_entryCount_14B383384;
extern "C" RenderEntry g_entries_16709BBF4[];

extern "C" void Release_14024B750();
extern "C" void Reset_14024BB50();
extern "C" void Init_14024B4B0();
extern "C" void Update_14024B840();
extern "C" void Reload_1401F9CB0();
extern "C" void Refresh_14027CCF0();
extern "C" void RefreshEntry_14027CDF0(u16);

// @decomp va=0x140229c80 symbol=RestoreRenderResources_140229C80 status=cleaned name=RestoreRenderResources subsys=engine_core
extern "C" DECOMP_NOINLINE void RestoreRenderResources_140229C80(bool reload)
{
    {
        ScopedContext ctx(g_materials_14D40B378->methods->acquire(g_materials_14D40B378));
        ctx->methods->bind(ctx, g_resources_141740D58->material, nullptr);
    }
    if (!reload)
    {
        if (g_target_14B37DA68)
        {
            Release_14024B750();
            Reset_14024BB50();
        }
        g_target_14B37DA68 = g_resources_141740D58->target;
        Init_14024B4B0();
        Update_14024B840();
        return;
    }
    Reload_1401F9CB0();
    Refresh_14027CCF0();
    for (int i = 0; i < g_entryCount_14B383384; ++i)
    {
        if (g_entries_16709BBF4[i].handle != -1)
            RefreshEntry_14027CDF0(u16(i));
    }
}
