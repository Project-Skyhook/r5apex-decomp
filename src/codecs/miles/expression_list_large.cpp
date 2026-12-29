// Source Engine vscript (codecs/miles): Miles_ParseList implementation.
#include <new>
#include "tier0/platform.h"


namespace
{
struct Parser
{
    int state, token;
    void* arena;
    u8 reserved[0x10];
    u8 lexer[0x230];
    int allocator;
    u32* scopes;
    u32 count, capacity;
};
extern "C" u32* Resize_14108D990(u32*, u32, u32, int);
struct Node { u8 data[48]; Node* items[1]; };
extern "C" int NextToken_14108B7B0(void*);
extern "C" Node* NewNode_141087610(void*, int, int);
extern "C" const char TooMany_1415B7B98[];
extern "C" __declspec(noreturn) void Error_141068FB0(Parser*, const char*);
}

// @decomp va=0x141070bd0 symbol=Miles_ParseList_141070BD0 status=cleaned name=Miles_ParseList subsys=audio_and_miles
extern "C" DECOMP_NOINLINE Node* Miles_ParseList_141070BD0(Parser* self, Node* (*parse)(Parser*))
{
    if (self->capacity <= self->count)
    {
        u32 capacity = self->count * 2 ? self->count * 2 : 4;
        self->scopes = Resize_14108D990(self->scopes, self->capacity * 4, capacity * 4, self->allocator);
        self->capacity = capacity;
    }
    new (&self->scopes[self->count++]) u32(0);

    Node* expressions[16];
    int count = 0;
    for (;;)
    {
        if (count >= 16)
            Error_141068FB0(self, TooMany_1415B7B98);
        expressions[count++] = parse(self);
        if (self->token != ',')
            break;
        self->token = NextToken_14108B7B0(self->lexer);
    }

    if (count == 1)
        return expressions[0];

    Node* list = NewNode_141087610(self->arena, 0x1a, count);
    for (int i = 0; i < count; ++i)
        list->items[i] = expressions[i];
    --self->count;
    return list;
}
