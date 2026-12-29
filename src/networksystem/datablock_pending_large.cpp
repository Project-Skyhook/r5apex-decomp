// @decomp-flags /fp:precise
// Source Engine networksystem: dispatches pending reliable datablock fragments to peers.
#include "tier0/platform.h"

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

namespace
{
struct Sender
{
    virtual void Slot0();
    virtual void Send(u16 block, int size, u16 sequence, u16 fragment, const byte* data, int length);
    virtual unsigned Rate();

    byte pad[0x38];
    void* lock;
    byte pad48[0x40];
    bool active, timedOut, limited;
    u16 block, sequence;
    int size, fragments, field98, last, budget, sent;
    double fieldA8, now, lastAck, start;
    double times[768];
    char name[64];
    bool ack[768];
    const byte* data;
    bool paused;
};

extern "C" float* g_ResendDelay_14173ED28;
extern "C" int* g_Mode_14173E1B8;
extern "C" float* g_Timeout_141739338;
}

// @decomp va=0x1402637c0 symbol=SendPendingFragments_1402637C0 status=cleaned name=NetDataBlockSender__SendPendingFragments subsys=network
extern "C" DECOMP_NOINLINE void SendPendingFragments_1402637C0(Sender* s, double time)
{
    float elapsed = float(time - s->now);
    s->now = time;
    if (elapsed < 0.0f)
        return;
    if (s->active)
    {
        if (!s->timedOut && time > s->start + 5.0)
        {
            s->timedOut = true;
            s->budget = 0;
        }
        s->budget += int(s->Rate() * elapsed);
        AcquireSRWLockExclusive(&s->lock);
        int start = s->last + 1;
        for (int i = 0; i < s->fragments; ++i)
        {
            int index = (start + i) % s->fragments;
            if (s->limited && s->budget < 1024)
                break;
            if (s->ack[index] || !(s->now >= s->times[index] + g_ResendDelay_14173ED28[26]))
                continue;
            int offset = index * 1024;
            int length = 1024;
            if (offset + length > s->size)
                length = s->size - offset;
            ++s->sent;
            s->times[index] = s->now;
            s->Send(s->block, s->size, s->sequence, u16(index), s->data + offset, length);
            s->budget -= length;
            s->last = index;
        }
        ReleaseSRWLockExclusive(&s->lock);
    }
    s->paused = g_Mode_14173E1B8[27] || s->timedOut ||
        s->now - s->lastAck > g_Timeout_141739338[26] || s->block < 4;
}
