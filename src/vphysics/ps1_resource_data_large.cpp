// Source Engine vphysics: CVTFTexture::vfunc_7 (ResourceData) implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Resource
{
    int size;
    int used;
    void* data;
};
struct Entry
{
    unsigned type;
    unsigned location;
};
template<class T> struct List
{
    T* items;
    byte storage[16];
    int count;
};
struct Texture
{
    byte state[0xa0];
    List<Entry> entries;
    List<Resource> resources;
    List<Resource> freeList;
};
extern "C" Entry* GetResource_1405A28A0(Texture*, unsigned);
}

// @decomp va=0x1405a1d80 symbol=ResourceData_1405A1D80 status=cleaned name=CVTFTexture::vfunc_7 subsys=physics
extern "C" DECOMP_NOINLINE void* ResourceData_1405A1D80(Texture* texture, unsigned type, size_t* size)
{
    Entry* entry = GetResource_1405A28A0(texture, type & 0xffffff);
    if (entry)
    {
        if (!(entry->type & 0x02000000))
        {
            int index = int(entry - texture->entries.items);
            Resource& resource = texture->resources.items[index];
            if (size)
                *size = resource.used;
            return resource.data;
        }
        if (size)
            *size = sizeof(entry->location);
        return &entry->location;
    }
    if (size)
        *size = 0;
    return nullptr;
}
