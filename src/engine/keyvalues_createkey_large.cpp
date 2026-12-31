// Source Engine: Creates and attaches a named child KeyValues node.
#include "tier1/keyvalues_node.h"
#include "tier0/platform.h"

using namespace KeyValueTree;

// @decomp va=0x140474790 symbol=CreateKey_140474790 status=cleaned name=CreateKey subsys=engine_core
extern "C" DECOMP_NOINLINE Key* CreateKey_140474790(Key* key, const char* name)
{
    Key* node = NewKey(name);
    node->options = key->options != 0;
    if (!key->child)
        key->child = node;
    else
    {
        Key* last = key->child;
        while (Key::Next(last))
            last = Key::Next(last);
        last->peer = node;
    }
    return node;
}
