#include "tier0/platform.h"
#include <stddef.h>

namespace
{
enum Token
{
    StringLiteral = 259, Equal = 264, NotEqual, LessEqual, GreaterEqual,
    LogicalAnd = 270, LogicalOr, NewSlot = 281, AddAssign = 289, SubtractAssign,
    ShiftLeft = 296, ShiftRight, Scope = 299, Increment = 303, Decrement,
    UnsignedShiftRight = 306, VarArgs = 312, MultiplyAssign = 317, DivideAssign,
    ModuloAssign, CloseTag = 321, AssetLiteral = 375
};

struct Lexer
{
    int token;
    byte pad04[12];
    int newLine, previousToken, line, column, nextColumn, previousLine;
    byte pad28[16];
    int (*read)(void*);
    byte pad40[16];
    void* user;
    byte pad58[8];
    byte current;
};
static_assert(offsetof(Lexer, current) == 0x60, "Lexer input byte");

extern "C" int IsAlpha_1411BACE8(int);
extern "C" int IsControl_1411BAD64(int);
extern "C" int IsDigit_1411BADD8(int);
extern "C" void Report_14108B3C0(Lexer*, const char*, ...);
extern "C" void NextChar_14108B3F0(Lexer*);
extern "C" int ReadString_14108C170(Lexer*, int, bool);
extern "C" int ReadNumber_14108CEE0(Lexer*, int);
extern "C" int ReadIdentifier_14108D500(Lexer*);
extern "C" int ReadPreprocessor_14108D780(Lexer*);

static FORCEINLINE void ReadByte(Lexer* lex)
{
    int c = lex->read(lex->user);
    if (c > 255)
        Report_14108B3C0(lex, "Invalid character");
    if (c)
        lex->current = byte(c);
    else
        lex->current = 0;
}

static FORCEINLINE void Skip(Lexer* lex)
{
    ReadByte(lex);
    ++lex->column;
}

static FORCEINLINE void Advance(Lexer* lex)
{
    NextChar_14108B3F0(lex);
    ++lex->column;
}

static FORCEINLINE int Emit(Lexer* lex, int token)
{
    lex->previousToken = lex->token;
    lex->token = token;
    return token;
}

static FORCEINLINE int Compound(Lexer* lex, int token)
{
    Advance(lex);
    return Emit(lex, token);
}
}

