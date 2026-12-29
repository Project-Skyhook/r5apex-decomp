#include "tier0/platform.h"

namespace
{
struct Localize
{
    struct Methods
    {
        void* reserved[11];
        const u16* (*Find)(Localize*, const char*);
    }* methods;
};

extern "C" Localize* g_Localize_14D40B388;
extern "C" size_t FormatText_1402F33E0(char*, size_t, const char*, ...);

static FORCEINLINE unsigned ReadCharacter(const u16*& text)
{
    unsigned code = *text++;
    if (code >= 0xd800 && code <= 0xdfff)
    {
        unsigned low = *text++;
        code = ((code - 0xd800) << 10) + (low - 0xdc00) + 0x10000;
    }
    return code;
}

static FORCEINLINE unsigned WriteCharacter(char* dst, unsigned code)
{
    if (code <= 0x7f)
    {
        dst[0] = char(code);
        return 1;
    }
    if (code <= 0x7ff)
    {
        dst[0] = char((code >> 6) | 0xc0);
        dst[1] = char((code & 63) | 0x80);
        return 2;
    }
    if (code <= 0xffff)
    {
        dst[0] = char((code >> 12) | 0xe0);
        dst[1] = char(((code >> 6) & 63) | 0x80);
        dst[2] = char((code & 63) | 0x80);
        return 3;
    }
    dst[0] = char((code >> 18) | 0xf0);
    dst[1] = char(((code >> 12) & 63) | 0x80);
    dst[2] = char(((code >> 6) & 63) | 0x80);
    dst[3] = char((code & 63) | 0x80);
    return 4;
}
}

// @decomp va=0x1402fb4e0 symbol=FormatLocalizedText_1402FB4E0 status=cleaned name=FormatLocalizedText subsys=network
extern "C" DECOMP_NOINLINE bool FormatLocalizedText_1402FB4E0(const char* token, const char** args,
    unsigned argCount, char* output, unsigned size, unsigned* written)
{
    const u16* text = g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token);
    if (!text)
    {
        size_t length = FormatText_1402F33E0(output, size, "%s", token);
        if (length >= size - 1)
            return false;
        if (written)
            *written = unsigned(length + 1);
        return true;
    }

    unsigned pos = 0;
    while (unsigned code = ReadCharacter(text))
    {
        if (code == '%' && text[0] == 's' && text[1] >= '1' && text[1] <= '9' && unsigned(text[1] - '1') < argCount)
        {
            const char* arg = args[unsigned(text[1] - '1')];
            text += 2;
            while (*arg)
            {
                if (pos + 1 >= size)
                    return false;
                output[pos++] = *arg++;
            }
            continue;
        }
        if (pos + 4 >= size)
            return false;
        pos += WriteCharacter(output + pos, code);
    }
    output[pos] = 0;
    if (written)
        *written = pos + 1;
    return true;
}
