#include "tier1/utlvector.h"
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
template<class T>
FORCEINLINE void Remove(CUtlVector<T>& list, int index)
{
    ptrdiff_t after = list.Count() - index - 1;
    if (after > 0)
        memmove(list.Base() + index, list.Base() + (index + 1), after * sizeof(T));
    --list.m_Size;
}

struct Texture
{
    byte state[0xa0];
    CUtlVector<Entry> entries;
    CUtlVector<Resource> resources;
    CUtlVector<Resource> freeList;
};
extern "C" void UtlVec16_AddMultipleToTail_Net(CUtlVector<Resource>*, int);
}

// @decomp va=0x1405a2b30 symbol=RemoveResource_1405A2B30 status=cleaned name=RemoveResource subsys=physics
extern "C" DECOMP_NOINLINE bool RemoveResource_1405A2B30(Texture* texture, unsigned type)
{
    for (int i = 0; i < texture->entries.Count(); ++i)
    {
        if ((texture->entries[i].type & 0xffffff) == type)
        {
            Remove(texture->entries, i);
            Resource& resource = texture->resources[i];
            if (resource.data)
            {
                int index = texture->freeList.Count();
                UtlVec16_AddMultipleToTail_Net(&texture->freeList, 1);
                texture->freeList[index] = resource;
                texture->freeList[index].used = 0;
            }
            Remove(texture->resources, i);
            return true;
        }
    }
    return false;
}
