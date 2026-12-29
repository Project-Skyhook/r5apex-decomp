#include <intrin.h>
// @decomp-flags /fp:precise
// @decomp-ltcg
// @decomp-remove-flag /GT
// @decomp-flags /GA
#include "tier0/platform.h"

// The engine reserves the first 64 bytes of TLS before the static initialization epoch.
extern "C" __declspec(selectany) int _fltused = 0x9875;
extern "C" __declspec(selectany) unsigned long _tls_index = 0;
extern "C"
{
#pragma comment(linker, "/include:g_ThreadData")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
    __declspec(selectany) __declspec(allocate(".tlsdata")) unsigned char g_ThreadData[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_ThreadEpoch")
    __declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) int g_ThreadEpoch = (-2147483647 - 1);
}



#include <float.h>
#include <math.h>

namespace
{
extern "C" float g_PrevEnd_16A184808, g_PrevStart_16A184810, g_PrevNear_16A184804, g_PrevFar_16A184814;

struct InitRange
{
    InitRange(float end, float start, float nearPlane, float farPlane)
    {
        g_PrevEnd_16A184808 = end;
        g_PrevStart_16A184810 = start;
        g_PrevNear_16A184804 = nearPlane;
        g_PrevFar_16A184814 = farPlane;
    }
};
struct ScaleBias { float scale, bias; };
struct Params { float offset, pad[3]; ScaleBias left, right; };
struct ConVar { byte pad[0x68]; float value; };
using Callback = void (*)();
struct Buffer { void* head; byte* data; unsigned offset; };
extern "C"
{
    extern int (*IsQueued_14C1DF2F8)();
    extern Buffer* (*Reserve_14C1DF318)(Callback, int, int);
    extern void (*End_14C1DF328)(int);
    void Flush_14026AA50();
    void Apply_1403B3720();
    extern Params g_Params_167208A50;
    extern Params* g_Current_14171AE88;
    extern ConVar *g_End_141F04C28, *g_Start_141F04A48, *g_Near_141F04B88, *g_Far_141F04EA8;
}
}

// @decomp va=0x140764cb0 symbol=UpdateRange_140764CB0 status=cleaned name=UpdateRenderRange subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateRange_140764CB0()
{
    if (IsQueued_14C1DF2F8())
    {
        Buffer* buffer = Reserve_14C1DF318(Flush_14026AA50, 8, 7);
        *reinterpret_cast<Callback*>(buffer->data + buffer->offset) = UpdateRange_140764CB0;
        End_14C1DF328(8);
        return;
    }
    float end = g_End_141F04C28->value;
    float start = g_Start_141F04A48->value;
    float nearPlane = g_Near_141F04B88->value;
    float farPlane = g_Far_141F04EA8->value;
    static InitRange init(end, start, nearPlane, farPlane);
    if (g_PrevEnd_16A184808 != end || g_PrevStart_16A184810 != start || g_PrevNear_16A184804 != nearPlane || g_PrevFar_16A184814 != farPlane)
    {
        g_PrevEnd_16A184808 = end;
        g_PrevStart_16A184810 = start;
        g_PrevNear_16A184804 = nearPlane;
        g_PrevFar_16A184814 = farPlane;
        float s = 1.0f / (end - start);
        bool left = float(fabs(double(end - start))) > FLT_EPSILON;
        float b = -(s * start);
        g_Params_167208A50.left.scale = left ? s : 0;
        g_Params_167208A50.left.bias = left ? b : 0;
        bool right = float(fabs(double(nearPlane - farPlane))) > FLT_EPSILON;
        float scale = 1.0f / (farPlane - nearPlane);
        float bias = -(scale * nearPlane);
        g_Params_167208A50.right.scale = right ? scale : 0;
        g_Params_167208A50.right.bias = right ? bias : 0;
        g_Params_167208A50.offset = left ? start : 0.0f;
    }
    g_Current_14171AE88 = &g_Params_167208A50;
    Apply_1403B3720();
}
