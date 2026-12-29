// @decomp-ltcg
// Engine core memory vector purge helper.
#include <stddef.h>

typedef unsigned char u8;
typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

struct IMemAlloc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

struct UtlMem {
    void* m_ptr; // 0x00
    u64 m_cap;   // 0x08
    s64 m_grow;  // 0x10
};

struct VecElem224 {
    UtlMem m_mem; // 0x00
    u64 m_val18;  // 0x18
    u8 pad20[0x10];
};
static_assert(sizeof(VecElem224) == 0x30, "VecElem224 size");

struct Vec224 {
    VecElem224* m_data; // 0x00
    u8 pad08[0x10];
    s32 m_count;        // 0x18
};

extern "C" {
    extern IMemAlloc* g_pMemAlloc;             // 0x14d40b538
    IMemAlloc* __cdecl CreateGlobalMemAlloc(); // 0x140462930
}

static __forceinline IMemAlloc* EnsureMemAlloc() {
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

extern "C" {

// @decomp va=0x140224e90 size=198 status=cleaned symbol=sub_140224e90
void __fastcall sub_140224e90(Vec224* self) {
    for (s64 i = self->m_count - 1; i >= 0; --i) {
        VecElem224& e = self->m_data[i];
        e.m_val18 = 0;
        if (e.m_mem.m_grow >= 0) {
            if (e.m_mem.m_ptr) {
                EnsureMemAlloc()->Free(e.m_mem.m_ptr);
                e.m_mem.m_ptr = nullptr;
            }
            e.m_mem.m_cap = 0;
        }
    }
    self->m_count = 0;
}

} // extern "C"
