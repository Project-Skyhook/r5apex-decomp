#include "tier0/platform.h"

namespace
{
struct BufDesc
{
    u8  pad_00[0x08];
    s32 size;
    s32 first;
};

struct BufSlot
{
    u8       pad_00[0x08];
    BufDesc* desc; // +0x08
    u8       pad_10[0x08];
};
static_assert(sizeof(BufSlot) == 0x18, "BufSlot size");

struct UploadParams
{
    u8  hdr[8];
    s32 stride, reserved;
    s32 offset;    // +0x10
    s32 size;      // +0x14
};

struct RenderContext;
struct ContextMethods
{
    void* reserved0;
    void (*Release)(RenderContext*);
    byte reserved10[0x308 - 0x10];
    void (*Upload)(RenderContext*, UploadParams*, void*, s32, u8);
    byte reserved310[0x18];
    void (*UploadIndexed)(RenderContext*, UploadParams*, void*, s32, u8);
    byte reserved330[0x18];
    void (*UploadRange)(RenderContext*, s32, s32, s32, u8, void*);
};
struct RenderContext
{
    ContextMethods* methods;
};
struct Device;
struct DeviceMethods
{
    byte reserved[0x3f0];
    RenderContext* (*GetContext)(Device*);
};
struct Device { DeviceMethods* methods; };
struct ContextScope
{
    RenderContext* context;
    explicit ContextScope(Device* dev) : context(dev->methods->GetContext(dev)) {}
    ~ContextScope() { context->methods->Release(context); }
    RenderContext* operator->() const { return context; }
    operator RenderContext*() const { return context; }
};


extern "C" u8          g_UploadReady_1694b4500;
extern "C" BufSlot*    g_UploadSlots_1694b44f8;
extern "C" Device*     g_pGfxDevice_14d40b320;
extern "C" UploadParams g_UploadHdr_1694b44d8;
extern "C" s32         g_UploadHandle_1694b44f0;
extern "C" u8          g_UploadAux_142347f90;
}

// @decomp va=0x140af4a90 symbol=Gfx_UploadSlotRange_140AF4A90 status=cleaned name=UploadSlotRange subsys=particles
extern "C" DECOMP_NOINLINE void Gfx_UploadSlotRange_140AF4A90(s32 mode, u32 first, u32 length, u8 flag)
{
    if (!g_UploadReady_1694b4500)
        return;
    BufSlot* slots = g_UploadSlots_1694b44f8 + first;
    s32 startIdx = slots[0].desc->first;
    BufDesc* endDesc = (slots + length)[-1].desc;
    s32 count = endDesc->size + endDesc->first - startIdx;
    if (!count)
        return;

    Device* dev = g_pGfxDevice_14d40b320;
    ContextScope ctx(dev);

    UploadParams p = g_UploadHdr_1694b44d8;
    p.offset = g_UploadHdr_1694b44d8.offset + p.stride * startIdx;
    p.size = count;

    if (mode == 2)
        ctx->methods->UploadIndexed(ctx, &p, &g_UploadAux_142347f90, g_UploadHandle_1694b44f0, flag);
    else if (mode == 1)
        ctx->methods->UploadRange(ctx, startIdx, count, g_UploadHandle_1694b44f0, flag, &g_UploadAux_142347f90);
    else
        ctx->methods->Upload(ctx, &p, &g_UploadAux_142347f90, g_UploadHandle_1694b44f0, flag);

}
