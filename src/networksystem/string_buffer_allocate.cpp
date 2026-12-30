#include "tier0/memalloc.h"
#include <intrin.h>

namespace
{
struct StrBuf
{
    u8 pad0[0x20];
    s64 m_len; // 0x20
};
}

// @decomp va=0x140341170 size=76 status=cleaned symbol=AllocateStringBuffer_140341170
extern "C" DECOMP_NOINLINE char* AllocateStringBuffer_140341170(StrBuf* self)
{
    IMemAlloc* pAlloc = g_pMemAlloc_14D40B538;
    s64 lenInput = self->m_len;
    u64 lenBits;
    _addcarry_u64(0, static_cast<u64>(lenInput), 0, &lenBits);
    s64 len = static_cast<s64>(lenBits);
    if (!pAlloc)
    {
        pAlloc = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = pAlloc;
    }
    char* buf = static_cast<char*>(pAlloc->AllocImpl(static_cast<size_t>(len + 2)));
    s64 idx = static_cast<s32>(self->m_len);
    buf[idx] = 0;
    buf[idx + 1] = 0;
    return buf;
}
