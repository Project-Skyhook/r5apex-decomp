// Source Engine: KeyValues::FindKey child lookup by symbol with optional node creation.

#include "tier1/keyvalues_node.h"
#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"

using namespace KeyValueTree;

extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

// @decomp va=0x1404744e0 symbol=FindKey_1404744E0 status=cleaned name=KeyValues::FindKey subsys=engine_core
extern "C" DECOMP_NOINLINE Key* FindKey_1404744E0(Key* key, const char* name, bool create)
{
    if (!key)
        return nullptr;
    if (!name || !*name)
        return key;

    char part[256];
    const char* slash = FindChar_14119E744(name, '/');
    const char* field = name;
    if (slash)
    {
        // The caller supplies path components shorter than the local buffer.
        size_t length = slash - name;
        Copy_14119E100(part, name, length);
        part[length] = 0;
        field = part;
    }

    int symbol = reinterpret_cast<System*>(g_KeyValues_141F105C0)->Symbol(field, create);
    if (symbol == -1)
        return nullptr;
    Key* last = nullptr;
    Key* node = key->child;
    for (; node; node = node->peer)
    {
        last = node;
        if (node->symbol == symbol)
            break;
    }
    if (!node && key->chain)
        node = FindKey_1404744E0(key->chain, name, false);
    if (!node)
    {
        if (create)
        {
            node = NewKey(field);
            if (last)
                last->peer = node;
            else
                key->child = node;
            node->peer = nullptr;
            key->type = 0;
        }
        else
            return nullptr;
    }

    if (slash)
        return FindKey_1404744E0(node, slash + 1, create);
    return node;
}
