// Client entity scanf wrapper and RandomInt script binding.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>

namespace AgW6kScanfRand
{

struct CSQString
{
    u8 pad0[0x40];
    char m_szText[1];
};

struct CSQObject
{
    u32 m_nType;   // +0x00
    s32 m_nPad04;  // +0x04
    union
    {
        s64 m_nRaw64;
        s32 m_nInt;
        float m_flFloat;
        CSQString* m_pString;
    };             // +0x08
};

static_assert(sizeof(CSQObject) == 0x10, "CSQObject must be 0x10 bytes");

struct CSQSharedState
{
    u8 pad0[0x4428];
    void* m_pErrorHandler; // +0x4428
    u8 pad4430[0x08];
    s32 m_nErrorFlag;      // +0x4438
};

struct CSQVM
{
    u8 pad0[0x58];
    CSQObject* m_pArgs;       // +0x58
    CSQSharedState* m_pState; // +0x60
};

struct RandomStream
{
    struct Vtbl
    {
        void* reserved[3];
        s32 (*RandomInt)(RandomStream*, s32, s32);
    }* vtbl;
};

struct FormatMsg
{
    u8 header[9];
    char text[0x10f];
};

extern "C"
{
    extern RandomStream* g_pRandom_14d415020; // 0x14d415020
    FormatMsg* Format_140222110(FormatMsg* msg, const char* fmt, ...);
    void sq_throwerror_1410651e0(CSQVM* vm, const char* msg);
    void sq_pushinteger_141061c70(CSQVM* vm, s32 val);
    void sq_error_cb_141055b50(void* handler, CSQVM* vm);
}

static FORCEINLINE s32 SQ_GetInt(const CSQObject* arg)
{
    s32 val;
    if (arg->m_nType & 0x04000000u)
        val = (arg->m_nType == 0x05000004u) ? static_cast<s32>(arg->m_flFloat) : arg->m_nInt;
    return val;
}

static FORCEINLINE s32 SQ_Finish(CSQVM* vm, s32 ret)
{
    CSQSharedState* st = vm->m_pState;
    if (st->m_nErrorFlag != 0)
    {
        sq_error_cb_141055b50(st->m_pErrorHandler, vm);
        return -1;
    }
    return ret;
}

} // namespace AgW6kScanfRand

using namespace AgW6kScanfRand;

extern "C" {

// @decomp va=0x1406bd950 symbol=sub_1406bd950 status=cleaned name=sub_1406bd950 subsys=client_entities
DECOMP_NOINLINE s32 sub_1406bd950(const char* text, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    s32 ret = vsscanf(text, fmt, args);
    va_end(args);
    return ret;
}

// @decomp va=0x1408f1740 symbol=sub_1408f1740 status=cleaned name=sub_1408f1740 subsys=client_entities
DECOMP_NOINLINE s32 sub_1408f1740(CSQVM* vm)
{
    s32 low = 0;
    s32 high = SQ_GetInt(&vm->m_pArgs[1]);
    s32 ret;
    if (high < 1)
    {
        FormatMsg err;
        sq_throwerror_1410651e0(vm, Format_140222110(&err, "RandomInt: max value (%i) must be greater than 0", high)->text);
        ret = -1;
    }
    else
    {
        sq_pushinteger_141061c70(vm, g_pRandom_14d415020->vtbl->RandomInt(g_pRandom_14d415020, low, high - 1));
        ret = 1;
    }
    return SQ_Finish(vm, ret);
}

} // extern "C"
