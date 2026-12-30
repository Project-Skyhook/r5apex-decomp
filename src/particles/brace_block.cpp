#include "tier1/stricmp.h"

extern "C" const char* NextToken_140BBFA30(const char* text, char* out);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

static FORCEINLINE int TokenCompare(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

// @decomp va=0x140bbf920 symbol=SkipBraceBlock_140BBF920 status=cleaned name=sub_140bbf920 subsys=particles
extern "C" DECOMP_NOINLINE const char* SkipBraceBlock_140BBF920(const char* text, char* token)
{
    s32 depth = 1;
    do
    {
        token[0] = '\0';
        if (text)
            text = NextToken_140BBFA30(text, token);
        if (!TokenCompare(token, "{"))
            ++depth;
        else if (!Compare_140466D30(token, "}"))
        {
            if (--depth == 0)
                return text;
        }
    } while (text);
    return nullptr;
}
