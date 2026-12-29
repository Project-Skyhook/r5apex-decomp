// @decomp-ltcg
#include <intrin.h>
#pragma float_control(precise, on)
#include "tier0/platform.h"
struct Writer
{
    unsigned* data;
    int bytes, bits, pos;
    bool overflow, assertOverflow;
    const char* name;
};
struct Message
{
    struct Methods
    {
        void* slots[5];
        bool (*Write)(Message*, Writer*);
        bool (*Reliable)(Message*);
        void* unused;
        int (*Type)(Message*);
        int (*Group)(Message*);
    }* methods;
    int group;
    bool reliable;
    void* channel;
    byte storage[32];
};
struct Channel
{
    byte pad[32];
    void* lock;
    Writer reliable;
    byte other[24];
    Writer unreliable;
    byte reserved[0x1a30];
    int type;
};
extern "C" unsigned g_WriteMasks_14D40D6A0[32][33];
static DECOMP_NOINLINE void WriteCheckedBits_1401F9620(Writer* writer, unsigned value, int bits, bool = true, const char* = nullptr)
{
    if (writer->pos + bits > writer->bits)
    {
        writer->pos = writer->bits;
        writer->overflow = true;
        return;
    }
    unsigned word = writer->pos >> 5;
    unsigned offset = writer->pos & 31;
    unsigned& dest = writer->data[word];
    dest &= g_WriteMasks_14D40D6A0[offset][bits];
    dest |= value << offset;
    int available = 32 - offset;
    if (available < bits)
    {
        ++word;
        unsigned& next = writer->data[word];
        next &= g_WriteMasks_14D40D6A0[0][bits - available];
        next |= value >> available;
    }
    writer->pos += bits;
}
__declspec(dllexport) DECOMP_NOINLINE void WriteChangedBits(Writer* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}


#include <cstring>
struct State
{
    struct Methods
    {
        void* slots[5];
        int (*GetIndex)(State*);
    }* methods;
    byte reserved[0x68];
    Channel* channel;
    byte pad[0x30];
    int signon;
    byte tail[0x34a28 - 0xac];
};
struct Variable
{
    struct Methods
    {
        void* slots[5];
        const char* (*Name)(Variable*);
        bool (*Flag)(Variable*, int);
        int (*Slot)(Variable*);
    }* methods;
    byte pad[16];
    const char* text;
    byte reserved[8];
    float value;
};
struct CommandBase
{
    struct Methods
    {
        void* slots[6];
        const char* (*Name)(CommandBase*);
    }* methods;
    byte pad[56];
    Variable var;
};
struct Server
{
    void* methods;
    int state;
};
extern "C"
{
extern Variable g_Default_141F0A3A0;
extern State g_Clients_14180A080[];
extern Server g_Server_16073AE00;
extern void (*Acquire_141296960)(void*);
extern void (*Release_141296968)(void*);
void CreateMessage_1401FB160(Message*, const char*, const char*);
void DestroyMessage_1401FB290(Message*);
const char* Clean_140230190(const char*);
void Broadcast_140312470(Server*, Message*, bool, bool);
}

// @decomp va=0x140211730 symbol=VariableChanged_140211730 status=cleaned name=sub_140211730 subsys=engine_core
extern "C" void VariableChanged_140211730(Variable* variable, const char* oldText, float oldValue)
{
    Variable* var = variable == nullptr ? &g_Default_141F0A3A0 : variable;
    if (!oldText)
    {
        if (var->value == oldValue) return;
    }
    else if (!strcmp(var->text, oldText)) return;
    State* clients = g_Clients_14180A080;
    if (var->methods->Flag(var, 0x200))
    {
        var->methods->Slot(var);
        if (clients[clients->methods->GetIndex(clients)].signon >= 2)
        {
            Message msg;
            const char* value = var->text;
            CreateMessage_1401FB160(&msg, var->methods->Name(var), value);
            Channel* channel = clients[clients->methods->GetIndex(clients)].channel;
            if (channel->type)
            {
                Writer* writer = &channel->unreliable;
                if (msg.methods->Reliable(&msg))
                    writer = &channel->reliable;
                writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(writer))));
                if (writer != &channel->unreliable || ((writer->bits - writer->pos) & ~7) >= 2048)
                {
                    channel = reinterpret_cast<Channel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(channel))));
                    writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(writer))));
                    Acquire_141296960(&channel->lock);
                    msg.methods->Group(&msg);
                    WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
                    if (!writer->overflow)
                        msg.methods->Write(&msg, writer);
                    Release_141296968(&channel->lock);
                }
            }
            DestroyMessage_1401FB290(&msg);
        }
    }
    if (var->methods->Flag(var, 0x2000) && g_Server_16073AE00.state >= 2)
    {
        CommandBase* base = variable ? reinterpret_cast<CommandBase*>(reinterpret_cast<byte*>(variable) - 64) : nullptr;
        Message msg;
        CreateMessage_1401FB160(&msg, base->methods->Name(base), Clean_140230190(var->text));
        Broadcast_140312470(&g_Server_16073AE00, &msg, false, false);
        DestroyMessage_1401FB290(&msg);
    }
}
