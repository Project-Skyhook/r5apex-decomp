// @decomp-remove-flags /EHs-c- /D_HAS_EXCEPTIONS=0 /fp:fast
// @decomp-flags /EHsc /fp:precise
// Network system memory destructor helper.
#include <stddef.h>

typedef unsigned long long u64;
typedef long long s64;

struct IMemAlloc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;
};

extern "C" {
    extern IMemAlloc* g_pMemAlloc;             // 0x14d40b538
    IMemAlloc* __cdecl CreateGlobalMemAlloc(); // 0x140462930
}

struct UtlMem {
    void* m_ptr; // 0x00
    u64 m_cap;   // 0x08
    s64 m_grow;  // 0x10

    __forceinline void Purge() {
        if (m_grow >= 0) {
            if (m_ptr) {
                if (!g_pMemAlloc)
                    g_pMemAlloc = CreateGlobalMemAlloc();
                g_pMemAlloc->Free(m_ptr);
                m_ptr = nullptr;
            }
            m_cap = 0;
        }
    }

    __forceinline ~UtlMem() {
        Purge();
    }
};

extern "C" {

// @decomp va=0x140345740 size=93 status=cleaned symbol=sub_140345740
void __fastcall sub_140345740(UtlMem* self) noexcept {
    self->~UtlMem();
}

} // extern "C"
