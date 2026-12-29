#include "tier0/platform.h"
#include <cstring>

namespace
{
struct Token
{
    int type;
    int position;
    int identifier;
    int data;
};
struct TokenStream
{
    u8 reserved[0x20];
    Token* tokens;
    int capacity;
    int count;
    int nextIdentifier;
};
extern "C" Token* Grow_14108D990(Token*, int, int, int);
}

// @decomp va=0x14105dfd0 symbol=Miles_AppendToken_14105DFD0 status=matched name=sub_14105dfd0 subsys=audio_and_miles
extern "C" DECOMP_NOINLINE int Miles_AppendToken_14105DFD0(TokenStream* stream, int type, int context)
{
    Token token;
    token.type = type;
    std::memset(reinterpret_cast<u8*>(&token) + sizeof(token.type), 0xff, sizeof(Token) - sizeof(token.type));
    if (type == 0x102)
        token.identifier = stream->nextIdentifier++;

    if (stream->capacity < stream->count + 1)
    {
        const int capacity = stream->capacity;
        stream->capacity = 2 * capacity;
        stream->tokens = Grow_14108D990(stream->tokens, capacity * sizeof(Token), stream->capacity * sizeof(Token), context);
    }

    stream->tokens[stream->count] = token;
    return stream->count++;
}
