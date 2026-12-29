// Source Engine: Recursively binds child property tables onto an object instance.
#include "tier0/platform.h"

namespace
{
struct PropertyTable;
struct Property
{
    int type;
    int offset;
    byte reserved[0x18];
    PropertyTable* table;
    byte pad[0x28];
    void (*proxy)(Property*, byte**, byte*, int);
};

struct PropertyTable
{
    int index;
    byte reserved[0x14];
    Property* children[148];
    int childCount;
};

struct PropertyBinding
{
    bool active;
    byte* address;
    PropertyTable* table;
};
}

// @decomp va=0x140214170 symbol=BindChildTables_140214170 status=cleaned name=BindChildTables subsys=engine_core
extern "C" DECOMP_NOINLINE void BindChildTables_140214170(PropertyBinding* bindings, int object, PropertyTable* table, byte* base)
{
    int index = table->index;
    bindings[index].address = base;
    bindings[index].table = table;
    bindings[index].active = true;
    for (int i = 0; i < table->childCount; ++i)
    {
        Property* property = table->children[i];
        PropertyTable* child = property->table;
        byte* address = nullptr;
        if (base)
        {
            byte* value = nullptr;
            property->proxy(property, &value, base + property->offset, object);
            address = value;
        }
        BindChildTables_140214170(bindings, object, child, address);
    }
}
