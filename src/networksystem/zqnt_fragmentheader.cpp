// Network session fragment header.
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;

    template<class T>
    FORCEINLINE void Append(const T &value)
    {
        if (write + int(sizeof(T)) < 0x5140)
        {
            *reinterpret_cast<T *>(data + write) = value;
            write += sizeof(T);
        }
    }
};
extern "C"
{
extern char g_Label_16710A748[36];
extern u64 g_Session_14C18F020;
extern int g_Sequence_14C18F084, g_First_14C18F088, g_Second_14C18F08C;
extern int g_Update_14C18F094, g_Sent_14C18F0C4;
extern s64 g_LastUpdate_14C18F0B0;
extern int g_Ack_14C194220, g_AckBits_14C194228;
}
}

// @decomp va=0x14034cb90 symbol=WriteFragmentHeader_14034CB90 status=cleaned name=WriteFragmentHeader subsys=network
extern "C" DECOMP_NOINLINE void WriteFragmentHeader_14034CB90(
    void *, Packet *packet, void *, int, byte type, int index, s64 count, s64 now)
{
    packet->Append(byte(7));
    packet->Append(type);
    if (type == 3)
    {
        int length = int(strlen(g_Label_16710A748)) + 1;
        if (packet->write + (length + 2) < 0x5140)
        {
            packet->Append(u16(length));
            memcpy(packet->data + packet->write, g_Label_16710A748, length);
            packet->write += length;
        }
    }
    else
        packet->Append(g_Session_14C18F020);

    int offset = packet->write;
    byte flags = 0;
    if (!index)
    {
        if (!g_First_14C18F088 || !g_Second_14C18F08C)
            flags = 1;
        if (now - g_LastUpdate_14C18F0B0 > 1000)
        {
            g_LastUpdate_14C18F0B0 = now;
            flags |= 2;
            offset = packet->write;
        }
    }
    if (offset + 1 < 0x5140)
    {
        packet->data[offset] = flags;
        ++packet->write;
    }
    packet->Append(g_Sequence_14C18F084);
    packet->Append(byte((((count - 1) & 15) << 4) | index));
    packet->Append(g_Ack_14C194220);
    packet->Append(g_AckBits_14C194228);
    if (flags & 2)
        packet->Append(g_Update_14C18F094);
    ++g_Sent_14C18F0C4;
}

