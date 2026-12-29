// Source Engine codecs/miles script compiler: threads AST expressions for codegen.
#include <new>
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    void* arena;
    u8 reserved[16];
    u8 lexer[0x230];
    int allocator;
    int* modes;
    unsigned count, capacity;
    u8 pad[0x128];
    struct VM { u8 reserved[0x60]; u8* shared; }* vm;
};
struct Node
{
    int kind;
    u8 reserved[12];
    void* type;
    u8 data[16];
    int mode;
    Node* first;
    Node* second;
};
extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" int NextToken_14108B7B0(void*);
extern "C" int* Resize_14108D990(int*, unsigned, unsigned, int);
extern "C" Node* Parse_141071920(Parser*);
extern "C" const char ExpectedCall_1415B7FF0[], NestedThread_1415B7FB8[];
extern "C" __declspec(noreturn) void Error_141068FB0(Parser*, const char*, ...);
}

// @decomp va=0x141077be0 symbol=Miles_ThreadExpression_141077BE0 status=cleaned name=SQCompiler::ThreadExpr_Internal subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ThreadExpression_141077BE0(Parser* parser, int mode, Node* argument)
{
    Node* thread = NewNode_141087610(parser->arena, 12, 2);
    thread->mode = mode;
    if (mode != 4)
        parser->token = NextToken_14108B7B0(parser->lexer);

    if (parser->capacity <= parser->count)
    {
        unsigned doubled = parser->count * 2;
        unsigned size = doubled ? doubled : 4;
        parser->modes = Resize_14108D990(parser->modes, parser->capacity * 4, size * 4, parser->allocator);
        parser->capacity = size;
    }
    new (&parser->modes[parser->count++]) int(0);
    parser->modes[parser->count - 1] = mode;
    Node* call = Parse_141071920(parser);
    --parser->count;

    if (call->kind != 24)
        Error_141068FB0(parser, ExpectedCall_1415B7FF0);
    if (call->first->kind == 12)
        Error_141068FB0(parser, NestedThread_1415B7FB8);

    thread->first = call->first;
    thread->second = argument;
    call->first = thread;
    call->type = *reinterpret_cast<u8**>(parser->vm->shared + 0x4208) + 0xdf0;
    return call;
}
