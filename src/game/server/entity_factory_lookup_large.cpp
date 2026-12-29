// Server CEntityFactoryDictionary factory lookup helper.
#include <string.h>

namespace
{
struct FactoryEntry
{
    void* factory;
    const char* name;
};
struct Dictionary
{
    char pad[0x38];
    int count;
    FactoryEntry entries[1];
};
}

// @decomp va=0x140e36bc0 symbol=FindFactory_140E36BC0 status=cleaned name=CEntityFactoryDictionary::FindFactory subsys=server_and_world
extern "C" void* FindFactory_140E36BC0(Dictionary* self, const char* name)
{
    for (int i = 0; i < self->count; ++i)
    {
        if (!strcmp(name, self->entries[i].name))
            return self->entries[i].factory;
    }
    return nullptr;
}
