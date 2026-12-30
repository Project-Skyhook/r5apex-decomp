#include "tier0/platform.h"
#include "tier1/utlvector.h"

namespace
{
struct Item { u64 key; void* value; };
using Bucket = CUtlVector<Item>;
struct Registry { void* methods; Bucket* buckets; };
extern "C" u32 Find_1408EB4D0(Bucket**, const Item&);
extern "C" void Delete_14117FCF0(void*, size_t);

template<size_t Size>
static FORCEINLINE void Remove(Registry* self, u64 key)
{
    Item search = {key, nullptr};
    u32 index = Find_1408EB4D0(&self->buckets, search);
    if (index == 0xffffffff)
        return;
    size_t bucket = index >> 16;
    Delete_14117FCF0(self->buckets[bucket][index & 0xffffu].value, Size);
    Bucket& list = self->buckets[bucket];
    int pos = static_cast<u16>(index);
    if (pos < list.m_Size && list.m_Size > 0)
    {
        if (pos != list.m_Size - 1)
            list[pos] = list[list.m_Size - 1];
        --list.m_Size;
    }
}
}

// @decomp va=0x1408eac20 symbol=RemoveEntry_1408EAC20 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" void RemoveEntry_1408EAC20(Registry* self, u64 key)
{
    Remove<0xf4>(self, key);
}

// @decomp va=0x1408eaeb0 symbol=RemoveEntry_1408EAEB0 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" void RemoveEntry_1408EAEB0(Registry* self, u64 key)
{
    Remove<0x18>(self, key);
}

// @decomp va=0x1408eb0f0 symbol=RemoveEntry_1408EB0F0 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" void RemoveEntry_1408EB0F0(Registry* self, u64 key)
{
    Remove<0x20>(self, key);
}
