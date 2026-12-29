// Network server identity match helper.

#include <string.h>

typedef unsigned short u16;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

extern "C" {
    extern s32 g_strMatchFlag_34ed30_w2fb3n;
    extern u16 g_strMatchPort_34ed30_w2fb3n;
    extern char g_strMatchName_34ed30_w2fb3n[];
}

// @decomp va=0x14034ed30 size=94 status=cleaned symbol=sub_14034ed30
extern "C" DECOMP_NOINLINE bool sub_14034ed30(const char* name, u16 port, const char* extra) {
    if (g_strMatchFlag_34ed30_w2fb3n >= 1 &&
        g_strMatchPort_34ed30_w2fb3n == port &&
        strcmp(g_strMatchName_34ed30_w2fb3n, name) == 0 &&
        strcmp(g_strMatchName_34ed30_w2fb3n + 0x82, extra) == 0) {
        return true;
    }
    return false;
}
