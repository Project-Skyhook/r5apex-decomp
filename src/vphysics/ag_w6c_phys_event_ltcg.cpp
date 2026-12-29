// @decomp-ltcg
// Source Engine: Event system name-hash lookup helper.
#include "tier0/platform.h"
#include <cstring>

struct EventSys_w6cpe { u8 pad[8]; u8 table; };

extern "C" {
    extern void* g_vtable_1413aa0b8;
    extern volatile u64 g_sink64_w6cpe;
    extern volatile u32 g_sink_w6cpe;
    extern u8* g_psink_w6cpe;
}

static DECOMP_NOINLINE u32 HashStr_472670(const char* s, u64 len, u32 seed)
{
    u32 h = seed ^ static_cast<u32>(len);
    const u8* p = reinterpret_cast<const u8*>(s);
    while (len >= 4)
    {
        u32 k = *reinterpret_cast<const u32*>(p) * 0x5bd1e995u;
        k ^= k >> 24;
        k *= 0x5bd1e995u;
        h = (h * 0x5bd1e995u) ^ k;
        p += 4;
        len -= 4;
    }
    switch (len)
    {
    case 3: h ^= p[2] << 16;
    case 2: h ^= p[1] << 8;
    case 1: h ^= p[0]; h *= 0x5bd1e995u;
    }
    h ^= h >> 13;
    h *= 0x5bd1e995u;
    h ^= h >> 15;
    return h;
}

static DECOMP_NOINLINE u8* EventMap_Insert_59c5e0(void* table, u32 hash, void** pVal)
{
    g_psink_w6cpe = static_cast<u8*>(table);
    g_sink_w6cpe = hash;
    g_sink64_w6cpe = reinterpret_cast<u64>(pVal);
    return g_psink_w6cpe;
}

extern "C" __declspec(dllexport) void _keep_w6cpe()
{
    HashStr_472670(nullptr, 0, 0);
    EventMap_Insert_59c5e0(nullptr, 0, nullptr);
}

// @decomp va=0x14059bf60 symbol=CEventSystem_vfunc11_59bf60 status=cleaned name=CEventSystem::vfunc_11 subsys=physics
extern "C" DECOMP_NOINLINE u8* CEventSystem_vfunc11_59bf60(EventSys_w6cpe* self, const char* name)
{
    u32 hash = HashStr_472670(name, std::strlen(name), 0xe1e47644u);
    void* val = &g_vtable_1413aa0b8;
    return EventMap_Insert_59c5e0(&self->table, hash, &val) + 0x10;
}
