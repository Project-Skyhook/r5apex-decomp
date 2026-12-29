// Source Engine CMaterialSystem queued command wrappers.

#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

struct CmdBuf
{
    u8  pad_00[0x08];
    u8* base;
    u32 offset;
};

struct VideoMode_t
{
    u8 pad_00[0x14];
    u8 flags14;
    u8 pad_15[0x27];
};
static_assert(sizeof(VideoMode_t) == 0x3c, "VideoMode_t size");

struct CMatSysObj
{
    u8  pad_00[0x8f8];
    s32 adapter8F8;
};

extern "C" {
extern void*       g_DeviceCtx_14d40b378;
extern void*       g_pAdapterWnd_14c1db0b0;
extern VideoMode_t g_VideoMode_14c1db068;

CmdBuf* __fastcall RenderQueue_Alloc_3de660(void* fn, s32 sz, s32 align);
void    __fastcall RenderQueue_Commit_3df1b0(s32 sz);
void    __fastcall RenderQueue_Flush_3df090();
void    __fastcall sub_1403e5690();
void    __fastcall TexMgr_AllocateStandardRenderTargets_1403e37f0(void* mgr);
void    __fastcall sub_1403c1230(void* self);

void QRC_Exec_3cba10();
void Gfx_InitDevice_140406fa0();
}

static FORCEINLINE u8* ReserveCmd(void* execFn, s32 size, s32 align)
{
    CmdBuf* buf = RenderQueue_Alloc_3de660(execFn, size, align);
    u64 addr;
    _addcarry_u64(0, buf->offset, reinterpret_cast<u64>(buf->base), &addr);
    return reinterpret_cast<u8*>(addr);
}

static FORCEINLINE void ClearSlot(void* cmd, size_t off)
{
    std::memset(static_cast<u8*>(cmd) + off, 0, sizeof(u64));
}

// @decomp va=0x1403bbeb0 symbol=CMaterialSystem_vfunc_15 status=cleaned name=CMaterialSystem::vfunc_15 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CMaterialSystem_vfunc_15(CMatSysObj* self, void* wnd, const VideoMode_t* mode)
{
    s32 adapter = self->adapter8F8;
    g_pAdapterWnd_14c1db0b0 = wnd;
    s32 result;
    struct Cmd { void* fn; s32* out; void* wnd; s32 adapter; s32 pad; const VideoMode_t* mode; };
    static_assert(sizeof(Cmd) == 0x28, "Cmd size");
    Cmd* cmd = reinterpret_cast<Cmd*>(ReserveCmd(reinterpret_cast<void*>(&QRC_Exec_3cba10), sizeof(Cmd), 7));
    ClearSlot(cmd, 0x18);
    cmd->fn = reinterpret_cast<void*>(&Gfx_InitDevice_140406fa0);
    cmd->out = &result;
    cmd->wnd = wnd;
    cmd->adapter = adapter;
    cmd->mode = mode;
    RenderQueue_Commit_3df1b0(sizeof(Cmd));
    RenderQueue_Flush_3df090();
    if (!result)
        return false;
    g_VideoMode_14c1db068 = *mode;
    if (result == 2)
        g_VideoMode_14c1db068.flags14 |= 1;
    sub_1403e5690();
    void* mgr = reinterpret_cast<void*(*)(void*)>(
        (*reinterpret_cast<void***>(g_DeviceCtx_14d40b378))[0x180 / 8])(g_DeviceCtx_14d40b378);
    TexMgr_AllocateStandardRenderTargets_1403e37f0(mgr);
    sub_1403c1230(self);
    return true;
}
