// Source Engine networksystem: FindDefinitionLine implementation.
#include "tier0/platform.h"

namespace PersistenceLines
{
struct Buffer
{
    char* data;
    s64 capacity, growSize;
    s64 get, put;
    byte errors;
    byte flags;
    byte reserved[6];
    s64 maxPut, offset;
    bool (*overflow)(Buffer*, s64);
};

extern "C" void EatWhiteSpace_14047DCA0(Buffer*);
extern "C" bool EatComment_14047DD40(Buffer*);
extern "C" void GetLine_14047E440(Buffer*, char*, s64);
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" void Error_140464C60(const char*, ...);
}
using namespace PersistenceLines;

// @decomp va=0x14035e870 symbol=FindDefinitionLine_14035E870 status=cleaned name=FindDefinitionLine subsys=network
extern "C" DECOMP_NOINLINE bool FindDefinitionLine_14035E870(Buffer* __restrict buffer, const char* text, s64* index)
{
    s64 start = buffer->get;
    s64 count = 0;
    for (;;)
    {
        EatWhiteSpace_14047DCA0(buffer);
        if (EatComment_14047DD40(buffer))
            continue;
        char line[128];
        GetLine_14047E440(buffer, line, sizeof(line));
        if (!line[0])
        {
            Error_140464C60("Unexpected end of file when searching for line '%s'.\n", text);
            return false;
        }
        if (Find_14119E548(line, text))
            break;
        if (line[0] != '$')
            ++count;
    }

    *index = count;
    buffer->get = start;
    if (start > buffer->maxPut)
        buffer->errors |= 2;
    else
    {
        buffer->errors &= ~2;
        if (start < buffer->offset || start >= buffer->offset + buffer->capacity)
            buffer->overflow(buffer, -1);
    }
    return true;
}
