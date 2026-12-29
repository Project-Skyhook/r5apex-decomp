// Source Engine materialsystem: FreeValue implementation.
#include "tier0/platform.h"

#include <intrin.h>

namespace
{
struct Allocator
{
    void* (*alloc)(Allocator*, size_t);
    void (*free)(Allocator*, void*);
};

struct StringHeader
{
    Allocator* allocator;
    long refs;
    int size;
};
struct Node;
struct Value
{
    unsigned type, count;
    union
    {
        void* data;
        char* string;
        char** strings;
        Value* values;
        Node* node;
        Node** nodes;
    };
};

static FORCEINLINE void Release(char* string)
{
    if (!string)
        return;
    StringHeader* header = reinterpret_cast<StringHeader*>(string) - 1;
    if (_InterlockedExchangeAdd(&header->refs, -1) == 1)
        header->allocator->free(header->allocator, header);
}
}
extern "C" void FreeNodes_1404447E0(Node*&, Allocator*);

// @decomp va=0x140444890 symbol=FreeValue_140444890 status=cleaned name=FreeValue subsys=rendering
extern "C" DECOMP_NOINLINE void FreeValue_140444890(Value* value, Allocator* allocator)
{
    if (value->type & 0x1000)
    {
        if (value->type == 0x1004)
        {
            for (size_t i = value->count; i; )
                FreeValue_140444890(&value->values[--i], allocator);
        }
        else if (value->type == 0x1008)
        {
            for (size_t i = value->count; i; )
                FreeNodes_1404447E0(value->nodes[--i], allocator);
        }
        else if (value->type == 0x1002)
        {
            for (size_t i = value->count; i; )
                Release(value->strings[--i]);
        }
        if (value->data)
            allocator->free(allocator, value->data);
        value->count = 0;
        value->data = nullptr;
    }
    else if (value->type == 8)
        FreeNodes_1404447E0(value->node, allocator);
    else if (value->type == 2 && value->string)
    {
        Release(value->string);
        value->string = nullptr;
    }
}
