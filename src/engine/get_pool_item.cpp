#include "tier0/platform.h"
#include <windows.h>

namespace {
struct PoolEntry {
    u8 m_data[0x88];
};

struct ThreadPool {
    u8 m_pad00[0x9820];
    s32 m_fallbackIdx; // +0x9820
    u32 m_pad9824;
    PoolEntry m_items[64]; // +0x9828
};

extern "C" u32 g_tlsIdx_1641E4894;
}

// @decomp va=0x1404659a0 size=93 status=cleaned subsys=engine_core symbol=GetPoolItem_1404659A0
extern "C" DECOMP_NOINLINE PoolEntry* GetPoolItem_1404659A0(ThreadPool* self) {
    u32 tls = g_tlsIdx_1641E4894;
    void* value = (tls != 0xffffffffu) ? TlsGetValue(tls) : nullptr;
    s32 id = static_cast<s32>(reinterpret_cast<s64>(value));
    PoolEntry* result = nullptr;
    if (id != 0)
    {
        if (static_cast<u32>(id) - 1u <= 62u)
            result = &self->m_items[id];
    }
    else
    {
        s32 fallback = self->m_fallbackIdx;
        if (static_cast<u32>(fallback) <= 63u)
            result = &self->m_items[fallback];
    }
    return result;
}
