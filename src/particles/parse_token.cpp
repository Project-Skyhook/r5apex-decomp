// @decomp-flags /d2SSAOptimizer-
#include "game/shared/token_break_set.h"

namespace
{
extern "C" bool g_InitSpecial_14172077A;
extern "C" byte g_Special_1694FE670[256];
}

// @decomp va=0x140bbfa30 symbol=ReadToken_140BBFA30 status=cleaned name=ParseToken subsys=particles
extern "C" DECOMP_NOINLINE const char* ReadToken_140BBFA30(const char* data, char* token)
{
    constexpr int capacity = TokenParser::Capacity;
    int length = 0;
    TokenParser::InitBreakSet(g_InitSpecial_14172077A, g_Special_1694FE670);

    unsigned char c;
skip:
    while ((c = *data) <= ' ')
    {
        if (!c)
            return nullptr;
        ++data;
    }
    if (c == '/' && data[1] == '/')
    {
        while (*data && *data != '\n')
            ++data;
        goto skip;
    }

    if (c == '"')
    {
        ++data;
        while (length < capacity)
        {
            c = *data++;
            if (c == '"' || !c)
            {
                token[length] = 0;
                return data;
            }
            token[length++] = c;
        }
        if (length >= capacity)
            token[--length] = 0;
    }

    if (g_Special_1694FE670[c])
    {
        *PointerOps::ThroughSimd(token + length) = c;
        unsigned index;
        _addcarry_u32(0, static_cast<unsigned>(length), 0, &index);
        token[s64(static_cast<int>(index)) + 1] = 0;
        return data + 1;
    }
    do
    {
        token[length++] = c;
        c = *++data;
        if (g_Special_1694FE670[c])
            break;
        if (length >= capacity)
            token[--length] = 0;
    } while (c > ' ');
    token[length] = 0;
    return data;
}
