// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine vphysics: CMatSystemSurface::vfunc_48 (SetDrawState) implementation.
#include "tier0/platform.h"

namespace
{
struct Settings
{
    float angleX, offsetX, angleY, offsetY, depth;
};
struct DrawState
{
    float scale, inverse, width, height, tangentX, tangentY;
    Settings settings;
};
struct CVar
{
    byte pad[0x68];
    float value;
    int integer;
};
struct Buffer
{
    void* data;
    byte* base;
    unsigned offset;
};
struct Task
{
    void (*run)(DrawState*);
    DrawState* state;
};

extern "C" CVar* g_Scale_141F0C528;
extern "C" CVar* g_Override_141F0C208;
extern "C" CVar* g_AngleX_141F0B228;
extern "C" CVar* g_AngleY_141F0C168;
extern "C" CVar* g_OffsetX_141F0C488;
extern "C" CVar* g_OffsetY_141F0B2C8;
extern "C" CVar* g_Depth_141F0C0C8;
extern "C" DrawState g_Draw_167F507F8;
extern "C" DrawState g_Current_167F507C0;
extern "C" __declspec(noalias) float Tan_1412042B0(float);
extern "C" int (*g_Queued_14C1DF2F8)();
extern "C" DrawState* Allocate_1403DE730(int, int);
extern "C" void Run_1402A0370();
extern "C" void Apply_14053FD00(DrawState*);
extern "C" Buffer* (*g_Reserve_14C1DF318)(void(*)(), int, int);
extern "C" void (*g_Submit_14C1DF328)(int);

static FORCEINLINE float Angle(float value)
{
    float angle;
    if (value < 1.0f)
        angle = 1.0f;
    else if (value > 89.0f)
        angle = 89.0f;
    else
        angle = value;
    return angle * 0.017453292f;
}
}

// @decomp va=0x140544840 symbol=SetDrawState_140544840 status=cleaned name=CMatSystemSurface::vfunc_48 subsys=physics
extern "C" DECOMP_NOINLINE void SetDrawState_140544840(void*, const Settings& settings, int width, int height)
{
    DrawState& state = g_Draw_167F507F8;
    state.width = float(width);
    state.height = float(height);
    state.scale = g_Scale_141F0C528->value;
    state.inverse = 1.0f / state.scale;
    if (g_Override_141F0C208->integer)
    {
        state.settings.angleX = Angle(g_AngleX_141F0B228->value);
        state.settings.angleY = Angle(g_AngleY_141F0C168->value);
        state.settings.offsetX = g_OffsetX_141F0C488->value;
        state.settings.offsetY = g_OffsetY_141F0B2C8->value;
        state.settings.depth = g_Depth_141F0C0C8->value;
    }
    else
        state.settings = settings;
    state.tangentX = Tan_1412042B0(state.settings.angleX);
    state.tangentY = Tan_1412042B0(state.settings.angleY);

    if (g_Queued_14C1DF2F8())
    {
        auto copy = Allocate_1403DE730(sizeof(DrawState), 1);
        *copy = state;
        auto buffer = g_Reserve_14C1DF318(Run_1402A0370, sizeof(Task), 7);
        auto task = reinterpret_cast<Task*>(buffer->base + buffer->offset);
        task->run = Apply_14053FD00;
        task->state = copy;
        g_Submit_14C1DF328(sizeof(Task));
    }
    else
        g_Current_167F507C0 = state;
}
