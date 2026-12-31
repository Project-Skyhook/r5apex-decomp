#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast

namespace
{
template<int Slot>
struct Service
{
    struct Methods
    {
        void (*apply[Slot + 1])(Service*);
    }* methods;
};

struct Texture
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(Texture*);
    }* methods;
};

struct ViewRender
{
    byte reserved[0x1a90a8];
    u16 viewHandle;
    byte reserved1A90AA[0x1a93e8 - 0x1a90aa];
    Texture* volatile texture;
    bool borrowedTexture;
    byte reserved1A93F1[0x1a9494 - 0x1a93f1];
    bool active;
    volatile int pass;
};

static_assert(offsetof(ViewRender, viewHandle) == 0x1a90a8, "View handle offset");
static_assert(offsetof(ViewRender, texture) == 0x1a93e8, "View texture offset");
static_assert(offsetof(ViewRender, pass) == 0x1a9498, "View pass offset");

struct Globals
{
    byte reserved[0x10];
    float time;
};

extern "C" Service<2> g_FirstService_1422DE290;
extern "C" Service<6> g_SecondService_1422C67B0;
extern "C" Service<0> g_ThirdService_141809668;
extern "C" void* g_MaterialSystem_14D40B378;
extern "C" volatile float g_RenderInterval_14D4152B8;
extern "C" Globals* volatile g_Globals_14171F448;
extern "C" void* g_ViewData_16859AC38;
extern "C" int g_ViewIndex_16859AC30;
extern "C" int g_ViewCount_16859AC34;
extern "C" float g_ViewInterval_16859AC40;
extern "C" float g_NegativeInterval_16859AC44;
extern "C" float g_ViewTime_14D474E04;
}

// @decomp va=0x1405d3db0 symbol=ResetViewRender_1405D3DB0 size=225 status=cleaned name=CViewRender::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetViewRender_1405D3DB0(ViewRender* view)
{
    g_FirstService_1422DE290.methods->apply[2](&g_FirstService_1422DE290);
    g_SecondService_1422C67B0.methods->apply[6](&g_SecondService_1422C67B0);
    view->active = false;
    view->pass = 0;
    Texture* texture = view->texture;
    if (texture)
    {
        if (g_MaterialSystem_14D40B378)
        {
            if (!view->borrowedTexture)
                texture->methods->Release(texture);
            view->texture = nullptr;
        }
        view->texture = nullptr;
    }

    g_ThirdService_141809668.methods->apply[0](&g_ThirdService_141809668);
    const float interval = g_RenderInterval_14D4152B8;
    const Globals* globals = g_Globals_14171F448;
    g_ViewInterval_16859AC40 = interval;
    g_ViewData_16859AC38 = nullptr;
    g_ViewIndex_16859AC30 = 0;
    g_ViewCount_16859AC34 = 1;
    float time = 0.0f - interval;
    g_NegativeInterval_16859AC44 = time;
    const float currentTime = PointerOps::ThroughSimd(globals)->time;
    view->viewHandle = 0xffff;
    g_ViewTime_14D474E04 = currentTime;
}
