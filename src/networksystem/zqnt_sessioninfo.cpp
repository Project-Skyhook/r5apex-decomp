#include <intrin.h>
// Network session message writer.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;
};
extern "C"
{
extern char g_Name_14C11DCD6[64], g_Detail_14C11DD16[512], g_Mode_14C18F028[24];
extern void *g_Context_14B383678;
extern Packet g_Packet_16710AAB0;
extern void *g_Lock_16710A740;
__declspec(dllimport) void AcquireSRWLockExclusive(void **);
__declspec(dllimport) void ReleaseSRWLockExclusive(void **);
void FlushPacket_14034CE80();
}

template<class T>
static FORCEINLINE void Append(T value)
{
    Packet &p = g_Packet_16710AAB0;
    if (p.write + int(sizeof(T)) < 0x5140)
    {
        *reinterpret_cast<T *>(p.data + p.write) = value;
        p.write += sizeof(T);
    }
}

static FORCEINLINE void AppendString(const char *text, int length)
{
    Packet &p = g_Packet_16710AAB0;
    if (p.write + (length + 2) < 0x5140)
    {
        Append(u16(length));
        memcpy(p.data + p.write, text, length);
        p.write += length;
    }
}
}

// @decomp va=0x14034d8e0 symbol=SendSessionInfo_14034D8E0 status=cleaned name=SendSessionInfo subsys=network
extern "C" DECOMP_NOINLINE void SendSessionInfo_14034D8E0()
{
    int nameLength = int(strlen(g_Name_14C11DCD6)) + 1;
    int detailLength = int(strlen(g_Detail_14C11DD16)) + 1;
    AcquireSRWLockExclusive(&g_Lock_16710A740);
    u64 marker = ~0ull;
    marker = _mm_cvtsi128_si64(_mm_cvtsi64_si128(marker));
    Append(byte(marker));
    Append(byte(0x33));
    Append(byte(g_Context_14B383678 != nullptr));
    Append(byte(2));
    unsigned length = unsigned(strlen(g_Mode_14C18F028)) + 1;
    _addcarry_u32(0, length, 0, &length);
    AppendString(g_Mode_14C18F028, length);
    AppendString(g_Name_14C11DCD6, nameLength);
    AppendString(g_Detail_14C11DD16, detailLength);
    ReleaseSRWLockExclusive(&g_Lock_16710A740);

    AcquireSRWLockExclusive(&g_Lock_16710A740);
    FlushPacket_14034CE80();
    g_Packet_16710AAB0.read = g_Packet_16710AAB0.write = 0;
    ReleaseSRWLockExclusive(&g_Lock_16710A740);
}
