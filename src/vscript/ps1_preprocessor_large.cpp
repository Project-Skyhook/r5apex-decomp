// Source Engine vscript: SQLexer::ReadPreprocessorKeyword implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Lexer
{
    byte reserved[0x1c];
    int column;
    byte buffer[0x18];
    int (*read)(void*);
    byte source[0x10];
    void* user;
    byte state[8];
    byte current;
};

extern "C" void Next_14108B3F0(Lexer*);
extern "C" void Error_14108B3C0(Lexer*, const char*, ...);

static FORCEINLINE byte ReadFirst(Lexer* lexer)
{
    int c = lexer->read(lexer->user);
    if (c > 255)
        Error_14108B3C0(lexer, "Invalid character");
    byte current = lexer->current = c ? byte(c) : 0;
    _ReadWriteBarrier();
    ++lexer->column;
    return current;
}

static FORCEINLINE void Advance(Lexer* lexer)
{
    Next_14108B3F0(lexer);
    ++lexer->column;
}

static FORCEINLINE bool Consume(Lexer* lexer, char c)
{
    if (lexer->current != c)
        return false;
    Advance(lexer);
    return true;
}
}

// @decomp va=0x14108d780 symbol=ReadKeyword_14108D780 status=cleaned name=SQLexer::ReadPreprocessorKeyword subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int ReadKeyword_14108D780(Lexer* lexer)
{
    if (lexer->current == 'i')
    {
        if (ReadFirst(lexer) != 'f')
            goto invalid;
        Advance(lexer);
        return 0x160;
    }
    if (lexer->current == 'e')
    {
        Advance(lexer);
        if (lexer->current == 'l')
        {
            Advance(lexer);
            if (!Consume(lexer, 's') || !Consume(lexer, 'e'))
                goto invalid;
            if (lexer->current != 'i')
                return 0x162;
            Advance(lexer);
            if (!Consume(lexer, 'f'))
                goto invalid;
            return 0x161;
        }
        if (!Consume(lexer, 'n') || !Consume(lexer, 'd') || !Consume(lexer, 'i') || !Consume(lexer, 'f'))
            goto invalid;
        return 0x163;
    }
    if (lexer->current == 'd')
    {
        Advance(lexer);
        if (!Consume(lexer, 'o') || !Consume(lexer, 'c') || !Consume(lexer, 'u') || !Consume(lexer, 'm') ||
            !Consume(lexer, 'e') || !Consume(lexer, 'n') || !Consume(lexer, 't'))
            goto invalid;
        return 0x164;
    }
    return '#';

invalid:
    Error_14108B3C0(lexer, "unknown preprocessor keyword");
    return 0;
}
