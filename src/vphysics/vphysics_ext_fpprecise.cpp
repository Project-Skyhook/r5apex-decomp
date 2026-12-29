// @decomp-flags /fp:precise
// @decomp-remove-flags /fp:fast
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <math.h>

// --- Merged from ps1_draw_state_large.cpp ---
namespace src_u0 {
// Source Engine vphysics: CMatSystemSurface::vfunc_48 (SetDrawState) implementation.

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
} // namespace src_u0

// --- Merged from ps1_lerp_angles_large.cpp ---
namespace src_u1 {
// Source Engine vphysics: LerpAngles implementation.

namespace
{
struct QAngle
{
    float pitch, yaw, roll;
};

static FORCEINLINE float NormalizeAngle(float angle)
{
    angle = fmodf(angle, 360.0f);
    if (angle > 180.0f)
        angle -= 360.0f;
    else if (angle < -180.0f)
        angle += 360.0f;
    return angle;
}

static FORCEINLINE float LerpAngle(float t, float a, float b)
{
    return NormalizeAngle(a + t * NormalizeAngle(b - a));
}
}

// @decomp va=0x1405a8430 symbol=LerpAngles_1405A8430 status=cleaned name=LerpAngles subsys=physics
extern "C" DECOMP_NOINLINE QAngle LerpAngles_1405A8430(float t, const QAngle& a, const QAngle& b)
{
    QAngle result;
    result.pitch = LerpAngle(t, a.pitch, b.pitch);
    result.yaw = LerpAngle(t, a.yaw, b.yaw);
    result.roll = LerpAngle(t, a.roll, b.roll);
    return result;
}
} // namespace src_u1

// --- Merged from ps1_mip_rect_large.cpp ---
namespace src_u2 {
// Source Engine vphysics: CTexture::ComputeMipLevelSubRect implementation.

namespace
{
struct Rect
{
    int x, y, width, height;
};
}

// @decomp va=0x1405a3690 symbol=ComputeMipLevelSubRect_1405A3690 status=cleaned name=CTexture::ComputeMipLevelSubRect subsys=physics
extern "C" DECOMP_NOINLINE void ComputeMipLevelSubRect_1405A3690(void*, const Rect& src, int mip, Rect& dst)
{
    if (mip == 0)
    {
        dst = src;
        return;
    }
    float scale = 1.0f / (1 << mip);
    dst.x = static_cast<int>(src.x * scale);
    dst.y = static_cast<int>(src.y * scale);
    dst.width = static_cast<int>(ceilf((src.x + src.width) * scale)) - dst.x;
    dst.height = static_cast<int>(ceilf((src.y + src.height) * scale)) - dst.y;
}
} // namespace src_u2
