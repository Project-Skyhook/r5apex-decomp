#include "tier0/platform.h"
#include "tier1/stricmp.h"
#include <limits.h>

extern "C" int IsDigit_1411BADD8(int);
extern "C" int ToUpper_1411BC5D8(int);

extern "C" void Error_14108B3C0(void*, const char*, ...);

// @decomp va=0x14108cc80 symbol=ParseHex_14108CC80 status=cleaned subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int ParseHex_14108CC80(void* lexer, const char* text)
{
    unsigned value = 0;
    const char* p = text;
    while (*p)
    {
        if (IsDigit_1411BADD8(*p))
            value = value * 16 + *p - '0';
        else
            value = value * 16 + ToUpper_1411BC5D8(*p) - 'A' + 10;
        ++p;
    }
    auto length = p - text;
    if (length >= 8 && (length > 8 || V_stricmp_Unrolled(text, "7FFFFFFF") > 0))
        Error_14108B3C0(lexer, "Integer %s is out of range [%i to %i]", text, INT_MIN, INT_MAX);
    return value;
}

// @decomp va=0x14108cdc0 symbol=ParseOctal_14108CDC0 status=cleaned subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int ParseOctal_14108CDC0(void* lexer, const char* text)
{
    unsigned value = 0;
    const char* p = text;
    while (*p)
    {
        value = value * 8 + *p - '0';
        ++p;
    }
    auto length = p - text;
    if (length >= 11 && (length > 11 || V_stricmp_Unrolled(text, "17777777777") > 0))
        Error_14108B3C0(lexer, "Integer %s is out of range [%i to %i]", text, INT_MIN, INT_MAX);
    return value;
}