// @decomp va=0x14108b7b0 symbol=SQLexer_Lex_14108B7B0 status=cleaned name=SQLexer::Lex subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int SQLexer_Lex_14108B7B0(Lexer* lex)
{
    // Leading whitespace and comments belong to the next token.
    lex->previousLine = lex->line;
    lex->newLine = 0;
    for (;;)
    {
        for (;;)
        {
            switch (lex->current)
            {
            case '\t': case ' ': case '\r':
                Skip(lex);
                continue;
            case '\n':
                ++lex->line;
                lex->newLine = 1;
                Skip(lex);
                lex->nextColumn = 1;
                continue;
            default:
                goto token;
            }
        }

    token:
        lex->column = lex->nextColumn;
        switch (lex->current)
        {
        case '/':
            Advance(lex);
            switch (lex->current)
            {
            case '*':
            {
                Advance(lex);
                bool done = false;
                while (!done)
                {
                    switch (lex->current)
                    {
                    case 0:
                        Report_14108B3C0(lex, "missing \"*/\" in comment");
                        break;
                    case '\n':
                        ++lex->line;
                        Skip(lex);
                        continue;
                    case '*':
                        Skip(lex);
                        if (lex->current == '/')
                            done = true;
                        continue;
                    }
                    Skip(lex);
                }
                Skip(lex);
                continue;
            }
            case '/':
                do
                    Skip(lex);
                while (lex->current != '\n' && lex->current);
                continue;
            case '=': return Compound(lex, DivideAssign);
            case '>': return Compound(lex, CloseTag);
            default: return Emit(lex, '/');
            }
        case '=':
            Advance(lex);
            if (lex->current != '=') return Emit(lex, '=');
            return Compound(lex, Equal);
        case '<':
            Advance(lex);
            if (lex->current == '=') return Compound(lex, LessEqual);
            if (lex->current == '-') return Compound(lex, NewSlot);
            if (lex->current == '<') return Compound(lex, ShiftLeft);
            return Emit(lex, '<');
        case '>':
            Advance(lex);
            if (lex->current == '=') return Compound(lex, GreaterEqual);
            if (lex->current == '>')
            {
                Advance(lex);
                if (lex->current == '>') return Compound(lex, UnsignedShiftRight);
                return Emit(lex, ShiftRight);
            }
            return Emit(lex, '>');
        case '!':
            Advance(lex);
            if (lex->current != '=') return Emit(lex, '!');
            return Compound(lex, NotEqual);
        case '@':
        {
            Advance(lex);
            if (lex->current != '"')
                Report_14108B3C0(lex, "string expected");
            int token = ReadString_14108C170(lex, '"', true);
            if (token != -1)
                return Emit(lex, token);
            Report_14108B3C0(lex, "error parsing the string");
        }
        // Fall through if the error handler returns.
        case '$':
        {
            Advance(lex);
            if (lex->current != '"')
                Report_14108B3C0(lex, "string expected after $");
            int token = ReadString_14108C170(lex, lex->current, false);
            if (token != -1)
            {
                if (token != StringLiteral)
                    Report_14108B3C0(lex, "string literal expected after $");
                return Emit(lex, AssetLiteral);
            }
            Report_14108B3C0(lex, "error parsing the string");
        }
        // Fall through if the error handler returns.
        case '"': case '\'':
        {
            int token = ReadString_14108C170(lex, lex->current, false);
            if (token != -1)
                return Emit(lex, token);
            Report_14108B3C0(lex, "error parsing the string");
        }
        // Fall through if the error handler returns.
        case '(': case ')': case ',': case ';': case '?':
        case '[': case ']': case '^': case '{': case '}': case '~':
        {
            int token = lex->current;
            Skip(lex);
            return Emit(lex, token);
        }
        case '.':
            Advance(lex);
            if (lex->current >= '0' && lex->current <= '9')
                return Emit(lex, ReadNumber_14108CEE0(lex, '.'));
            if (lex->current != '.')
                return Emit(lex, '.');
            Advance(lex);
            if (lex->current != '.')
                Report_14108B3C0(lex, "invalid token '..'");
            return Compound(lex, VarArgs);
        case '&':
            Advance(lex);
            if (lex->current != '&') return Emit(lex, '&');
            return Compound(lex, LogicalAnd);
        case '|':
            Advance(lex);
            if (lex->current != '|') return Emit(lex, '|');
            return Compound(lex, LogicalOr);
        case ':':
            Advance(lex);
            if (lex->current != ':') return Emit(lex, ':');
            return Compound(lex, Scope);
        case '*':
            Advance(lex);
            if (lex->current == '=') return Compound(lex, MultiplyAssign);
            return Emit(lex, '*');
        case '%':
            Advance(lex);
            if (lex->current == '=') return Compound(lex, ModuloAssign);
            return Emit(lex, '%');
        case '-':
            Advance(lex);
            if (lex->current == '=') return Compound(lex, SubtractAssign);
            if (lex->current == '-') return Compound(lex, Decrement);
            return Emit(lex, '-');
        case '+':
            Advance(lex);
            if (lex->current == '=') return Compound(lex, AddAssign);
            if (lex->current == '+') return Compound(lex, Increment);
            return Emit(lex, '+');
        case '#':
            Advance(lex);
            return Emit(lex, ReadPreprocessor_14108D780(lex));
        case 0:
            return 0;
        default:
            if (IsDigit_1411BADD8(lex->current))
            {
                // Pass the first digit separately from the lookahead byte.
                int first = lex->current;
                ReadByte(lex);
                return Emit(lex, ReadNumber_14108CEE0(lex, first));
            }
            if (IsAlpha_1411BACE8(lex->current) || lex->current == '_')
                return Emit(lex, ReadIdentifier_14108D500(lex));
            int token = lex->current;
            if (IsControl_1411BAD64(token))
                Report_14108B3C0(lex, "unexpected character(control)");
            Skip(lex);
            return Emit(lex, token);
        }
    }
}
