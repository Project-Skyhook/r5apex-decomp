// Source Engine networksystem: NetDataBlockSender::CancelTransfer implementation.
#include "tier0/platform.h"

#include <string.h>
namespace
{
struct Sender
{
    byte pad[0x88];
    bool active, completed;
    u16 reserved, block, sequence;
    u64 offset;
    int size, index, count, sent;
    u64 fieldA8, time, lastSend, lastAck;
    u64 times[768];
    char name[64];
    byte flags[768];
    byte pad1C08[8];
    bool paused;
};
}

// @decomp va=0x140263a00 symbol=CancelTransfer_140263A00 status=cleaned name=NetDataBlockSender::CancelTransfer subsys=network
extern "C" DECOMP_NOINLINE void CancelTransfer_140263A00(Sender* s)
{
    if (!s->active)
        return;
    u16 next = s->sequence + 1;
    s->active = false;
    s->completed = false;
    s->block = 0;
    s->offset = 0;
    s->size = 0;
    s->time = 0;
    s->lastSend = 0;
    s->count = 0;
    s->lastAck = 0;
    s->name[0] = 0;
    s->paused = false;
    s->index = -1;
    s->sent = 0;
    memset(s->flags, 0, sizeof(s->flags));
    memset(s->times, 0, sizeof(s->times));
    s->sequence = next;
}
