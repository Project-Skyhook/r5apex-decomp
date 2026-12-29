#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Writer
{
    unsigned* data;
    int bytes, bits, position;
    bool overflow, assertOnOverflow;
    const char* debugName;
};

extern "C" void WriteCheckedBits_1401F9620(Writer*, unsigned, int);
struct Message
{
    struct Methods
    {
        void* reserved[5];
        bool (*WriteToBuffer)(Message*, Writer*);
        bool (*IsReliable)(Message*);
        void* slot;
        int (*GetType)(Message*);
        const char* (*GetName)(Message*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    void* reserved;
    int backup, commands;
    byte pad[8];
    void* data;
    bool overflow;
    volatile s64 length;
    void* name;
    byte extra[32];
    Writer writer;
};

struct Channel
{
    byte pad[0x20];
    void* lock;
    Writer reliable;
    byte reserved[24];
    Writer unreliable;
    byte pad2[0x1ab0 - 0x80];
    int active;
};
struct Client
{
    struct Methods
    {
        void* reserved[5];
        int (*GetSlot)(Client*);
        void* pad[7];
        bool (*IsPaused)(Client*, int);
    }* methods;
    byte pad[0x68];
    Channel* channel;
    byte pad2[0x34a28 - 0x78];
};
struct Game
{
    struct Methods
    {
        void* slots[30];
        bool (*WriteDelta)(Game*, int, Writer*, int, int);
    }* methods;
};
struct Ack { byte pad[64]; int sequence; };
struct Var { byte pad[0x6c]; int value; };
struct ClientSlots { Client slots[2]; };
extern "C" ClientSlots g_Client_14180A080;
extern "C" Game* g_Game_14B37C3C0;
extern "C" Message::Methods g_MoveMethods_14133F8D0;
extern "C" Ack* g_Ack_141822D38;
extern "C" int g_Current_141822D5C;
extern "C" int g_Sent_141822D60;
extern "C" Var* g_Backup_141808B08;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);

static FORCEINLINE Writer* WriterPointer(Writer* writer)
{
    return reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(writer))));
}

static FORCEINLINE void Send(Channel* channel, Message* message)
{
    if (!channel->active)
        return;
    Writer* writer = &channel->unreliable;
    if (message->methods->IsReliable(message))
        writer = &channel->reliable;
    writer = WriterPointer(writer);
    if (writer == &channel->unreliable && ((writer->bits - writer->position) & ~7) < 2048)
        return;
    writer = WriterPointer(writer);
    AcquireSRWLockExclusive(&channel->lock);
    message->methods->GetName(message);
    WriteCheckedBits_1401F9620(writer, message->methods->GetType(message), 7);
    if (!writer->overflow)
        message->methods->WriteToBuffer(message, writer);
    ReleaseSRWLockExclusive(&channel->lock);
}
}

// @decomp va=0x1402c1830 symbol=CL_SendMove_1402C1830 status=cleaned name=CL_SendMove subsys=network
extern "C" DECOMP_NOINLINE void CL_SendMove_1402C1830()
{
    int current = g_Current_141822D5C;
    int sent = g_Sent_141822D60;
    int ack = g_Ack_141822D38 ? g_Ack_141822D38->sequence : 0;
    auto* client = g_Client_14180A080.slots;
    if (client->methods->IsPaused(client, 0))
        return;

    Message move;
    unsigned buffer[2000];
    move.methods = &g_MoveMethods_14133F8D0;
    move.group = 0;
    move.channel = nullptr;
    move.overflow = false;
    move.data = nullptr;
    move.length = -1;
    move.name = nullptr;
    move.writer.overflow = false;
    move.writer.assertOnOverflow = true;
    move.writer.debugName = nullptr;
    move.reliable = false;
    move.writer.data = buffer;
    move.writer.bytes = sizeof(buffer);
    move.writer.bits = sizeof(buffer) * 8;
    move.writer.position = 0;

    int backup = g_Backup_141808B08->value < sent - ack ? g_Backup_141808B08->value : sent - ack;
    int commands = current - sent;
    move.backup = backup < 0 ? 0 : backup > 7 ? 7 : backup;
    move.commands = commands < 0 ? 0 : commands > 15 ? 15 : commands;
    int start = sent > current - 15 ? sent : current - 15;
    int total = move.backup + move.commands;
    start = start - move.backup + 1;
    int minimum = _mm_cvtsi128_si32(_mm_cvtsi32_si128(0));
    start = start <= minimum ? minimum : start;

    int previous = -1;
    if (total > 0)
    {
        for (int i = start; i - start < total; ++i)
        {
            if (!g_Game_14B37C3C0->methods->WriteDelta(g_Game_14B37C3C0, 0, &move.writer, previous, i))
                return;
            previous = i;
            g_Sent_141822D60 = i;
        }
    }

    Send(client[client->methods->GetSlot(client)].channel, &move);
}
