// Engine memory-allocated string duplication helper.
#include <stddef.h>
#include <string.h>

struct IMemAlloc {
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;
};

extern "C" {
    extern IMemAlloc* g_pMemAlloc; // 0x14d40b538
    IMemAlloc* __cdecl CreateGlobalMemAlloc(); // 0x140462930
}

static __forceinline IMemAlloc* EnsureMemAlloc() {
    IMemAlloc* p = g_pMemAlloc;
    if (!p) {
        p = CreateGlobalMemAlloc();
        g_pMemAlloc = p;
    }
    return p;
}

extern "C" {

// @decomp va=0x1404614d0 size=123 status=cleaned symbol=sub_1404614d0
char* __fastcall sub_1404614d0(const char* src) {
    size_t len = strlen(src) + 1;
    char* dst = static_cast<char*>(EnsureMemAlloc()->Alloc(len));
    if (dst)
        memcpy(dst, src, len);
    return dst;
}

} // extern "C"
