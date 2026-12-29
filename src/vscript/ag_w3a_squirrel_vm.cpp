// Source Engine: Squirrel lexer character advance helper.
#include "tier0/platform.h"

struct SQLexer_W3A
{
    u8 pad00[0x38];
    u32 (*readFunc)(void* userPtr); // +0x38
    u8 pad40[0x10];
    void* userPtr;                  // +0x50
    u8 pad58[0x08];
    u8 curChar;                     // +0x60
};

extern "C" void SQLexer_Error_108b3c0(SQLexer_W3A* lex, const char* msg); // 0x14108b3c0

// Reads the next byte from the Squirrel lexer stream and raises an error on overflow.
// @decomp va=0x14108b3f0 symbol=SQLexer_NextChar status=cleaned name=sub_14108b3f0 subsys=squirrel_vm
extern "C" DECOMP_NOINLINE void SQLexer_NextChar(SQLexer_W3A* lex)
{
    s32 ch = static_cast<s32>(lex->readFunc(lex->userPtr));
    if (ch > 0xff)
        SQLexer_Error_108b3c0(lex, "Invalid character");
    if (ch)
        lex->curChar = static_cast<u8>(ch);
    else
        lex->curChar = 0;
}
