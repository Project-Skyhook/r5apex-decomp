#include "tier0/platform.h"
#include <intrin.h>
#include <stdarg.h>

extern "C" void* g_pEngineClient_14D415040;
extern "C" u8 g_StrBuf_16A29E4A0[0x400];
extern "C" u64* Fn_1401B5A00();
extern "C" int Format_1411ABF48(u64, char*, size_t, const char*, void*, va_list);

// @decomp va=0x1405fb850 symbol=FormatMessage_1405FB850 status=cleaned name=FormatMessage subsys=client_entities
extern "C" DECOMP_NOINLINE void FormatMessage_1405FB850(const char* fmt, ...)
{
    typedef bool(__cdecl* BoolFn)(void*);
    if ((*(BoolFn*)(*(u8**)g_pEngineClient_14D415040 + 0xE0))(g_pEngineClient_14D415040))
        return;
    if ((*(BoolFn*)(*(u8**)g_pEngineClient_14D415040 + 0x7B0))(g_pEngineClient_14D415040))
        return;
    va_list ap;
    va_start(ap, fmt);
    int n = Format_1411ABF48(*Fn_1401B5A00() | 1, (char*)g_StrBuf_16A29E4A0, 0x400, fmt, 0, ap);
    if (n < 0) n = -1;
    _ReadWriteBarrier();
    u32 last;
    _addcarry_u32(0, g_StrBuf_16A29E4A0[0x3ff], 0, &last);
    if ((u32)n > 0x3ff)
        last = 0;
    g_StrBuf_16A29E4A0[0x3ff] = static_cast<u8>(last);
    va_end(ap);
}
