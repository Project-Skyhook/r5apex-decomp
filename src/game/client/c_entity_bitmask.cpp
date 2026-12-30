// @decomp-ltcg
#include "tier0/platform.h"

namespace {

struct Set914
{
    u8 pad_00[0x04];
    u32 m_count;
    u8 pad_08[0xA8];
    u64* m_words;
};
extern "C" u32 g_1693b4c7c;
extern "C" Set914 g_16705b930;
}

// @decomp va=0x140914d80 symbol=ClearEntityBits_140914D80 status=cleaned name=ClearEntityBits subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearEntityBits_140914D80(u64* base)
{
    u64* dst = base + (g_1693b4c7c >> 6) + 0x301C;
    u32 n = g_16705b930.m_count;
    for (u32 i = 0; i < n; ++i)
        dst[i] &= ~g_16705b930.m_words[i];
}
