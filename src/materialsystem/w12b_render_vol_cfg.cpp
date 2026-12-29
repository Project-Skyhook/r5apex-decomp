// @decomp-flags /GA
#include "tier0/platform.h"

namespace VolumetricConfig
{

struct ConVarInt
{
    u8  pad00[0x6c];
    s32 value;
};

struct MatSysCaps3C
{
    u8  pad00[0x15];
    u8  pad15_lo   : 2;
    u8  volQuality : 2;
    u8  pad15_hi   : 4;
    u8  pad16[0x26];
};
static_assert(sizeof(MatSysCaps3C) == 0x3c, "MatSysCaps3C size");

struct IMaterialSystem
{
    void** vtbl;
};

struct CmdBuf400A80
{
    void* p00;
    u8*   base;
    u32   offset;
};

extern "C"
{
extern IMaterialSystem* g_pMatSys_14D40B378;
extern ConVarInt* g_pVolQuality_1419892B8;
extern u8 g_VolInitDone_14C1DB0DE;
extern void g_Func_14026AA50();
extern void g_Func_1403FFD40();
extern CmdBuf400A80* (*g_BeginCmd_14C1DF318)(void* fn, u32 size, u32 align);
extern void (*g_EndCmd_14C1DF328)(u32 size);

void SyncRender_1403DF090();
}

} // namespace VolumetricConfig

using namespace VolumetricConfig;

// Synchronizes rendering, clamps volumetric quality ConVar to [0, 2], updates material system caps, and queues volumetric init if needed.
// @decomp va=0x140400a80 symbol=UpdateVolumetricQuality_140400A80 status=cleaned name=UpdateVolumetricQuality subsys=rendering
extern "C" DECOMP_NOINLINE void UpdateVolumetricQuality_140400A80()
{
    SyncRender_1403DF090();

    typedef const MatSysCaps3C* (*GetCapsFn)(IMaterialSystem*);
    MatSysCaps3C caps = *((GetCapsFn)g_pMatSys_14D40B378->vtbl[0x180 / 8])(g_pMatSys_14D40B378);

    s32 q = g_pVolQuality_1419892B8->value;
    if (q < 0)
        q = 0;
    else if (q > 2)
        q = 2;

    caps.volQuality = (u8)q;

    typedef void (*SetCapsFn)(IMaterialSystem*, const MatSysCaps3C*);
    ((SetCapsFn)g_pMatSys_14D40B378->vtbl[0x188 / 8])(g_pMatSys_14D40B378, &caps);

    if (!g_VolInitDone_14C1DB0DE && caps.volQuality)
    {
        CmdBuf400A80* buf = g_BeginCmd_14C1DF318((void*)&g_Func_14026AA50, 8, 7);
        *(void**)(buf->base + buf->offset) = (void*)&g_Func_1403FFD40;
        g_EndCmd_14C1DF328(8);
    }
}
