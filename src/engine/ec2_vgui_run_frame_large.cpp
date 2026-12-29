// Source Engine engine: CEngineVGui::EngineVGui_RunFrame implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Context
{
    struct Methods
    {
        void* slots0[1];
        void (*Release)(Context*);
        void* slots2[60];
        void (*Viewport)(Context*, int, int, int, int);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* slots0[57];
        void (*GetScreenSize)(MaterialSystem*, int*, int*);
        void* slots58[68];
        Context* (*GetRenderContext)(MaterialSystem*);
    }* methods;
};
struct FrameSystem
{
    struct Methods
    {
        void* slots0[6];
        void (*RunFrame)(FrameSystem*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots0[69];
        void (*SetCursor)(Surface*, int);
        void* slots70[49];
        void (*RunFrame)(Surface*);
        void* slots120[11];
        bool (*IsCursorVisible)(Surface*);
    }* methods;
};
struct Input
{
    struct Methods
    {
        void* slots0[11];
        void (*RunFrame)(Input*);
    }* methods;
};
struct Panel
{
    struct Methods
    {
        void* slots0[65];
        void (*Update)(Panel*);
    }* methods;
};
struct Focus
{
    struct Methods
    {
        void* slots0[4];
        void* (*GetFocus)(Focus*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* slots0[17];
        void (*SetCursor)(Game*, bool);
        void (*ReleaseCursor)(Game*, bool);
        void* slots19[76];
        void (*Activate)(Game*);
        void (*Deactivate)(Game*);
        bool (*IsActive)(Game*);
    }* methods;
};
struct Interface
{
    struct Methods
    {
        void* slots0[4];
        bool (*IsVisible)(Interface*);
        void* slots5[48];
        bool (*IsLoading)(Interface*);
        void* slots54[2];
        bool (*IsPaused)(Interface*);
    }* methods;
};
struct WindowSystem
{
    struct Methods
    {
        void* slots0[9];
        void (*Update)(WindowSystem*, void**);
    }* methods;
};

struct EngineVGui
{
    byte reserved[0x88];
    Panel* panel;
};
struct Timer
{
    byte reserved[0x27c];
    float time;
    byte data[0x88];
    int state;
};
struct ConVar
{
    byte reserved[0x6c];
    int value;
};
extern "C" double Time_140466C00();
extern "C" Timer* GetTimer_1404847A0();
extern "C" bool Enabled_1404875A0(Timer*);
extern "C" void SetActive_140486BD0(Timer*, bool);
extern "C" void SetVisible_140487110(Timer*, bool);
extern "C" void Tick_140484EE0(Timer*);
extern "C" void UpdatePanels_1402855E0(EngineVGui*);
extern "C" void UpdateFocus_1402889D0();
extern "C" void UpdateCursor_1402CD890();
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" FrameSystem* g_Frames_14B383138;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" Input* g_Input_14D40B3C0;
extern "C" Focus* g_Focus_14D40B3B8;
extern "C" void* g_FocusPanel_14B3833B8;
extern "C" Game* g_Game_14B37C3C0;
extern "C" ConVar* g_Show_141743908;
extern "C" bool g_InGame_141741E88;
extern "C" Interface g_UI_141741310;
extern "C" WindowSystem* g_Windows_14D40B350;
extern "C" void* g_Window_14D4108C0;
}

// @decomp va=0x140283950 symbol=EngineVGui_RunFrame_140283950 status=cleaned name=CEngineVGui::EngineVGui_RunFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void EngineVGui_RunFrame_140283950(EngineVGui* self)
{
    float time = float(Time_140466C00());
    Timer* timer = GetTimer_1404847A0();
    timer->time = time;
    if (Enabled_1404875A0(timer) && timer->state)
    {
        SetActive_140486BD0(timer, true);
        SetVisible_140487110(timer, true);
        Tick_140484EE0(timer);
    }
    SetActive_140486BD0(timer, false);
    SetVisible_140487110(timer, false);

    int width, height;
    g_Materials_14D40B378->methods->GetScreenSize(g_Materials_14D40B378, &width, &height);
    Context* ctx = g_Materials_14D40B378->methods->GetRenderContext(g_Materials_14D40B378);
    ctx = reinterpret_cast<Context*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->Viewport(ctx, 0, 0, width, height);
    ctx->methods->Release(ctx);
    g_Frames_14B383138->methods->RunFrame(g_Frames_14B383138);
    g_Surface_14D40B3B0->methods->RunFrame(g_Surface_14D40B3B0);
    g_Input_14D40B3C0->methods->RunFrame(g_Input_14D40B3C0);
    UpdatePanels_1402855E0(self);
    if (g_Show_141743908->value)
    {
            self->panel->methods->Update(self->panel);
        g_FocusPanel_14B3833B8 = g_Focus_14D40B3B8->methods->GetFocus(g_Focus_14D40B3B8);
    }
    UpdateFocus_1402889D0();
    UpdateCursor_1402CD890();

    if (!g_Game_14B37C3C0)
        return;
    bool inGame = g_InGame_141741E88;
    if (!inGame)
    {
        g_Game_14B37C3C0->methods->Deactivate(g_Game_14B37C3C0);
        g_Game_14B37C3C0->methods->ReleaseCursor(g_Game_14B37C3C0, false);
    }
    else if (g_UI_141741310.methods->IsVisible(&g_UI_141741310) ||
        g_UI_141741310.methods->IsPaused(&g_UI_141741310) ||
        g_UI_141741310.methods->IsLoading(&g_UI_141741310))
        g_Game_14B37C3C0->methods->Deactivate(g_Game_14B37C3C0);
    else if (g_Surface_14D40B3B0->methods->IsCursorVisible(g_Surface_14D40B3B0) &&
        !g_Game_14B37C3C0->methods->IsActive(g_Game_14B37C3C0))
    {
        g_Game_14B37C3C0->methods->Deactivate(g_Game_14B37C3C0);
        g_Game_14B37C3C0->methods->SetCursor(g_Game_14B37C3C0, inGame);
        if (g_Window_14D4108C0)
        {
            g_Windows_14D40B350->methods->Update(g_Windows_14D40B350, &g_Window_14D4108C0);
            g_Surface_14D40B3B0->methods->SetCursor(g_Surface_14D40B3B0, 0);
        }
    }
    else
    {
        g_Game_14B37C3C0->methods->Activate(g_Game_14B37C3C0);
        g_Game_14B37C3C0->methods->ReleaseCursor(g_Game_14B37C3C0, inGame);
    }
}
