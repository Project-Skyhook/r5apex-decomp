#include <cstring>
#include "tier0/platform.h"

namespace ParseFloatsC428D0
{
extern "C" char* StrNCpy_1411BD6D0(char* dst, const char* src, size_t maxLen);
extern "C" double Atof_1411B2F0C(const char* str);
} // namespace ParseFloatsC428D0

// @decomp va=0x140c428d0 symbol=UTIL_StringToFloatArray_140C428D0 status=cleaned name=UTIL_StringToFloatArray subsys=server_and_world
extern "C" DECOMP_NOINLINE void UTIL_StringToFloatArray_140C428D0(float* pVector, s32 count, const char* pString)
{
    using namespace ParseFloatsC428D0;
    char tempstring[128];
    const char* source;
    std::memcpy(&source, &pString, sizeof(source));
    StrNCpy_1411BD6D0(tempstring, source, sizeof(tempstring));
    tempstring[127] = '\0';

    const char* token = tempstring;
    const char* pstr = tempstring;
    s32 i = 0;
    for (; i < count; ++i)
    {
        pVector[i] = static_cast<float>(Atof_1411B2F0C(token));
        while (*pstr && *pstr <= ' ')
            ++pstr;
        while (*pstr && *pstr > ' ')
            ++pstr;
        if (!*pstr)
            break;
        ++pstr;
        token = pstr;
    }

    for (s32 j = i + 1; j < count; ++j)
        pVector[j] = 0.0f;
}
