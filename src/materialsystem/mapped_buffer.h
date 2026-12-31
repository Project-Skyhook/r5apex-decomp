#pragma once

#include "tier0/platform.h"

namespace RenderDevice
{
struct MapData {
    void* data;
    u32 rowPitch;
    u32 depthPitch;
};

struct D3DCtx {
    struct Methods {
        void* slots[7];
        void (*VsConstants)(D3DCtx*, u32, u32, void**);
        void* reserved;
        void (*PsShader)(D3DCtx*, void*, void*, u32);
        void* slots2[4];
        s32 (*Map)(D3DCtx*, void*, u32, u32, u32, MapData*);
        void (*Unmap)(D3DCtx*, void*, u32);
        void (*PsConstants)(D3DCtx*, u32, u32, void**);
    }* methods;
};

extern "C" D3DCtx* g_DeviceContext_14D3F7F10;
}
