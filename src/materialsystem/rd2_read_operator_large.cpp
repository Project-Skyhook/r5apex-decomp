// Source Engine materialsystem: ReadOperator implementation.
#include "tier0/platform.h"

namespace
{
struct Parser
{
    const char* cursor;
    byte reserved[56];
    unsigned flags;
    byte padding[6];
    bool prefix;
    int nesting[3];
};
struct Token
{
    unsigned kind;
    unsigned length;
    int prefix;
};
struct Operator
{
    byte kind;
    byte first, firstKind;
    byte second, secondKind;
    byte third, thirdKind;
};
extern "C" const Operator g_Operators_14171BB60[];
extern "C" bool Error_140443880(Parser*, Token*, const char*, const char*, ...);
}

// @decomp va=0x140444000 symbol=ReadOperator_140444000 status=cleaned name=ReadOperator subsys=rendering
extern "C" DECOMP_NOINLINE bool ReadOperator_140444000(Parser* parser, Token* token, const char* p)
{
    if (static_cast<unsigned char>(*p) >= 127)
        return Error_140443880(parser, token, p, "Got an unexpected ASCII value");
    int c = *p++;
    int index = c - 33;
    index -= ((index >> 5) & 3) * 26 + (((48 - c) >> 31) & 10);
    const Operator& op = g_Operators_14171BB60[index];
    token->kind = op.kind;
    if (*p)
    {
        if (*p == op.first)
        {
            token->kind = op.firstKind;
            ++p;
            if (token->kind == 10 && p[1] == '.')
            {
                token->kind = 11;
                ++p;
            }
        }
        else if (*p == op.second)
        {
            token->kind = op.secondKind;
            ++p;
        }
        else if (*p == op.third)
        {
            token->kind = op.thirdKind;
            ++p;
            if (*p == '=')
            {
                if (token->kind == 34)
                {
                    token->kind = 57;
                    ++p;
                }
                else if (token->kind == 35)
                {
                    token->kind = 58;
                    ++p;
                }
            }
        }
    }
    token->prefix = parser->prefix || (parser->flags & 256);
    unsigned bracket = token->kind - 14;
    if (bracket < 6)
        parser->nesting[bracket >> 1] += 1 - 2 * (bracket & 1);
    parser->cursor = p;
    parser->prefix = token->kind != 15 && token->kind != 17;
    return true;
}
