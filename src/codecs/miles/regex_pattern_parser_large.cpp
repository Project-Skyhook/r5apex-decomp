// Source Engine codecs/miles script regex: parses top-level regex pattern expressions.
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

extern "C" int ParseSequence_14105E650(Pattern*, int);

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

// @decomp va=0x14105e990 symbol=Miles_ParsePattern_14105E990 status=cleaned name=Miles_ParsePattern subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_ParsePattern_14105E990(Pattern* pattern, int allocator)
{
    int first = -1;
    if (*pattern->cursor == '^')
    {
        ++pattern->cursor;
        first = Append(pattern, 0x10b, allocator);
    }
    int sequence = ParseSequence_14105E650(pattern, allocator);
    if (first != -1)
        pattern->atoms[first].next = sequence;
    else
        first = sequence;

    if (*pattern->cursor == '|')
    {
        ++pattern->cursor;
        int branch = Append(pattern, 0x101, allocator);
        pattern->atoms[branch].first = first;
        pattern->atoms[branch].last = Miles_ParsePattern_14105E990(pattern, allocator);
        first = branch;
    }
    return first;
}
