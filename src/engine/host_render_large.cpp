// Source Engine: Host_RunFrame_Render updates frame rendering state and mat_picmip configuration.

#include "tier0/platform.h"

namespace
{
struct RenderVar
{
    struct Methods
    {
        void* pad[16];
        void (*setInt)(RenderVar*, int);
    }* methods;
    u8 reserved[0x38];
    struct Setter
    {
        struct VTable
        {
            void* pad;
            void (*setInt)(Setter*, int);
        }* vtable;
    } setter;
    RenderVar* parent;
    u8 pad[0x1c];
    int value;
};
struct CvarRegistry
{
    struct Methods
    {
        void* pad[16];
        RenderVar* (*find)(CvarRegistry*, const char*);
    }* methods;
};
struct ClientState
{
    struct Methods
    {
        void* pad[37];
        bool (*blocked)(ClientState*);
    }* methods;
};
}

extern "C" RenderVar* g_picmip_1696A9C48;
extern "C" CvarRegistry* g_cvars_14D40B348;
extern "C" bool g_adjusting_1696A9C70;
extern "C" RenderVar* g_override_1418450E8;
extern "C" bool g_exempt_14B37B885;
extern "C" RenderVar g_renderVar_14173EF40;
extern "C" RenderVar g_renderVar_14173B9F0;
extern "C" RenderVar* g_renderVar_1417346B8;
extern "C" bool g_disable_14B3B3754;
extern "C" bool g_skip_14180A1F0;
extern "C" bool g_active_14B37D969;
extern "C" ClientState g_client_141741310;
extern "C" float g_interval_141822D58;
extern "C" double g_start_1666ED4B8;
extern "C" double g_total_1666ED4F8;
extern "C" double Time_140466C00();
extern "C" void Render_14022AB50();
extern "C" void Update_1402C1030(bool);

static FORCEINLINE void ClampRenderVar(RenderVar* var, int low, int high)
{
    if (g_adjusting_1696A9C70)
        return;
    g_adjusting_1696A9C70 = true;
    if (!g_override_1418450E8->value && !g_exempt_14B37B885)
    {
        int value = var->parent->value;
        int clamped = value < low ? low : value > high ? high : value;
        if (clamped != value)
            var->setter.vtable->setInt(&var->setter, clamped);
    }
    g_adjusting_1696A9C70 = false;
}

// @decomp va=0x140231430 symbol=Host_RunFrame_Render_140231430 status=cleaned name=Host_RunFrame_Render subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_RunFrame_Render_140231430()
{
    if (!g_picmip_1696A9C48)
        g_picmip_1696A9C48 = g_cvars_14D40B348->methods->find(g_cvars_14D40B348, "mat_picmip");
    if (g_picmip_1696A9C48)
        ClampRenderVar(g_picmip_1696A9C48, -10, 4);
    ClampRenderVar(&g_renderVar_14173EF40, 0, 0);
    ClampRenderVar(&g_renderVar_14173B9F0, -1, 2);

    int saved = g_renderVar_1417346B8->value;
    if (g_disable_14B3B3754)
        g_renderVar_1417346B8->methods->setInt(g_renderVar_1417346B8, 0);
    g_start_1666ED4B8 = Time_140466C00();
    Render_14022AB50();
    if (!g_skip_14180A1F0 && g_active_14B37D969 &&
        !g_client_141741310.methods->blocked(&g_client_141741310) && g_interval_141822D58 > 0.f)
        Update_1402C1030(true);
    g_total_1666ED4F8 += Time_140466C00() - g_start_1666ED4B8;
    g_renderVar_1417346B8->methods->setInt(g_renderVar_1417346B8, saved);
}
