// Source Engine codecs/miles: Regex_AppendAtom implementation.
#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Atom
{
    int kind;
    int first;
    int last;
    int next;
};
struct Pattern
{
    u8 reserved[0x20];
    Atom* atoms;
    int capacity;
    int count;
    int captureCount;
};
extern "C" Atom* Grow_14108D990(Atom*, u32, u32, int);
}

// @decomp va=0x14105dfd0 symbol=Append_14105DFD0 status=cleaned name=Regex_AppendAtom subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Append_14105DFD0(Pattern* pattern, int kind, int context)
{
    Atom atom;
    atom.kind = kind;
    std::memset(reinterpret_cast<u8*>(&atom) + sizeof(atom.kind), 0xff, sizeof(Atom) - sizeof(atom.kind));
    if (kind == 0x102)
        atom.last = pattern->captureCount++;

    if (pattern->capacity < pattern->count + 1)
    {
        const int capacity = pattern->capacity;
        pattern->capacity = 2 * capacity;
        pattern->atoms = Grow_14108D990(pattern->atoms, capacity * sizeof(Atom), pattern->capacity * sizeof(Atom), context);
    }

    pattern->atoms[pattern->count] = atom;
    return pattern->count++;
}
