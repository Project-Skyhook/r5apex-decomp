// @decomp-ltcg
// CTexture name normalization helper with LTCG register preservation.

#include <stddef.h>
#include <stdint.h>
#include <cstring>

typedef unsigned long long u64;
typedef int s32;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

namespace MatTexNormW3I {

static volatile u64 g_sink_w3itn = 0;

static DECOMP_NOINLINE s32 Stricmp_140466D30_w3itn(const char* a, const char* b) {
    u64 p = reinterpret_cast<u64>(a);
    u64 q = reinterpret_cast<u64>(b);
    u64 t1 = (p ^ q) + static_cast<u64>(*a);
    u64 t2 = (p + q) + static_cast<u64>(*b);
    g_sink_w3itn += t1 ^ (t2 >> 3) ^ (p >> 1) ^ (q << 1);
    return static_cast<s32>(t1 - t2);
}

extern "C" {
char* __cdecl Strncpy_1411BD6D0_w3itn(char* dst, const char* src, size_t n);
void __fastcall StripExt_14047D030_w3itn(const char* src, char* dst, s32 maxLen);
void __fastcall StrLower_1411C1878_w3itn(char* s);
}

} // namespace MatTexNormW3I

using namespace MatTexNormW3I;

extern "C" __declspec(dllexport) s32 Keep_MatTexNorm_w3i(const char* a, const char* b) {
    return Stricmp_140466D30_w3itn(a, b);
}

// @decomp va=0x1403d5380 size=159 status=cleaned symbol=CTexture_NormalizeName_w3i
extern "C" DECOMP_NOINLINE char* CTexture_NormalizeName_w3i(const char* name, char* out) {
    size_t total = strlen(name) + 1;
    if (static_cast<s64>(total) > 5 && Stricmp_140466D30_w3itn(name + total - 5, ".hdr") == 0) {
        Strncpy_1411BD6D0_w3itn(out, name, 0x104);
        out[0x103] = '\0';
    } else {
        StripExt_14047D030_w3itn(name, out, 0x104);
    }
    StrLower_1411C1878_w3itn(out);
    for (char* p = out; *p != '\0'; ++p) {
        if (*p == '/' || *p == '\\') {
            *p = '/';
        }
    }
    return out;
}
