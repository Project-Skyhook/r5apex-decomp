// Engine network host classification helper.
#include <string.h>

#pragma pack(push, 4)
struct NetAddr16 {
    unsigned int m_type;
    unsigned char m_ip[16];
};
#pragma pack(pop)

extern "C" {
    extern unsigned char g_localA[16]; // 0x14171c1b0
    extern unsigned char g_localB[16]; // 0x14d40e7d8

// @decomp va=0x140479bb0 size=63 status=cleaned symbol=NET_IsLocalHost
bool __fastcall NET_IsLocalHost(const NetAddr16* addr) {
    return addr->m_type == 1 ||
           memcmp(g_localA, addr->m_ip, 16) == 0 ||
           memcmp(g_localB, addr->m_ip, 16) == 0;
}

} // extern "C"
