// Physics/client section lookup helper.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct SectionMgr_w3e_ph {
    void** vtbl;
};

extern "C" {
    extern SectionMgr_w3e_ph g_SectionMgr_w3e_ph;
}

static __forceinline s32 StrCaseCmp_w3e_ph(const char* left, const char* right) {
    const u8* a = reinterpret_cast<const u8*>(left);
    const u8* b = reinterpret_cast<const u8*>(right);
    for (;;) {
        s32 x = *a++;
        s32 y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
        x = *a++;
        y = *b++;
        if (x == y) {
            if (!x) return 0;
        } else {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

// @decomp va=0x1405bae30 size=328 status=cleaned symbol=CHLClient_FindSection_w3e
extern "C" DECOMP_NOINLINE s32 CHLClient_FindSection_w3e(void*, s32 start, s32 cat, const char* name, s32 extra) {
    for (s32 i = start; i < reinterpret_cast<s32(*)(SectionMgr_w3e_ph*)>(g_SectionMgr_w3e_ph.vtbl[0x1b8 / 8])(&g_SectionMgr_w3e_ph); ++i) {
        const char* s = reinterpret_cast<const char*(*)(SectionMgr_w3e_ph*, s32, s32, s32)>(g_SectionMgr_w3e_ph.vtbl[0x1a8 / 8])(&g_SectionMgr_w3e_ph, cat, i, extra);
        if (*s == '+' || *s == '-') {
            ++s;
        }
        if (!StrCaseCmp_w3e_ph(s, name)) {
            return i;
        }
    }
    return -1;
}
