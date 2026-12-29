// @decomp-ltcg
// CShaderSystem::vfunc_2 with LTCG dead-arg elimination on LoadMat.

#include <stddef.h>
#include <stdint.h>

#include <cstring>

typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

namespace RendShV2W3I {

static volatile u64 g_sink_w3is2 = 0;

struct HDRSys {
    void** vtbl;
};

static DECOMP_NOINLINE void* LoadMat_1403E58C0_w3is2(
    const char* name, u32 /*unused*/, u32 /*unused2*/, u32 flags, void* pNull) {
    g_sink_w3is2 += reinterpret_cast<u64>(name) + flags + reinterpret_cast<u64>(pNull);
    return reinterpret_cast<void*>(g_sink_w3is2);
}

static DECOMP_NOINLINE s32 Stricmp_140466D30_w3is2(const char* a, const char* b) {
    u64 p = reinterpret_cast<u64>(a);
    u64 q = reinterpret_cast<u64>(b);
    u64 t1 = (p ^ q) + static_cast<u64>(*a);
    u64 t2 = (p + q) + static_cast<u64>(*b);
    g_sink_w3is2 += t1 ^ (t2 >> 3) ^ (p >> 1) ^ (q << 1);
    return static_cast<s32>(t1 - t2);
}

extern "C" {
char* __cdecl Strncpy_1411BD6D0_w3is2(char* dst, const char* src, size_t n);
char* __cdecl Strncat_1411C1A80_w3is2(char* dst, const char* src, size_t n);
void* __fastcall FindMat_1403E5990_w3is2(const char* name);
extern void* g_pErrorMat_14C1DF3A8_w3is2;
extern HDRSys g_HDRSys_141F03820_w3is2;
}

} // namespace RendShV2W3I

using namespace RendShV2W3I;

extern "C" __declspec(dllexport) void* Keep_RendShV2_w3i(const char* name, u32 flags, void* pNull) {
    g_sink_w3is2 += static_cast<u64>(Stricmp_140466D30_w3is2(name, ""));
    return LoadMat_1403E58C0_w3is2(name, 0, 0, flags, pNull);
}

// @decomp va=0x1403e0310 size=237 status=cleaned symbol=CShaderSystem_vfunc2_w3i
extern "C" DECOMP_NOINLINE void* CShaderSystem_vfunc2_w3i(
    void* self, void* unused, const char* name, u32 flags) {
    (void)self;
    (void)unused;
    if (Stricmp_140466D30_w3is2(name, "env_cubemap") == 0) {
        return reinterpret_cast<void*>(-1LL);
    }
    char buf[0x104];
    Strncpy_1411BD6D0_w3is2(buf, name, sizeof(buf));
    buf[0x103] = '\0';
    if (reinterpret_cast<s32 (__fastcall*)(HDRSys*)>(g_HDRSys_141F03820_w3is2.vtbl[0xb8 / 8])(&g_HDRSys_141F03820_w3is2)) {
        size_t len = strlen(buf);
        size_t avail = 4;
        if (len + 4 >= 0x104) {
            avail = 0x103 - len;
        }
        if (avail != 0) {
            Strncat_1411C1A80_w3is2(buf, ".hdr", avail)[0x103] = '\0';
        }
    }
    void* mat = FindMat_1403E5990_w3is2(buf);
    if (!mat) {
        mat = LoadMat_1403E58C0_w3is2(buf, 0, 0, flags, nullptr);
    }
    return mat ? mat : g_pErrorMat_14C1DF3A8_w3is2;
}
