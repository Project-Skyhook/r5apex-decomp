// @decomp-flags /d2SSAOptimizerCFG-
#include "tier0/pointer_bits.h"

namespace
{
struct ICommandLineVtbl
{
    void* pad00[0x58 / 8];
    s32 (__fastcall* CheckParm)(void* self, const char* name); // +0x58
};

struct ICommandLine
{
    ICommandLineVtbl* vtbl;
};

extern "C" ICommandLine g_CmdLine_141F07600;
extern "C" bool g_CmdLineReady_167208B0D;
extern "C" const char* FindString_140436E40(const char*, const char*);

static FORCEINLINE s32 Q_strnicmp_inline(const char* a, const char* b, size_t n)
{
    while (n--)
    {
        s32 ca = *a++;
        s32 cb = *b++;
        if (ca != cb)
        {
            ca = (ca >= 'a' && ca <= 'z') ? ca - 32 : ca;
            cb = (cb >= 'a' && cb <= 'z') ? cb - 32 : cb;
            if (ca != cb)
                return ca > cb ? 1 : -1;
        }
        if (!ca)
            return 0;
    }
    return 0;
}

}

// @decomp va=0x1402386b0 symbol=Engine_DetectGameMode status=cleaned name=Engine_DetectGameMode subsys=engine_core
extern "C" DECOMP_NOINLINE s32 Engine_DetectGameMode(const char* modeName, const char* mapName)
{
    const char* mode = PointerOps::ThroughSimd(modeName);
    ICommandLine* cl = PointerOps::ThroughCarry(&g_CmdLine_141F07600);
    if (!g_CmdLineReady_167208B0D) cl = nullptr;
    if (cl->vtbl->CheckParm(cl, "-force_pve"))
        return 2;
    ICommandLine* cl2 = PointerOps::ThroughCarry(&g_CmdLine_141F07600);
    if (!g_CmdLineReady_167208B0D) cl2 = nullptr;
    if (cl2->vtbl->CheckParm(cl2, "-force_mp"))
        return 1;
    if (Q_strnicmp_inline(mode, "solo", 4) == 0)
        return 3;
    return FindString_140436E40(mapName, "_PVE") ? 2 : 1;
}
