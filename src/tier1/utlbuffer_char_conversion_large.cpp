// Source Engine tier1: CUtlCharConversion::FindConversion implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct CUtlCharConversion
{
    struct Conversion
    {
        intptr_t length;
        const char* text;
    };
    byte reserved[32];
    intptr_t count;
    intptr_t maxLength;
    char characters[256];
    Conversion conversions[256];
};
}

// @decomp va=0x14047da00 symbol=FindConversion_14047DA00 status=cleaned name=CUtlCharConversion::FindConversion subsys=engine_core
extern "C" DECOMP_NOINLINE char FindConversion_14047DA00(const CUtlCharConversion* table, const char* text, intptr_t* length)
{
    for (intptr_t i = 0; i < table->count; ++i)
    {
        if (!strcmp(text, table->conversions[table->characters[i]].text))
        {
            *length = table->conversions[table->characters[i]].length;
            return table->characters[i];
        }
    }
    *length = 0;
    return 0;
}
