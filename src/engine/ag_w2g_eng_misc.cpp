// Engine core dictionary lookup and synchronized pair update helpers.
#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long long u64;

struct DictEntry {
    void* value;     // 0x00
    const char* key; // 0x08
};

struct DictBucket {
    DictEntry* entry; // 0x00
    u16 pad08;        // 0x08
    u16 next;         // 0x0a
    u8 pad0c[4];      // 0x0c
};
static_assert(sizeof(DictBucket) == 16, "DictBucket size");

struct DictTable {
    u8 pad00[0x38];
    DictBucket* m_buckets; // 0x38
    u8 pad40[0x10];
    u16 m_head;            // 0x50
};

struct Pair128 {
    u64 m_a;
    u64 m_b;
};

extern "C" {
    extern volatile Pair128 g_pair_1641e4970;                      // 0x1641e4970
    extern u8 g_cs_1641e49a0[];                                    // 0x1641e49a0
    extern void (__fastcall* EnterCriticalSection_imp)(void* cs);  // 0x1412969c0
    extern void (__fastcall* LeaveCriticalSection_imp)(void* cs);  // 0x1412969b0
}

extern "C" {

// @decomp va=0x140469670 size=109 status=cleaned symbol=sub_140469670
void __fastcall sub_140469670(void* unused, u64 newA, Pair128* expected) {
    u64 nextB = expected->m_b + 1;
    EnterCriticalSection_imp(g_cs_1641e49a0);
    if (g_pair_1641e4970.m_a == expected->m_a && g_pair_1641e4970.m_b == expected->m_b) {
        g_pair_1641e4970.m_a = newA;
        g_pair_1641e4970.m_b = nextB;
    }
    LeaveCriticalSection_imp(g_cs_1641e49a0);
}

// @decomp va=0x1402b1020 size=128 status=cleaned symbol=sub_1402b1020
u16 __fastcall sub_1402b1020(DictTable* self, const char* key) {
    for (u16 idx = self->m_head; idx != 0xffffu; idx = self->m_buckets[idx].next) {
        if (strcmp(self->m_buckets[idx].entry->key, key) == 0)
            return idx;
    }
    return 0xffffu;
}

} // extern "C"
