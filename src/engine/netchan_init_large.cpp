// Source Engine: CNetChan constructor initializing reliable, unreliable, and voice streams and SRW locks.

#include "tier0/platform.h"
#include <string.h>

extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void*);
extern "C" float Time_1402112C0();

namespace
{
struct Writer
{
    byte* data;
    int bytes, bits, position;
    bool overflow, assertOnOverflow;
    const char* name;

    FORCEINLINE void Init()
    {
        data = nullptr;
        bytes = 0;
        bits = -1;
        position = 0;
        overflow = false;
        assertOnOverflow = true;
    }
};

struct Stream
{
    Writer writer;
    u64 storage[3];

    FORCEINLINE void Init()
    {
        writer.Init();
        storage[0] = 0;
        storage[1] = 0;
        storage[2] = 0;
    }
};

struct List
{
    u64 memory[3];
    int count;

    FORCEINLINE void Init()
    {
        memory[0] = 0;
        memory[1] = 0;
        memory[2] = 0;
        count = 0;
    }
};

struct Channel
{
    int state, outgoing, incoming, acknowledged;
    byte reserved[16];
    void* lock;
    Stream reliable, unreliable, voice;
    int socket, maxSize;
    u64 fieldD8, fieldE0;
    int rate;
    byte padEC[12];
    List pending;
    u64 field118, field120;
    byte pad128[20];
    int field13C;
    u64 field140, field148;
    int field150, field154;
    u16 field158;
    byte field15A;
    int field15C, field160;
    byte field164;
    int field168;
    float time;
    u64 field170;
    List incomingList;
    u64 field198, field1A0;
    int field1A8;
    byte field1AC;
    int maxPayload, field1B4;
    u64 field1B8;
    Writer send;
    byte field1E0;
    alignas(8) byte flow[0x1890];
    u64 field1A78, field1A80;
    int field1A88;
    u16 field1A8C;
    byte pad1A8E[34];
    int addressType;
    byte address[16];
    u16 port;
    byte pad1AC6, field1AC7;
};
static_assert(offsetof(Channel, addressType) == 0x1ab0, "Channel address");
}

// @decomp va=0x14025f350 symbol=InitNetChannel_14025F350 status=cleaned name=CNetChan::CNetChan subsys=engine_core
extern "C" DECOMP_NOINLINE Channel* InitNetChannel_14025F350(Channel* c)
{
    c->reliable.Init();
    c->unreliable.Init();
    c->voice.Init();
    c->pending.Init();
    c->incomingList.Init();
    c->send.Init();
    static_cast<volatile Channel*>(c)->addressType = 2;
    memset(&c->field1A8C, 0, 2);
    memset(c->address, 0, sizeof(c->address));
    c->field1AC7 = 0;
    c->port = 0;
    c->addressType = 0;
    memset(&c->state, 0, 4);
    c->unreliable.writer.name = "netchan_t::unreliabledata";
    c->reliable.writer.name = "netchan_t::reliabledata";
    c->voice.writer.name = "netchan_t::voicedata";
    c->send.name = "netchan_t::send";
    c->field1B4 = 1;
    c->maxPayload = 1200;
    c->socket = -1;
    c->fieldD8 = 0;
    c->fieldE0 = 0;
    c->field170 = 0;
    c->field198 = 0;
    c->field1B8 = 0;
    c->rate = 256000;
    c->time = Time_1402112C0();
    c->outgoing = 1;
    c->incoming = 0;
    c->acknowledged = 0;
    c->field148 = 0;
    c->field154 = 0;
    c->field158 = 0;
    c->field15A = 0;
    c->field15C = 0;
    c->field168 = 0;
    c->maxSize = 0x40000;
    c->field164 = 0;
    c->field1A0 = 0;
    c->field1A8 = 0;
    c->field1AC = 0;
    c->field1E0 = 0;
    c->field1A78 = 0;
    c->field1A80 = 0;
    c->field1A88 = 0;
    c->field118 = 0;
    c->field140 = 0;
    c->field120 = 0;
    c->field13C = -1;
    memset(c->flow, 0, sizeof(c->flow));
    InitializeSRWLock(&c->lock);
    return c;
}
