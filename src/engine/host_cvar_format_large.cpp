// Source Engine: Copies and normalizes numeric ConVar value strings in a 256-byte static buffer.

#include "tier0/platform.h"
#include <string.h>

extern "C" char g_formattedValue_16992CCC0[256];
extern "C" int V_snprintf_14047CBE0(char*, int, const char*, ...);

// @decomp va=0x140230190 symbol=FormatValue_140230190 status=cleaned name=FormatValue_140230190 subsys=engine_core
extern "C" DECOMP_NOINLINE const char* FormatValue_140230190(const char* input)
{
    char* text = g_formattedValue_16992CCC0;
    V_snprintf_14047CBE0(text, 256, "%s", input);
    if (s64(strlen(text)) < 1)
        return text;

    int counts[3] = {};
    for (char* p = text; *p; ++p)
    {
        if (*p == '-')
            ++counts[0];
        else if (*p == '+')
            ++counts[1];
        else if (*p >= '0' && *p <= '9')
            continue;
        else if (*p == '.')
            ++counts[2];
        else
            return text;
    }
    for (int i = 0; i < 3; ++i)
        if (counts[i] > 1)
            return text;
    if (counts[0] && counts[1])
        return text;

    if (strstr(text, "."))
    {
        char* end = text + strlen(text) - 1;
        while (*end && end >= text)
        {
            if (*end == '0')
                *end-- = 0;
            else
            {
                if (*end == '.')
                    *end = end == text ? '0' : 0;
                break;
            }
        }
    }
    return text;
}
