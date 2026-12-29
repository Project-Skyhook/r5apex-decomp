// @decomp-flags /fp:precise
// Source Engine: QHull precision restart helper compiled with /fp:precise.
#include "tier0/platform.h"

extern "C" {
    void speex_warning_int(void* fp, const char* fmt, const char* msg); // 0x1401dbcb0
    __declspec(noreturn) void QHull_LongJmp(void* env, s32 val);        // 0x14119e7d0
}

extern s32 g_QHullFlagA;     // 0x14d411548
extern s32 g_QHullFlagB;     // 0x14d410bc0
extern s32 g_QHullFlagC;     // 0x14d410b78
extern double g_QHullDist;   // 0x14d411560
extern s32 g_QHullPrintFlag; // 0x14d410b54
extern void* g_QHullStream;  // 0x14d4114a8
extern u8 g_QHullJmpBuf[];   // 0x14d411370

// @decomp va=0x14055a8b0 symbol=QHull_PrecisionRestart status=cleaned name=sub_14055a8b0 subsys=physics
extern "C" DECOMP_NOINLINE void QHull_PrecisionRestart(const char* reason)
{
    if (g_QHullFlagA && !g_QHullFlagB && !g_QHullFlagC && g_QHullDist < 8.988465674311579e+307)
    {
        if (g_QHullPrintFlag)
            speex_warning_int(g_QHullStream, "qh_precision: qhull restart because of %s\n", reason);
        QHull_LongJmp(g_QHullJmpBuf, 3);
    }
}
