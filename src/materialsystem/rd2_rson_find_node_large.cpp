// Source Engine materialsystem: FindNode implementation.
#include "tier0/platform.h"

namespace
{
struct Node;
struct Value
{
    unsigned type;
    unsigned count;
    union
    {
        const byte* bytes;
        Node* node;
        Node** nodes;
        Value* values;
    };
};

struct Node
{
    const char* name;
    Value value;
    Node* next;
};
}
extern "C" bool FindNode_140444B50(const void*, const Node*, const unsigned*&);
extern "C" bool FindValue_140444CC0(const void*, const Value*, const unsigned*&);

static FORCEINLINE bool Search(const void* address, const Value* value, const unsigned*& location)
{
    if (address == &value->bytes)
        return true;
    if (!(value->type & 0x1000))
    {
        if (value->type == 8)
            return FindNode_140444B50(address, value->node, location);
        ++location;
        return false;
    }
    if (value->type == 0x1004)
    {
        for (size_t i = 0; i < value->count; ++i)
        {
            const Value* item = &value->values[i];
            if (address == item || FindValue_140444CC0(address, item, location))
                return true;
        }
        return false;
    }
    if (value->type == 0x1008)
    {
        for (size_t i = 0; i < value->count; ++i)
        {
            if (FindNode_140444B50(address, value->nodes[i], location))
                return true;
        }
        return false;
    }
    size_t offset = static_cast<const byte*>(address) - value->bytes;
    if (offset < value->count)
    {
        location += static_cast<unsigned>(offset);
        return true;
    }
    location += value->count;
    return false;
}

// @decomp va=0x140444b50 symbol=FindNode_140444B50 status=cleaned name=FindNode subsys=rendering
extern "C" DECOMP_NOINLINE bool FindNode_140444B50(const void* address, const Node* node, const unsigned*& location)
{
    for (; node; node = node->next)
    {
        if (address == node || address == node->name)
            return true;
        ++location;
        if (address == &node->value || Search(address, &node->value, location))
            return true;
    }
    return false;
}
