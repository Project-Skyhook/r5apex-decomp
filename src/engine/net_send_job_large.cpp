// Source Engine: Queues asynchronous main-thread packet send jobs when async networking is enabled.

#include "tier0/platform.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

struct PacketAddress
{
    byte data[24];
};

struct PacketSend
{
    byte data[1200];
    int length;
    void *socket;
    PacketAddress address;
    bool async;
};

struct PacketSetting
{
    byte pad[0x6c];
    int enabled;
};

struct PacketJob
{
    PacketSend *context;
    void (*callback)(PacketSend *);
    byte queue, flags;
    u16 reserved;
    u32 count, start, end;
    u64 state;
    void *next;
    byte pad[16];
};

extern PacketSetting *g_pAsyncSend;
extern DWORD g_nMainThreadId;
extern unsigned g_nSendJob;
extern __declspec(align(16)) PacketSend g_PacketSend;
extern byte g_SendQueue;
extern PacketJob g_Jobs_167EE3E00[];
extern "C" void WaitForJob_14045BF20(unsigned, int, s64);
extern "C" unsigned AllocateJob_14045CDF0();
extern "C" void QueueJob_14045A9D0(byte, unsigned);
extern "C" void SignalQueue_14045A700(byte, int);
extern "C" void SendPacketJob_140266480(PacketSend *);
extern "C" int SendPacket_1402662D0(void *, const void *, int, const PacketAddress *, bool);

// @decomp va=0x1402664c0 symbol=QueuePacketSend_1402664C0 status=cleaned name=QueuePacketSend_1402664C0 subsys=engine_core
extern "C" DECOMP_NOINLINE int QueuePacketSend_1402664C0(void *, void *socket, const void *data, int length, const PacketAddress *address, bool async)
{
    if (g_pAsyncSend->enabled && GetCurrentThreadId() == g_nMainThreadId && async)
    {
        if (g_nSendJob)
            WaitForJob_14045BF20(g_nSendJob, 0, -1);

        g_PacketSend.address = *address;
        g_PacketSend.length = length;
        g_PacketSend.socket = socket;
        g_PacketSend.async = async;
        memcpy(g_PacketSend.data, data, length);

        byte queue = g_SendQueue;
        unsigned index = AllocateJob_14045CDF0();
        PacketJob &job = g_Jobs_167EE3E00[index];
        job.context = &g_PacketSend;
        job.callback = SendPacketJob_140266480;
        job.queue = queue;
        job.flags = 0;
        job.reserved = 0;
        job.count = 1;
        job.start = 0;
        job.end = 0;
        job.next = nullptr;
        unsigned serial = unsigned(job.state >> 32);
        _ReadWriteBarrier();
        QueueJob_14045A9D0(queue, index);
        SignalQueue_14045A700(queue, 1);
        g_nSendJob = (serial & 0xfffff000) | index | 0x3000;
        return length;
    }
    return SendPacket_1402662D0(socket, data, length, address, async);
}
