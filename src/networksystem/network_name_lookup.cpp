#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Entry { u32 key, data; };
extern "C" u64 AlignedHash_14046CD60(const char*);
extern "C" u64 UnalignedHash_14046CD70(const char*);
extern "C" Entry* g_Entries_14C05F2A0;
extern "C" int* g_Buckets_14C05F2A8;
extern "C" u32 g_Mask_14C05F2C0;
}

// @decomp va=0x1402fbe80 symbol=Network_HasName status=cleaned subsys=network
extern "C" DECOMP_NOINLINE bool Network_HasName(const char* name)
{
    if (!*name)
        return false;
    auto hash = (uintptr_t(name) & 3) ? UnalignedHash_14046CD70 : AlignedHash_14046CD60;
    u64 value = hash(name);
    auto* entries = g_Entries_14C05F2A0;
    u32 key = u32(value >> 32) ^ u32(value);
    u32 index = key;
    _ReadWriteBarrier();
    for (;; ++index)
    {
        index &= g_Mask_14C05F2C0;
        int slot = g_Buckets_14C05F2A8[index];
        _ReadWriteBarrier();
        if (slot >= 0)
        {
            if (entries[slot].key == key)
                return true;
        }
        else if (slot == -1)
            return false;
    }
}
