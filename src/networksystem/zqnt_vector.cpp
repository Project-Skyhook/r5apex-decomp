// Network: parses a vector token sequence from a text parser.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace
{
struct Token
{
    int kind, length;
    union
    {
        char text[248];
        s64 integer;
        double real;
    };
};
struct Parser
{
    const byte *cursor, *start;
    void *input;
    const byte *savedCursor, *savedStart;
    byte reserved[24];
    unsigned flags;
    int pad;
    bool newline, savedNewline, first, savedFirst;
    byte state[12];
    int line, savedLine;
    int errors, stopped;
    const byte *type;
    void *destination;
};
extern "C" bool Scan_140444130(Parser *, Token *);
extern "C" bool ExpectedToken_140444710(Parser *, const char *);
extern "C" const char *g_Real_1413136B8;
extern "C" const char *g_TokenNames_141313680[];
extern "C" bool Report_140444620(Parser *, Token *);

static FORCEINLINE bool Read(Parser *p, Token &token)
{
    p->savedCursor = p->cursor;
    p->savedStart = p->start;
    p->savedLine = p->line;
    p->savedNewline = p->newline;
    p->savedFirst = p->first;
    if (!Scan_140444130(p, &token))
        return false;
    if ((p->flags & 0x100) && *p->cursor > ' ')
    {
        const byte *cursor = p->cursor;
        while (*cursor > ' ')
            ++cursor;
        p->cursor = cursor;
        unsigned length = unsigned(p->cursor - p->start);
        if (length < sizeof(token.text))
        {
            token.kind = 4;
            memcpy(token.text, p->start, length);
            token.text[length] = 0;
        }
        else
        {
            token.kind = 0;
            memcpy(token.text, "String too long to fit in a token", 34);
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Restore(Parser *p)
{
    p->cursor = p->savedCursor;
    p->line = p->savedLine;
    p->newline = p->savedNewline;
    p->first = p->savedFirst;
    p->start = p->savedStart;
    p->savedCursor = nullptr;
    p->savedLine = 0;
}

static FORCEINLINE bool ReadNumber(Parser *p, Token &value)
{
    p->first = true;
    if (!Read(p, value))
        return false;
    if (value.kind == 7)
        return true;
    if (value.kind == 6)
    {
        value.real = double(value.integer);
        value.kind = 7;
        return true;
    }
    return ExpectedToken_140444710(p, g_Real_1413136B8);
}

static FORCEINLINE bool Require(Parser *p, int kind)
{
    Token token;
    bool ok;
    if (!Read(p, token))
    {
        if (p->stopped)
            ok = false;
        else
            ok = Report_140444620(p, &token);
    }
    else if (token.kind != kind)
        ok = ExpectedToken_140444710(p, g_TokenNames_141313680[kind]);
    else
        return true;
    _ReadWriteBarrier();
    return ok;
}
}

// @decomp va=0x140302030 symbol=ParseVector_140302030 status=cleaned name=ParseVector subsys=network
extern "C" DECOMP_NOINLINE bool ParseVector_140302030(Parser *p)
{
    unsigned count = *p->type - 4;
    Token token;
    float components[4];
    if (!Read(p, token))
        goto failed;
    if (token.kind == 36)
    {
        for (unsigned i = 0; i < count; ++i)
        {
            if (!ReadNumber(p, token) || !Require(p, i + 1 == count ? 38 : 13))
                goto failed;
            float number = _mm_cvtss_f32(_mm_set_ss(float(token.real)));
            components[unsigned(_mm_cvtsi128_si32(_mm_cvtsi32_si128(i)))] = number;
        }
    }
    else
    {
        Restore(p);
        for (unsigned i = 0; i < count; ++i)
        {
            if (!ReadNumber(p, token))
                goto failed;
            float number = _mm_cvtss_f32(_mm_set_ss(float(token.real)));
            components[unsigned(_mm_cvtsi128_si32(_mm_cvtsi32_si128(i)))] = number;
        }
    }
    memcpy(p->destination, components, sizeof(float) * count);
    return true;
failed:
    return false;
}
