#include "tier0/platform.h"

namespace
{
struct ClientSoundCheck
{
    uint8_t pad_0000[0x38];
    uint32_t m_id;           // 0x38
    uint8_t pad_003c[0x1fe4];
    const char* m_pStrA;     // 0x2020
    uint8_t pad_2028[0x248];
    const char* m_pStrB;     // 0x2270
    uint8_t pad_2278[0x218];
    uint8_t m_flag2490;      // 0x2490
    uint8_t pad_2491[0x73];
    uint8_t m_flag2504;      // 0x2504
    uint8_t pad_2505[0x93];
    uint64_t m_handle2598;   // 0x2598
};
}

extern "C" int32_t g_GlobalMode_1655B9644;
extern "C" uint32_t g_GlobalEntId_1655B9660;
extern "C" void ClientSoundSetName_14095B480(const char*);
extern "C" uint64_t ClientSoundAlloc_140956660(u16 flag);

// @decomp va=0x1409e6ad0 size=114 symbol=ClientSound_EnsureHandle_1409E6AD0 status=cleaned subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ClientSound_EnsureHandle_1409E6AD0(ClientSoundCheck* self)
{
    if (self->m_handle2598 != 0x11cb22cb33cb4402ULL)
        return;
    if (!self->m_flag2490)
        return;
    const char* s;
    if (self->m_flag2504)
        s = self->m_pStrA;
    else
        s = self->m_pStrB;
    if (*s == '\0')
        return;
    g_GlobalMode_1655B9644 = 3;
    g_GlobalEntId_1655B9660 = self->m_id;
    ClientSoundSetName_14095B480(s);
    self->m_handle2598 = ClientSoundAlloc_140956660(1);
}
