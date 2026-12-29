// Source Engine codecs/miles script regex: parses single character atoms and escapes.
#include "tier0/platform.h"


namespace
{
struct Atom { int kind, first, last, next; };
struct Pattern
{
    u8 reserved[0x10];
    const char* cursor;
    u8 pad[8];
    Atom* atoms;
    int capacity, count;
};
extern "C" int Append_14105DFD0(Pattern*, int, int);
extern "C" Atom* Resize_14108D990(Atom*, int, int, int);
extern "C" int Printable_1411BAF3C(int);
extern "C" const char Invalid_1415B5AA8[];
extern "C" __declspec(noreturn) void Error_14105E060(Pattern*, const char*);
}

// @decomp va=0x14105e080 symbol=Miles_ParseCharacter_14105E080 status=cleaned name=Miles_ParseCharacter subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_ParseCharacter_14105E080(Pattern* pattern, int inSet, int allocator)
{
    if (*pattern->cursor == '\\')
    {
        const char* cursor = pattern->cursor;
        pattern->cursor = cursor + 1;
        int ch = *pattern->cursor;
        switch (ch)
        {
        case 'n': pattern->cursor = cursor + 2; return Append_14105DFD0(pattern, '\n', allocator);
        case 't': pattern->cursor = cursor + 2; return Append_14105DFD0(pattern, '\t', allocator);
        case 'r': pattern->cursor = cursor + 2; return Append_14105DFD0(pattern, '\r', allocator);
        case 'f': pattern->cursor = cursor + 2; return Append_14105DFD0(pattern, '\f', allocator);
        case 'v': pattern->cursor = cursor + 2; return Append_14105DFD0(pattern, '\v', allocator);
        case 'a': case 'A': case 'w': case 'W': case 's': case 'S':
        case 'd': case 'D': case 'x': case 'X': case 'c': case 'C':
        case 'p': case 'P': case 'l': case 'u':
        {
            pattern->cursor = cursor + 2;
            Atom atom = {0x106, -1, -1, -1};
            if (pattern->capacity < pattern->count + 1)
            {
                int old = pattern->capacity;
                pattern->capacity *= 2;
                pattern->atoms = Resize_14108D990(pattern->atoms, old * 16, pattern->capacity * 16, allocator);
            }
            pattern->atoms[pattern->count] = atom;
            ++pattern->count;
            int index = pattern->count - 1;
            pattern->atoms[index].first = ch;
            return index;
        }
        case 'b': case 'B':
            if (!inSet)
            {
                int index = Append_14105DFD0(pattern, 0x10c, allocator);
                pattern->atoms[index].first = *pattern->cursor;
                ++pattern->cursor;
                return index;
            }
        default:
            pattern->cursor = cursor + 2;
            return Append_14105DFD0(pattern, ch, allocator);
        }
    }
    if (!Printable_1411BAF3C(*pattern->cursor))
        Error_14105E060(pattern, Invalid_1415B5AA8);
    return Append_14105DFD0(pattern, *pattern->cursor++, allocator);
}
