// vphysics / ivp: IVP_Hash index calculation and element insertion.
#include "tier0/platform.h"
#include <cstring>

namespace IVPHashW3K {

struct IMemAlloc {
    void** vtbl;
};

struct IVP_HashEntry {
    IVP_HashEntry* next;  // 0x00
    void* elem;           // 0x08
    u8 key[1];            // 0x10
};

struct IVP_Hash {
    s32 size_key;         // 0x00
    s32 size_hash;        // 0x04
    void* not_found;      // 0x08
    IVP_HashEntry** elems;// 0x10
};

extern "C" {
IMemAlloc* __fastcall CreateGlobalMemAlloc_140462930_w3kivp2();
extern u32 g_crc32_table_141315020_w3kivp2[256];
extern IMemAlloc* g_pMemAlloc_14d40b538_w3kivp2;
}

} // namespace IVPHashW3K

using namespace IVPHashW3K;

// @decomp va=0x140589870 size=96 status=cleaned symbol=IVP_Hash_calc_index_w3k
extern "C" DECOMP_NOINLINE u32 IVP_Hash_calc_index_w3k(IVP_Hash* self, const u8* key) {
    u32 c = 0xFFFFFFFFu;
    for (s32 i = self->size_key - 1; i >= 0; --i) {
        u32 b = *key++;
        c = g_crc32_table_141315020_w3kivp2[(b ^ c) & 0xFF] ^ (c >> 8);
    }
    return c % static_cast<u32>(self->size_hash);
}

// @decomp va=0x140589aa0 size=160 status=cleaned symbol=IVP_Hash_add_elem_w3k
extern "C" DECOMP_NOINLINE void IVP_Hash_add_elem_w3k(IVP_Hash* self, const u8* key, void* elem) {
    s32 idx = static_cast<s32>(IVP_Hash_calc_index_w3k(self, key));
    u32 allocSize = static_cast<u32>(self->size_key + 0x18);
    IMemAlloc* a = g_pMemAlloc_14d40b538_w3kivp2;
    if (!a) {
        a = CreateGlobalMemAlloc_140462930_w3kivp2();
        g_pMemAlloc_14d40b538_w3kivp2 = a;
    }
    IVP_HashEntry* entry = static_cast<IVP_HashEntry*>(
        reinterpret_cast<void*(__fastcall*)(IMemAlloc*, u64)>(a->vtbl[1])(a, allocSize));
    memcpy(entry->key, key, static_cast<size_t>(self->size_key));
    entry->next = self->elems[idx];
    self->elems[idx] = entry;
    entry->elem = elem;
}
