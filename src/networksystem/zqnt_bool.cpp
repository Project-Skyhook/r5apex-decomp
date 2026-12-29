// Network: parses a boolean token (true/false) from a text parser.
#include "tier0/platform.h"
#include <string.h>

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

// @decomp va=0x140301a40 symbol=ParseBoolean_140301A40 status=cleaned name=ParseBoolean subsys=network
extern "C" DECOMP_NOINLINE bool ParseBoolean_140301A40(Parser *p)
{
    Token value;
    if (!Read(p, value) || !AtEnd(p))
        return false;
    if (value.kind == 6)
    {
        if (u64(value.integer) > 1)
            return false;
        *static_cast<int *>(p->destination) = int(value.integer);
        return true;
    }
    if (value.kind != 3)
        return false;
    if (!strcmp(value.text, "false"))
    {
        *static_cast<int *>(p->destination) = 0;
        return true;
    }
    if (!strcmp(value.text, "true"))
    {
        *static_cast<int *>(p->destination) = 1;
        return true;
    }
    return false;
}
