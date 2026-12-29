// Source Engine codecs/miles script regex: character class and character set matching helpers.
#include "tier0/platform.h"


namespace
{
struct Atom { int kind, first, last, next; };
struct Pattern { u8 reserved[0x20]; Atom* atoms; };
extern "C" int IsAlpha_1411BACE8(int);
extern "C" int IsAlnum_1411BAC6C(int);
extern "C" int IsSpace_1411BB02C(int);
extern "C" int IsDigit_1411BADD8(int);
extern "C" int IsHex_1411BB114(int);
extern "C" int IsControl_1411BAD64(int);
extern "C" int IsPunct_1411BAFB8(int);
extern "C" int IsLower_1411BAEC8(int);
extern "C" int IsUpper_1411BB0A0(int);
}

// @decomp va=0x14105eaf0 symbol=Miles_MatchClass_14105EAF0 status=cleaned name=Miles_MatchClass subsys=audio_and_miles
extern "C" int Miles_MatchClass_14105EAF0(int kind, char ch)
{
    switch (kind)
    {
    case 'a': return IsAlpha_1411BACE8(ch) ? 1 : 0;
    case 'A': return IsAlpha_1411BACE8(ch) ? 0 : 1;
    case 'w': return (IsAlnum_1411BAC6C(ch) || ch == '_') ? 1 : 0;
    case 'W': return (IsAlnum_1411BAC6C(ch) || ch == '_') ? 0 : 1;
    case 's': return IsSpace_1411BB02C(ch) ? 1 : 0;
    case 'S': return IsSpace_1411BB02C(ch) ? 0 : 1;
    case 'd': return IsDigit_1411BADD8(ch) ? 1 : 0;
    case 'D': return IsDigit_1411BADD8(ch) ? 0 : 1;
    case 'x': return IsHex_1411BB114(ch) ? 1 : 0;
    case 'X': return IsHex_1411BB114(ch) ? 0 : 1;
    case 'c': return IsControl_1411BAD64(ch) ? 1 : 0;
    case 'C': return IsControl_1411BAD64(ch) ? 0 : 1;
    case 'p': return IsPunct_1411BAFB8(ch) ? 1 : 0;
    case 'P': return IsPunct_1411BAFB8(ch) ? 0 : 1;
    case 'l': return IsLower_1411BAEC8(ch) ? 1 : 0;
    case 'u': return IsUpper_1411BB0A0(ch) ? 1 : 0;
    default: return 0;
    }
}

// @decomp va=0x14105ed40 symbol=Miles_MatchSet_14105ED40 status=cleaned name=Miles_MatchSet subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_MatchSet_14105ED40(Pattern* pattern, Atom* atom, char ch)
{
    do
    {
        switch (atom->kind)
        {
        case 0x106:
            if (Miles_MatchClass_14105EAF0(atom->first, ch))
                return 1;
            break;
        case 0x108:
            if (ch >= atom->first && ch <= atom->last)
                return 1;
            break;
        default:
            if (ch == atom->kind)
                return 1;
        }
        if (atom->next == -1)
            break;
        atom = &pattern->atoms[atom->next];
    } while (atom);
    return 0;
}
