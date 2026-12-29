// Source Engine codecs/miles script runtime: parses printf-style format specifiers.
#include <cstring>
#include "tier0/platform.h"


namespace
{
extern "C" const char Flags_1415B5CD8[];
extern "C" const char WidthError_1415B5CC0[], PrecisionError_1415B5CA0[], FormatError_1415B5C90[];
extern "C" int Error_1410651E0(void*, const char*);
extern "C" int Digit_1411BADD8(int);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" const char* Find_14119E744(const char*, int);
}

// @decomp va=0x14105f7a0 symbol=Miles_ParseFormat_14105F7A0 status=cleaned name=Miles_ParseFormat subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_ParseFormat_14105F7A0(void* vm, char* output, const char* text, int index, int* size)
{
    int start = index;
    output[0] = '%';
    char digits[4];
    int count = 0;
    while (Find_14119E744(Flags_1415B5CD8, text[index]))
        ++index;
    while (Digit_1411BADD8(text[index]))
    {
        digits[count] = text[index];
        ++index;
        if (++count >= 3)
            return Error_1410651E0(vm, WidthError_1415B5CC0);
    }
    digits[count] = 0;
    *size = count > 0 ? ToInt_1411ADD80(digits) : 0;

    if (text[index] == '.')
    {
        ++index;
        count = 0;
        while (Digit_1411BADD8(text[index]))
        {
            digits[count] = text[index];
            ++index;
            if (++count >= 3)
                return Error_1410651E0(vm, PrecisionError_1415B5CA0);
        }
        digits[count] = 0;
        if (count > 0)
            *size += ToInt_1411ADD80(digits);
    }
    if (index - start > 20)
        return Error_1410651E0(vm, FormatError_1415B5C90);
    std::memcpy(output + 1, text + start, index - start + 1);
    output[index - start + 2] = 0;
    return index;
}
