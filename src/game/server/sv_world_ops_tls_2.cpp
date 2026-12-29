// @decomp-ltcg
// Server thread-safe function-local static initializer helper.
#include "tier0/platform.h"

extern "C" __declspec(selectany) unsigned long _tls_index = 0;

extern "C" {
#pragma comment(linker, "/include:g_AgW2eTlsPrefix")
#pragma section(".tlsdata", long, read, write)
#pragma section(".tlsdata$ZZZ", long, read, write)
__declspec(selectany) __declspec(allocate(".tlsdata")) u8 g_AgW2eTlsPrefix[0x40] = {};
#pragma comment(linker, "/alternatename:_Init_thread_epoch=g_AgW2eInitThreadEpoch")
__declspec(selectany) __declspec(allocate(".tlsdata$ZZZ")) s32 g_AgW2eInitThreadEpoch = 0;
extern __declspec(thread) s32 _Init_thread_epoch;

void __fastcall _Init_thread_header_w2e(s32* pOnce);
void __fastcall _Init_thread_footer_w2e(s32* pOnce);

extern s32 g_val_c96100;
extern s32 g_guard_c96100;
}

// @decomp va=0x140c96100 size=97 status=cleaned symbol=sub_140c96100
extern "C" DECOMP_NOINLINE s32* sub_140c96100() {
    if (g_guard_c96100 > _Init_thread_epoch) {
        _Init_thread_header_w2e(&g_guard_c96100);
        if (g_guard_c96100 == -1) {
            g_val_c96100 = -1;
            _Init_thread_footer_w2e(&g_guard_c96100);
        }
    }
    g_val_c96100 = -1;
    return &g_val_c96100;
}
