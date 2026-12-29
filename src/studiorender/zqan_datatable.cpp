// Animation: resolves a datatable asset key under the datatable/ prefix.
#include "decomp_types.h"

extern "C" void* FindAlignedAssetKey_14046CD60(const char*);
extern "C" void* FindUnalignedAssetKey_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);

static DECOMP_FORCEINLINE bool HasTablePrefix(const char* a)
{
    const char* b = "datatable/";
    const uintptr_t offset = reinterpret_cast<uintptr_t>(a) - reinterpret_cast<uintptr_t>(b);
    size_t remaining = 10;
    while (remaining--)
    {
        int x = *reinterpret_cast<const char*>(offset + reinterpret_cast<uintptr_t>(b));
        int y = *b++;
        if (x != y)
        {
            if (unsigned(x - 'a') <= 25)
                x -= 32;
            if (unsigned(y - 'a') <= 25)
                y -= 32;
            if (x != y)
                return false;
        }
        if (!x)
            break;
    }
    return true;
}

// @decomp va=0x1407f1ee0 symbol=FindDataTable_1407F1EE0 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE void* FindDataTable_1407F1EE0(const char* name)
{
    if (HasTablePrefix(name))
    {
        auto findKey = (reinterpret_cast<uintptr_t>(name) & 3) ? FindUnalignedAssetKey_14046CD70 : FindAlignedAssetKey_14046CD60;
        if (void* key = findKey(name))
        {
            if (void* table = Pak_HashTableLookup(key))
                return table;
        }
    }
    return nullptr;
}
