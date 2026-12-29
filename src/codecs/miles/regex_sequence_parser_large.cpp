// Source Engine codecs/miles script regex: parses sequential regex pattern elements.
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

extern "C" Atom* Resize_14108D990(Atom*, int, int, int);


extern "C" int Character_14105E080(Pattern*, int, int);
extern "C" int Set_14105E2C0(Pattern*, int);
extern "C" int Append_14105DFD0(Pattern*, int, int);
extern "C" int Pattern_14105E990(Pattern*, int);
extern "C" int Digit_1411BADD8(int);
extern "C" int Number_14105E5B0(Pattern*);
extern "C" __declspec(noreturn) void Error_14105E060(Pattern*, const char*);
extern "C" const char Expected_1415B5AB8[], NeedCount_1415B5AC8[], InvalidCount_1415B5B48[];

static FORCEINLINE void Expect(Pattern* pattern, char ch)
{
    if (*pattern->cursor != ch)
        Error_14105E060(pattern, Expected_1415B5AB8);
    ++pattern->cursor;
}

static FORCEINLINE int Append(Pattern* pattern, int kind, int allocator)
{
    Atom atom = {kind, -1, -1, -1};
    if (pattern->capacity < pattern->count + 1)
    {
        int old = pattern->capacity;
        pattern->capacity *= 2;
        pattern->atoms = Resize_14108D990(pattern->atoms, old * 16, pattern->capacity * 16, allocator);
    }
    pattern->atoms[pattern->count] = atom;
    return pattern->count++;
}
}

// @decomp va=0x14105e650 symbol=Miles_ParseSequence_14105E650 status=cleaned name=Miles_ParseSequence subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_ParseSequence_14105E650(Pattern* pattern, int allocator)
{
    int node;
    switch (*pattern->cursor)
    {
    case '.':
        ++pattern->cursor;
        node = Append_14105DFD0(pattern, 0x104, allocator);
        break;
    case '(':
        ++pattern->cursor;
        if (*pattern->cursor == '?')
        {
            ++pattern->cursor;
            Expect(pattern, ':');
            node = Append_14105DFD0(pattern, 0x103, allocator);
        }
        else
            node = Append_14105DFD0(pattern, 0x102, allocator);
        pattern->atoms[node].first = Pattern_14105E990(pattern, allocator);
        Expect(pattern, ')');
        break;
    case '[':
        ++pattern->cursor;
        node = Set_14105E2C0(pattern, allocator);
        Expect(pattern, ']');
        break;
    case '$':
        ++pattern->cursor;
        node = Append(pattern, 0x10a, allocator);
        break;
    default:
        node = Character_14105E080(pattern, 0, allocator);
    }

    u16 low, high;
    bool repeat = false;
    switch (*pattern->cursor)
    {
    case '*':
        low = 0;
        high = 0xffff;
        ++pattern->cursor;
        repeat = true;
        break;
    case '+':
        low = 1;
        high = 0xffff;
        ++pattern->cursor;
        repeat = true;
        break;
    case '?':
        low = 0;
        high = 1;
        ++pattern->cursor;
        repeat = true;
        break;
    case '{':
        ++pattern->cursor;
        if (!Digit_1411BADD8(*pattern->cursor))
            Error_14105E060(pattern, NeedCount_1415B5AC8);
        low = Number_14105E5B0(pattern);
        switch (*pattern->cursor)
        {
        case ',':
        {
            ++pattern->cursor;
            high = 0xffff;
            if (Digit_1411BADD8(*pattern->cursor))
                high = Number_14105E5B0(pattern);
            Expect(pattern, '}');
            break;
        }
        case '}':
        {
            high = low;
            ++pattern->cursor;
            break;
        }
        default:
            Error_14105E060(pattern, InvalidCount_1415B5B48);
        }
        repeat = true;
        break;
    }

    if (repeat)
    {
        int range = Append(pattern, 0x100, allocator);
        pattern->atoms[range].first = node;
        pattern->atoms[range].last = (low << 16) | high;
        node = range;
    }
    if (*pattern->cursor != '|' && *pattern->cursor != ')' &&
        *pattern->cursor != '*' && *pattern->cursor != '+' && *pattern->cursor)
        pattern->atoms[node].next = Miles_ParseSequence_14105E650(pattern, allocator);
    return node;
}
