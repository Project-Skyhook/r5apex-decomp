// Split a colon-delimited "key:value" string into two SSO strings.
#include "tier0/platform.h"
#include <cstring>

struct SimpleStr
{
    u8 data[0x20];
};
static_assert(sizeof(SimpleStr) == 0x20, "SimpleStr size");

extern "C" char g_KeyBuf_16A3038F0[256];
extern "C" void SimpleStr_Assign_1401E1300(SimpleStr* dst, const char* src, u64 len);

// @decomp va=0x140b278f0 symbol=SplitColonKV_140B278F0 status=cleaned name=SplitColonKV subsys=particles
extern "C" DECOMP_NOINLINE bool SplitColonKV_140B278F0(void*, const char* input, SimpleStr* outPair)
{
    const char* colon = strstr(input, ":");
    if (!colon)
    {
        if (!*input)
            return false;
        SimpleStr_Assign_1401E1300(&outPair[0], input, strlen(input));
        return true;
    }

    ptrdiff_t keyLen = colon - input;
    if (keyLen > 255)
        return false;
    memcpy(g_KeyBuf_16A3038F0, input, keyLen);
    g_KeyBuf_16A3038F0[keyLen] = '\0';
    SimpleStr_Assign_1401E1300(&outPair[0], g_KeyBuf_16A3038F0, strlen(g_KeyBuf_16A3038F0));
    const char* val = colon + 1;
    SimpleStr_Assign_1401E1300(&outPair[1], val, strlen(val));
    return true;
}
