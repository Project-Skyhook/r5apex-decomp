// Source Engine filesystem: CLocalize wide-string placeholder substitution.
#include "tier0/platform.h"
#include <string.h>

extern "C" wchar_t* __fastcall WcsNCpy_1411bc214(wchar_t* dst, const wchar_t* src, size_t count);

// @decomp va=0x1403a6420 symbol=CLocalize_vfunc_16 status=cleaned name=CLocalize::vfunc_16 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool CLocalize_vfunc_16(void* /*self*/, wchar_t* outBuf, size_t outBytes, const wchar_t* fmt, s64 argCount, const wchar_t** args)
{
    s64 outChars = static_cast<s64>(outBytes >> 1);
    s64 fmtLen = wcslen(fmt);
    while (*fmt != L'\0' && outChars > 0)
    {
        if (fmtLen >= 3 && fmt[0] == L'%' && fmt[1] == L's')
        {
            s64 idx = static_cast<s64>(fmt[2]) - L'1';
            if (idx < 0 || idx > 9)
            {
                *outBuf = L'\0';
                return false;
            }
            if (idx < argCount)
            {
                const wchar_t* rep = args[idx];
                s64 repLen = wcslen(rep);
                if (repLen > outChars)
                    repLen = outChars;
                WcsNCpy_1411bc214(outBuf, rep, static_cast<size_t>(repLen));
                outChars -= repLen;
                outBuf += repLen;
                fmt += 3;
                fmtLen -= 3;
                continue;
            }
        }
        *outBuf++ = *fmt++;
        --outChars;
        --fmtLen;
    }
    *outBuf = L'\0';
    return true;
}
