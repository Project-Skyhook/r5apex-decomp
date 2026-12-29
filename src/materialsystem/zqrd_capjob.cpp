#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Rect { u32 x,y,w,h; };
struct Mapping { void* data; u32 pitch, depthPitch; };
struct Context
{
    struct Methods
    {
        void* slots[14];
        int (*Map)(Context*, void*, u32, u32, u32, Mapping*);
    }* methods;
};
struct State
{
    void* source;
    u32 sw, sh;
    void* output;
    u32 dw, dh;
    void* pixels;
    u32 pitch, xStep, xRemainder, yStep, yRemainder, size;
};
struct Job
{
    u64 height;
    void (*callback)();
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void* next;
    byte pad[16];
};
extern "C" State g_Capture_1671FB930;
extern "C" Context* g_Context_14D3F7F10;
extern "C" void* g_CaptureTexture_14D3FC4B8;
extern "C" bool g_GdiCapture_14C1DB0DF;
extern "C" byte g_Queue_14D40B3FE;
extern "C" u32 g_CaptureJob_14D3FC4C0;
extern "C" Job g_Jobs_167EE3E00[];
extern "C" u32 AllocJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, u32);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void CaptureMapped_140404DF0();
extern "C" void CaptureGdiScreen_140404ED0();

static FORCEINLINE u32 Submit(u32 height, void (*callback)())
{
    byte queue = g_Queue_14D40B3FE;
    u32 index = AllocJob_14045CDF0();
    Job& job = g_Jobs_167EE3E00[index];
    job.height = height;
    job.callback = callback;
    job.queue = queue;
    job.flags = 0;
    job.reserved = 0;
    job.count = 1;
    job.start = 0;
    job.end = 0;
    job.next = nullptr;
    u32 serial = u32(job.state >> 32);
    _ReadWriteBarrier();
    QueueJob_14045A9D0(queue, index);
    SignalQueue_14045A700(queue, 1);
    return (serial & 0xfffff000) | index | 0x3000;
}
}

// @decomp va=0x140405470 symbol=ComplexRender_140405470 status=cleaned name=QueueScreenCapture subsys=rendering
extern "C" DECOMP_NOINLINE void ComplexRender_140405470(Rect* source, Rect* dest, void* output)
{
    void* texture = g_CaptureTexture_14D3FC4B8;
    if (texture)
    {
        u32 dh = dest->h, dw = dest->w;
        u32 sh = source->h, sw = source->w;
        Mapping map;
        g_Context_14D3F7F10->methods->Map(g_Context_14D3F7F10, texture, 0, 1, 0, &map);
        g_Capture_1671FB930.pixels = map.data;
        g_Capture_1671FB930.pitch = map.pitch;
        g_Capture_1671FB930.xStep = sw / dw;
        g_Capture_1671FB930.xRemainder = sw % dw;
        g_Capture_1671FB930.yStep = sh / dh;
        g_Capture_1671FB930.yRemainder = sh % dh;
        g_Capture_1671FB930.source = texture;
        g_Capture_1671FB930.sw = sw;
        g_Capture_1671FB930.sh = sh;
        g_Capture_1671FB930.output = output;
        g_Capture_1671FB930.dw = dw;
        g_Capture_1671FB930.dh = dh;
        g_Capture_1671FB930.size = sw * sh;
        g_CaptureJob_14D3FC4C0 = Submit(dh, CaptureMapped_140404DF0);
    }
    else if (g_GdiCapture_14C1DB0DF)
    {
        u32 dh = dest->h;
        g_Capture_1671FB930.sw = source->w;
        g_Capture_1671FB930.sh = source->h;
        g_Capture_1671FB930.dw = dest->w;
        g_Capture_1671FB930.source = nullptr;
        g_Capture_1671FB930.output = output;
        g_Capture_1671FB930.dh = dh;
        g_CaptureJob_14D3FC4C0 = Submit(dh, CaptureGdiScreen_140404ED0);
    }
}
