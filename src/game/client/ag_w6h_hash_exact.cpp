// Client entity open-addressing hash table lookup helpers (wave 6H).
#include "tier0/platform.h"

namespace
{
struct HashSlot
{
    u64 key;
    u64 pad08;
    void* val;
    u64 pad18;
};
static_assert(sizeof(HashSlot) == 0x20, "HashSlot size");

extern "C" {
    extern u8 g_HashBase_867[];
    extern const char g_szEmpty_867[];
    void sub_1409ef160(void* obj, u32 key, u32 size, u64* out);
}

template <class T>
static __forceinline T& FieldRef(void* p, size_t off)
{
    return *reinterpret_cast<T*>(static_cast<u8*>(p) + off);
}

static __forceinline void* FindHashEntry(u64 key)
{
    HashSlot* table = reinterpret_cast<HashSlot*>(g_HashBase_867 + 0x1000);
    u32 idx = static_cast<u32>(key) & 0x3FFFFu;
    for (;;)
    {
        u64 k = table[idx].key;
        if (k == key)
            return table[idx].val;
        if (k == 0)
            return nullptr;
        idx = (idx + 1u) & 0x3FFFFu;
    }
}
} // namespace

// @decomp va=0x140867cb0 size=134 status=cleaned symbol=HashLookup867_867cb0
extern "C" DECOMP_NOINLINE const char** HashLookup867_867cb0(u8* self, const char** out)
{
    u64 key = FieldRef<u64>(self, 0x2130);
    if (!key)
    {
        *out = g_szEmpty_867;
        return out;
    }
    *out = FieldRef<const char*>(FindHashEntry(key), 0x10);
    return out;
}

// @decomp va=0x1408fef80 size=126 status=cleaned symbol=HashLookup8fe_8fef80
extern "C" DECOMP_NOINLINE u64 HashLookup8fe_8fef80(u64 self, u64 key, u32 subKey)
{
    sub_1409ef160(FindHashEntry(key), subKey, 8u, &self);
    return self;
}
