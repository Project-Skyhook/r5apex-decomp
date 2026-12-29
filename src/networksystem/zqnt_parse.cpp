// Network: implements ParseInteger, ParseFloat.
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
    byte tail[16];
    void *destination;
};
extern "C" bool Scan_140444130(Parser *, Token *);
extern "C" bool ExpectedToken_140444710(Parser *, const char *);
extern "C" const char *g_Integer_1413136B0, *g_Real_1413136B8;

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
            return false;
        }
    }
    return true;
}

static FORCEINLINE bool AtEnd(Parser *p)
{
    Token end;
    Read(p, end);
    int kind = end.kind;
    p->cursor = p->savedCursor;
    p->line = p->savedLine;
    p->newline = p->savedNewline;
    p->first = p->savedFirst;
    p->start = p->savedStart;
    p->savedCursor = nullptr;
    p->savedLine = 0;
    return kind == 1;
}
}

// @decomp va=0x140301c90 symbol=ParseInteger_140301C90 status=cleaned name=ParseInteger subsys=network
extern "C" DECOMP_NOINLINE bool ParseInteger_140301C90(Parser *p)
{
    Token value;
    p->first = true;
    if (!Read(p, value))
        return false;
    p = reinterpret_cast<Parser *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
    if (value.kind != 6 && !ExpectedToken_140444710(p, g_Integer_1413136B0))
        return false;
    if (!AtEnd(p))
        return false;
    int result = int(value.integer);
    if (result != value.integer)
        return false;
    *static_cast<int *>(p->destination) = result;
    return true;
}

// @decomp va=0x140301e50 symbol=ParseFloat_140301E50 status=cleaned name=ParseFloat subsys=network
extern "C" DECOMP_NOINLINE bool ParseFloat_140301E50(Parser *p)
{
    Token value;
    p->first = true;
    if (!Read(p, value))
        return false;
    if (value.kind != 7)
    {
        if (value.kind == 6)
        {
            value.real = double(value.integer);
            value.kind = 7;
        }
        else if (!ExpectedToken_140444710(p, g_Real_1413136B8))
            return false;
    }
    if (!AtEnd(p))
        return false;
    *static_cast<float *>(p->destination) = float(value.real);
    return true;
}
