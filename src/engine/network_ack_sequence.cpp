#include "tier0/platform.h"

namespace
{
struct Option { byte pad[0x6c]; int value; };
extern "C" Option* g_Check_141841858;
struct Channel
{
    byte pad[0x38];
    int incoming;
    byte reserved[0x110 - 0x3c];
    int outgoing;
};
struct Client
{
    byte pad[0x3a0];
    Channel* channel;
    byte reserved[0x20];
    int ack, last, tick;
    u32 delta;
    byte pad3d8[0x59c - 0x3d8];
    int pending;
    bool local;
    byte pad5a1[0x48848 - 0x5a1];
    bool busy;
};
}

// @decomp va=0x140307f60 symbol=Network_UpdateAckSequence status=cleaned subsys=network
extern "C" DECOMP_NOINLINE bool Network_UpdateAckSequence(Client* client, int previous, int sequence)
{
    if (client->local && !g_Check_141841858->value)
    {
        client->ack = sequence;
        client->last = sequence;
        return true;
    }
    int pending = client->pending;
    if (pending > 0)
    {
        if (sequence > pending)
            return true;
        if (sequence == -1)
        {
            Channel* channel = client->channel;
            if (channel->incoming <= 0 && channel->outgoing <= 0 && !client->busy)
            {
                client->pending = sequence;
                client->ack = sequence;
                client->delta = ~0u;
                return true;
            }
        }
        else
        {
            if (sequence < pending)
                return true;
            client->pending = -1;
        }
    }
    else
    {
        if (client->ack == -1)
            return true;
        if (previous == -1)
            client->delta = ~0u;
    }
    client->ack = sequence;
    if (sequence > -1)
        client->last = sequence;
    return true;
}
