// Squirrel VM: lexes numeric literals in SQLexer::ReadNumber.
// @decomp-flags /fp:precise
#include <intrin.h>
#include <new>
#include <stddef.h>
#include "tier0/platform.h"
#include <float.h>
#include <limits.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct Allocator;
struct Methods
{
    void* reserved[3];
    char* (*resize)(Allocator*, char*, size_t);
};
struct Allocator { Methods* methods; };
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" u64 g_Bytes_14D4F3900[];
extern "C" u64 g_Total_14D4F38F8;
extern "C" char* Resize_14108D990(char*, u32, u32, int);

struct Lexer;
extern "C" int ParseHex_14108CC80(Lexer*, const char*);
extern "C" int ParseOctal_14108CDC0(Lexer*, const char*);
extern "C" void Error_14108B3C0(Lexer*, const char*, ...);
extern "C" void Next_14108B3F0(Lexer*);

struct Lexer
{
    byte pad[0x1c];
    int column;
    byte reserved[0x10];
    int integerValue;
    float floatValue;
    int (*read)(void*);
    byte source[0x10];
    void* user;
    byte state[8];
    byte current;
    byte padding[15];
    int context;
    char* data;
    unsigned count, capacity;

    FORCEINLINE byte advanceSign(byte& result)
    {
        int c = read(user);
        if (c > 255)
            Error_14108B3C0(this, "Invalid character");
        byte next = c ? byte(c) : 0;
        current = next;
        result = byte(_mm_cvtsi128_si64(_mm_cvtsi64_si128(next)));
        _ReadWriteBarrier();
        ++column;
        return byte(next);
    }

    FORCEINLINE byte advanceHex()
    {
        int c = read(user);
        if (c > 255)
            Error_14108B3C0(this, "Invalid character");
        byte result = c ? byte(c) : 0;
        reinterpret_cast<byte*>(this)[offsetof(Lexer, current)] = result;
        ++column;
        return result;
    }

    FORCEINLINE byte advance()
    {
        int c = read(user);
        if (c > 255)
            Error_14108B3C0(this, "Invalid character");
        byte result = current = c ? byte(c) : 0;
        _ReadWriteBarrier();
        ++column;
        return result;
    }

    template<bool InlineResize = false>
    FORCEINLINE void append(char ch)
    {
        if (capacity <= count)
        {
            unsigned size = count * 2;
            size = size ? size : 4;

            if (InlineResize)
            {
                size_t bytes = size;
                char* ptr = data;
                unsigned old = capacity;
                g_Bytes_14D4F3900[context] += size_t(size) - old;
                g_Total_14D4F38F8 += size_t(size) - old;
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateAllocator_140462930();
                data = g_Allocator_14D40B538->methods->resize(g_Allocator_14D40B538, ptr, bytes);
            }
            else
                data = Resize_14108D990(data, capacity, size, context);
            capacity = size;
        }
        ::new (&data[count++]) char(ch);
    }

    FORCEINLINE bool isOctal(int& n)
    {
        n = current;
        return n >= '0' && byte(n) <= '7';
    }

    FORCEINLINE int parseDecimal()
    {
        unsigned value = 0;
        const char* text = data;
        const char* p = text;
        while (*p)
        {
            value = value * 10 + *p - '0';
            ++p;
        }
        auto length = p - text;
        if (length >= 10 && (length > 10 || strcmp(text, "2147483647") > 0))
            Error_14108B3C0(this, "Integer %s is out of range [%i to %i]", text, INT_MIN, INT_MAX);
        return value;
    }
};
enum Format { Decimal = 1, Float, Hex, Scientific, Octal };
}

// @decomp va=0x14108cee0 symbol=ReadNumber_14108CEE0 status=cleaned name=SQLexer::ReadNumber subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int ReadNumber_14108CEE0(Lexer* lexer, int first)
{
    Format format;
    lexer->count = 0;
    if (first == '0' && lexer->current != '.')
    {
        if (toupper(lexer->current) == 'X')
        {
            Next_14108B3F0(lexer);
            ++lexer->column;
            format = Hex;
            while (isxdigit(static_cast<volatile Lexer*>(lexer)->current))
            {
                lexer->append(lexer->current);
                lexer->advanceHex();
            }
        }
        else
        {
            format = Octal;
            int digit;
            while (lexer->isOctal(digit))
            {
                lexer->append(char(digit));
                lexer->advance();
            }
            if (isdigit(digit))
                Error_14108B3C0(lexer, "invalid octal number");
        }
    }
    else
    {
        format = first == '.' ? Float : Decimal;
        lexer->append(char(first));
        for (;;)
        {
            if (!isdigit(lexer->current))
            {
                if (lexer->current == '.')
                {
                    if (format == Float)
                        Error_14108B3C0(lexer, "more than one decimal point in float");
                    format = Float;
                }
                else if (lexer->current == 'e' || byte(_mm_cvtsi128_si32(_mm_cvtsi32_si128(lexer->current))) == 'E')
                {
                    if (format != Float)
                        Error_14108B3C0(lexer, "invalid numeric format");
                    format = Scientific;
                    lexer->append(lexer->current);
                    byte sign;
                    byte raw = lexer->advanceSign(sign);
                    if (raw == '+' || byte(_mm_cvtsi128_si32(_mm_cvtsi32_si128(raw))) == '-')
                    {
                        lexer->append(sign);
                        lexer->advanceSign(sign);
                    }
                    if (!isdigit(byte(sign)))
                        Error_14108B3C0(lexer, "exponent expected");
                }
                else
                    break;
            }
            lexer->append<true>(lexer->current);
            lexer->advance();
        }
    }
    lexer->append(0);
    switch (format)
    {
    case Decimal:
        lexer->integerValue = lexer->parseDecimal();
        return 0x104;
    case Float:
    case Scientific:
    {
        char* end;
        double value = strtod(lexer->data, &end);
        if (-FLT_MAX > value || value > FLT_MAX)
            Error_14108B3C0(lexer, "Float value %g is out of range [%g, %g]", value, -FLT_MAX, FLT_MAX);
        lexer->floatValue = float(value);
        return 0x105;
    }
    case Hex:
        lexer->integerValue = ParseHex_14108CC80(lexer, lexer->data);
        return 0x104;
    case Octal:
        lexer->integerValue = ParseOctal_14108CDC0(lexer, lexer->data);
        return 0x104;
    }
    return 0;
}
