#include "tier0/platform.h"
#include <string.h>

extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" const char g_szEmpty_141324120[];

namespace ClientStateInit
{

struct ClientState4580
{
    u8 m_data[0x58000];
    void Init();
};

// @decomp va=0x1408e40a0 symbol=?Init@ClientState4580@ClientStateInit@@QEAAXXZ status=cleaned name=ClientState::Init subsys=client_entities
DECOMP_NOINLINE void ClientState4580::Init()
{
    u8* p = m_data;
    *(u8*)(p + 0x6e4) = 0;
    *(u64*)(p + 0x4538) = 0;
    *(u16*)(p + 0x02) = 0;
    *(u8*)(p + 0x04) = 0;
    *(u8*)(p + 0x06) = 0;
    *(u16*)(p + 0x258) = 0;
    *(u32*)(p + 0x270) = 0;
    *(u16*)(p + 0x27f) = 0;
    *(u8*)(p + 0x281) = 0;
    *(u32*)(p + 0x288) = 0;
    *(u64*)(p + 0x294) = 0;
    *(u64*)(p + 0x29c) = 0;
    *(u32*)(p + 0x2a4) = 0;
    *(u32*)(p + 0x12e4) = 1;
    *(u32*)(p + 0x25c) = 0xffffffff;
    *(float*)(p + 0x260) = 1.0f;
    *(u8*)(p + 0x279) = 1;
    *(u8*)(p + 0x27a) = 0;
    *(u8*)(p + 0x27c) = 1;
    *(u8*)(p + 0x2a8) = 1;
    *(u8*)(p + 0x2a9) = 0;
    *(float*)(p + 0x2ac) = 2.0f;
    for (s32 i = 0; i < 14; ++i)
        *(const char**)(p + 0x2b0 + i * 8) = g_szEmpty_141324120;
    *(u32*)(p + 0x320) = 0;
    *(u32*)(p + 0x674) = 0;
    *(u32*)(p + 0x4568) = 0;
    *(u64*)(p + 0x4570) = 0;
    *(u64*)(p + 0x4578) = 0;
    *(u64*)(p + 0x4580) = 0;
    for (s32 i = 0; i < 8; ++i)
        *(u64*)(p + 0x692 + i * 8) = 0;
    *(u32*)(p + 0x6d2) = 0;
    *(u32*)(p + 0x5708c) = 0;
    Clear_14119FFD0(p + 0x57090, 0, 0x300);
    *(u64*)(p + 0x57994) = 0;
    *(u64*)(p + 0x579c8) = 0;
    *(u64*)(p + 0x5799c) = 0;
    *(u64*)(p + 0x579d0) = 0;
    *(u32*)(p + 0x579a4) = 0;
    memset(p + 0x579a8, 0, 0x20);
    *(u64*)(p + 0x4560) = 0;
}

} // namespace ClientStateInit
