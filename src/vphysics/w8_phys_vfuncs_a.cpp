// CMatSystemSurface cursor and global state accessors
#include "tier0/platform.h"

namespace MatSurfStateImpl
{
    struct SurfaceGlobals
    {
        u8 pad00[0x6C];
        s32 val6C;
    };
    extern SurfaceGlobals* g_pSurfGlobals_141f0b188;
    extern void (*g_pSetCursorFn_14d410ac0)(u32);
}

using namespace MatSurfStateImpl;

// @decomp va=0x1405444c0 symbol=CMatSystemSurface_SetCursor status=cleaned name=CMatSystemSurface::SetCursor subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_SetCursor(void* /*self*/, u16 cursor)
{
    g_pSetCursorFn_14d410ac0(cursor);
}

// @decomp va=0x140544570 symbol=CMatSystemSurface_GetGlobalVal6C status=cleaned name=CMatSystemSurface::vfunc_165 subsys=physics
extern "C" DECOMP_NOINLINE s32 CMatSystemSurface_GetGlobalVal6C()
{
    return g_pSurfGlobals_141f0b188->val6C;
}
