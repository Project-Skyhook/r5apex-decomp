// Network: binds a send/recv property tree to an object instance.
#include "tier0/platform.h"

namespace
{
struct Table;
struct Property
{
    byte reserved[0x68];
    byte *(*proxy)(Property *, byte *, byte *, int *, int);
    Table *child;
    u32 offset : 20;
};
struct Table
{
    byte header[16];
    Property *properties[148];
    int count;
    byte reserved[0x44];
    int index;
};
struct Binding
{
    bool active;
    byte *object;
    int id;
    Table *table;
};
}

// @decomp va=0x140339490 symbol=BindPropertyTree_140339490 status=cleaned name=BindPropertyTree subsys=network
extern "C" DECOMP_NOINLINE void BindPropertyTree_140339490(Binding *bindings, int client, Table *table, byte *object, int id)
{
    int index = table->index;
    bindings[index].object = object;
    bindings[index].table = table;
    bindings[index].active = true;
    bindings[index].id = id;
    for (int i = 0; i < table->count; ++i)
    {
        Property *prop = table->properties[i];
        Table *child = prop->child;
        byte *value = nullptr;
        int childId = id;
        if (object)
        {
            auto proxy = prop->proxy;
            value = proxy(prop, object, object + prop->offset, &childId, client);
        }
        BindPropertyTree_140339490(bindings, client, child, value, childId);
    }
}
