#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <new>

#include "tier0/memalloc.h"

namespace
{
struct PairHash {
    void* vtbl;
    void* pHash;
};

struct PairKey {
    u64 a;
    u64 b;
};

extern "C" {
    extern const u32 g_crc32_141315020[256];
    void* PairHash_Find_140588860(void* h, PairKey* key);
    void PairHash_Add_14058A570(void* h, PairKey* key, s32 hash);
    void DeleteSized_14117FCF0(void* p, size_t sz);
}

}

// @decomp va=0x140588a40 size=355 status=cleaned symbol=PairHash_Insert_140588A40 name=PairHash_Insert subsys=physics
extern "C" DECOMP_NOINLINE void PairHash_Insert_140588A40(PairHash* self, u64 a, u64 b) {
    IMemAlloc* pAlloc = MemAlloc_Get();
    PairKey* key = ::new (pAlloc->AllocImpl(sizeof(PairKey))) PairKey;
    if (b > a) {
        key->a = a;
        key->b = b;
    } else {
        key->a = b;
        key->b = a;
    }
    if (PairHash_Find_140588860(self->pHash, key)) {
        DeleteSized_14117FCF0(key, sizeof(PairKey));
        return;
    }
    // The hash uses the lower member of the ordered pair. Lookup compares both members.
    const u8* bytes = reinterpret_cast<const u8*>(key);
    u32 crc = 0xffffffffu;
    for (int i = 0; i < 8; ++i) {
        crc = g_crc32_141315020[(crc ^ bytes[i]) & 0xffu] ^ (crc >> 8);
    }
    self = PointerOps::ThroughCarry(self);
    PairHash_Add_14058A570(self->pHash, key, static_cast<s32>(crc | 0x80000000u));
}
