// @decomp-ltcg
#include "tier0/platform.h"
#include <string.h>

// Serialized fields can begin at unaligned offsets.
namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;
};
extern "C"
{
    extern Packet g_Packet_16710AAB0;
    extern void *g_Lock_16710A740;
    __declspec(dllimport) void AcquireSRWLockExclusive(void **);
    __declspec(dllimport) void ReleaseSRWLockExclusive(void **);
    void FlushPacket_14034CE80();
    u32 Milliseconds_140466C70();
    struct Client { byte reserved[0x3ce]; bool active; };
    struct Setting { byte reserved[0x6c]; int value; };
    extern Client *g_Client_141845ED8;
    extern Setting *g_Enabled_14173A2B8, *g_Override_141845A48;
    extern int g_State_14C11DC50, g_Ready_14C11DF18, g_Pending_14C11DF5C;
    extern u32 g_Frame_1427D7CCC;
    extern bool g_Active_14C18A00C;
    extern volatile bool g_Default_1634F16A1;
    extern s64 g_LastFlush_1696A9E90;
}

template<class T>
static FORCEINLINE void Append(T value)
{
    Packet &p = g_Packet_16710AAB0;
    if (p.write + int(sizeof(T)) < 0x5140)
    {
        memcpy(p.data + p.write, &value, sizeof(value));
        p.write += sizeof(T);
    }
}

static FORCEINLINE void AppendPayload(const char *text, int length)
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

static DECOMP_NOINLINE void SendSessionData_14034DBA0(
    int /*channel*/, const char *data, int length, float time)
{
    u32 frame = g_Frame_1427D7CCC;
    if (g_State_14C11DC50 < 2)
        return;
    if (!g_Ready_14C11DF18 && (!g_Client_141845ED8 || !g_Client_141845ED8->active))
        return;
    if (!g_Active_14C18A00C || !g_Enabled_14173A2B8->value)
        return;
    int setting = g_Override_141845A48->value;
    bool skip = setting >= 0 ? bool(setting) : g_Default_1634F16A1;
    if (skip)
        return;

    s64 now = Milliseconds_140466C70();
    if (now - g_LastFlush_1696A9E90 > 32 || g_Packet_16710AAB0.write + 119 + length >= 1246)
    {
        g_LastFlush_1696A9E90 = now;
        if (g_Pending_14C11DF5C)
        {
            AcquireSRWLockExclusive(&g_Lock_16710A740);
            FlushPacket_14034CE80();
            g_Packet_16710AAB0.read = g_Packet_16710AAB0.write = 0;
            ReleaseSRWLockExclusive(&g_Lock_16710A740);
        }
        g_Pending_14C11DF5C = 0;
    }

    AcquireSRWLockExclusive(&g_Lock_16710A740);
    Append(byte(0xff));
    Append(byte(0x36));
    Append(now);
    Append(time);
    Append(frame);
    AppendPayload(data, length);
    Append(-1);
    g_Pending_14C11DF5C += length;
    ReleaseSRWLockExclusive(&g_Lock_16710A740);
}

extern "C" volatile const float g_SnapshotTime_1415BB8A8; // 1.234f
extern "C" Setting* g_pSnapCvar_141845908;
extern "C" s32 g_SnapState_14180A380;
extern "C" u8 g_SnapSuppressed_1634F1691;
extern "C" s32 __fastcall Snap_BuildBuf_1402A2AF0(void* buf, s32 maxLen);

// @decomp va=0x14034ed90 symbol=Net_SendSnapshot status=cleaned name=Net_SendSnapshot subsys=network
extern "C" DECOMP_NOINLINE s32 Net_SendSnapshot(void)
{
    if (!g_pSnapCvar_141845908->value || g_SnapState_14180A380 != 1)
        return 0;

    char buf[0x4b0];
    s32 n = Snap_BuildBuf_1402A2AF0(buf, sizeof(buf));
    if (!n || g_SnapSuppressed_1634F1691)
        return 0;

    SendSessionData_14034DBA0(0, buf, n, g_SnapshotTime_1415BB8A8);
    g_Frame_1427D7CCC++;
    return 1;
}
