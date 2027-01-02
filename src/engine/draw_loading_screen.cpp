#include <cassert>
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/index_bits.h"
#include <xmmintrin.h>
#include "tier0/pointer_bits.h"
#include "tier0/platform.h"

namespace
{
struct RenderContext
{
    struct Methods
    {
        void* pad000[1];
        void (*Release)(RenderContext*);
        void* pad010[21];
        void (*DepthRange)(RenderContext*, float, float);
        void* pad0c0[2];
        void (*ClearBuffers)(RenderContext*, bool, bool, bool);
        void* pad0d8[35];
        void (*Viewport)(RenderContext*, int, int, int, int);
        void* pad1f8[44];
        void (*ClearColor)(RenderContext*, byte, byte, byte);
        void* pad360[51];
        void (*Prepare)(RenderContext*);
    }* methods;
};

struct ContextHandle
{
    RenderContext* ptr;
    FORCEINLINE RenderContext* operator->() const {return ptr;}
    FORCEINLINE operator RenderContext*() const {return ptr;}
};
struct Renderer
{
    struct Methods
    {
        void* pad000[66];
        void (*BeginFrame)(Renderer*, float);
        void (*EndFrame)(Renderer*);
        void* pad220[7];
        void (*SwapBuffers)(Renderer*);
        void* pad260[50];
        RenderContext* (*GetRenderContext)(Renderer*);
    }* methods;
};

struct Display
{
    struct Methods
    {
        void* pad000[57];
        void (*GetSize)(Display*, int*, int*);
    }* methods;
};

struct Material
{
    struct Methods
    {
        void* pad000[5];
        int (*Width)(Material*);
        int (*Height)(Material*);
        int (*FrameCount)(Material*);
        void* pad040[93];
        u16 (*FindVar)(Material*, const char*, bool, void*);
        void* pad330[16];
        void (*SetInt)(Material*, u16, int);
    }* methods;
};

struct Scaler
{
    struct Methods
    {
        void* pad000[11];
        int (*Scale)(Scaler*, int);
    }* methods;
};

struct LoadingScreen
{
    byte pad[0x21];
    bool showLogo;
};

struct Color
{
    byte r, g, b, a;
};

extern "C" Renderer* g_Renderer_14D40B320;
extern "C" Display* g_Display_14D40B378;
extern "C" Scaler* g_Scaler_14D40B3A8;
extern "C" bool g_DrawScreen_1666ED025;
extern "C" Material* g_Background_1666EDE80;
extern "C" int g_Frame_167043850;
extern "C" int g_LastUpdate_167043854;
extern "C" Material* g_Spinner_16705B860;
extern "C" Material* g_Logo_16705B978;
extern "C" int g_StartTime_16705BA5C;
extern "C" int g_FrameVar_1696A9CDC;
extern "C" u32 Plat_MSTime_140466C70();
extern "C" void DrawRect_1403376A0(Material*, int, int, int, int, bool, float, float, float, float, int, int, void*, int, int, float, Color);

static FORCEINLINE void DrawMaterial(Material* material, int x, int y, int w, int h, int tw, int th, byte alpha)
{
    Color color = { 255, 255, 255, alpha };
    DrawRect_1403376A0(material, x, y, w, h, true, 0.0f, 0.0f, float(tw), float(th), tw, th, nullptr, 1, 1, 0.5f, color);
}
}

// @decomp va=0x14027ec50 symbol=DrawLoadingScreen_14027EC50 status=cleaned name=DrawLoadingScreen subsys=engine_core
extern "C" DECOMP_NOINLINE bool DrawLoadingScreen_14027EC50(LoadingScreen* self)
{
    if (!g_DrawScreen_1666ED025)
        return false;

    int now = IndexOps::ThroughCarry(int(Plat_MSTime_140466C70()));
    if (now >= int(u32(g_LastUpdate_167043854) + 100u))
    {
        g_LastUpdate_167043854 = int(Plat_MSTime_140466C70());
        ContextHandle context = {PointerOps::ThroughSimd(g_Renderer_14D40B320->methods)->GetRenderContext(g_Renderer_14D40B320)};
        int width, height;
        g_Display_14D40B378->methods->GetSize(g_Display_14D40B378, &width, &height);
        int tw = g_Background_1666EDE80->methods->Width(g_Background_1666EDE80);
        int th = g_Background_1666EDE80->methods->Height(g_Background_1666EDE80);
        g_Spinner_16705B860->methods->Width(g_Spinner_16705B860);
        g_Spinner_16705B860->methods->Height(g_Spinner_16705B860);
        g_Renderer_14D40B320->methods->BeginFrame(g_Renderer_14D40B320, 0.0f);
        context->methods->Viewport(context, 0, 0, width, height);
        context->methods->DepthRange(context, 0.0f, 1.0f);
        context->methods->ClearColor(context, 0, 0, 0);
        context->methods->ClearBuffers(context, true, true, true);
        context->methods->Prepare(context);
        DrawMaterial(g_Background_1666EDE80, 0, 0, width, height, tw, th, 255);
        int opacity = int(255u * (u32(now) - u32(g_StartTime_16705BA5C))) / 4000;
        if (opacity > 255)
            opacity = 255;
        if (self->showLogo)
        {
            int top = g_Scaler_14D40B3A8->methods->Scale(g_Scaler_14D40B3A8, 877);
            int w = g_Scaler_14D40B3A8->methods->Scale(g_Scaler_14D40B3A8, 512);
            int h = g_Scaler_14D40B3A8->methods->Scale(g_Scaler_14D40B3A8, 128);
            DrawMaterial(g_Logo_16705B978, width / 2 - w / 2, top, w, h, w, h, byte(opacity));
        }

        float scale = float(height) / 1080.f;
        int size = int(scale * 128.0f);
        float padding = scale * 90.0f;
        int x = int(float(width - size) - padding);
        int y = int(float(height - size) - padding);
        int frames = g_Spinner_16705B860->methods->FrameCount(g_Spinner_16705B860);
        u16 frame = g_Spinner_16705B860->methods->FindVar(g_Spinner_16705B860, "$frame", false, &g_FrameVar_1696A9CDC);
        assert(short(frame) == -1 || frames > 0);
        if (short(frame) != -1)
            g_Spinner_16705B860->methods->SetInt(g_Spinner_16705B860, frame, g_Frame_167043850 % frames);
        DrawMaterial(g_Spinner_16705B860, x, y, size, size, size, size, byte(opacity));
        g_Renderer_14D40B320->methods->SwapBuffers(g_Renderer_14D40B320);
        g_Renderer_14D40B320->methods->EndFrame(g_Renderer_14D40B320);
        auto* methods = context.ptr->methods;
        g_Frame_167043850 = int(u32(g_Frame_167043850) + 1u);
        methods->Release(context.ptr);

    }
    return true;
}
