// @decomp-ltcg
#include <intrin.h>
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
    u64 reserved;
    const char* text;
    char storage[1024];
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
extern "C" Channel* g_Channel_14180A0F0;
extern "C" Message::Methods g_MessageMethods_141344810;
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
__declspec(dllexport) DECOMP_NOINLINE void WriteCommandBits(Writer* writer, unsigned value, int bits)
{
    WriteCheckedBits_1401F9620(writer, value, bits);
}


#include <cstring>
namespace
{
struct Command
{
    int source, count;
    s64 offset;
    char text[1024];
    const char* args[64];
    FORCEINLINE const char* Name() const { if (count <= 0) return ""; return args[0]; }
};
extern "C"
{
extern void (*Acquire_141296960)(void*);
extern void (*Release_141296968)(void*);
char* Cat_1411C1A80(char*, const char*, size_t);
const char* Search_14119E548(const char*, const char*);
void Transmit_140261D10(Channel*, bool);
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

int Format_14047CBE0(char*, size_t, const char*, ...);
__declspec(dllexport) DECOMP_NOINLINE int CompareCommandNames(const char* a, const char* b)
{
    return Compare_140466D30(a, b);
}
}
template<size_t N> static FORCEINLINE void Append(char (&out)[N], const char* text)
{
    size_t size = strlen(out);
    size_t length = strlen(text);
    if (size + length >= N)
        length = N - 1 - size;
    if (length)
        Cat_1411C1A80(out, text, length)[N - 1] = 0;
}
}

// @decomp va=0x14020f060 symbol=ForwardCommand_14020F060 status=cleaned name=sub_14020f060 subsys=engine_core
extern "C" DECOMP_NOINLINE void ForwardCommand_14020F060(Command* cmd)
{
    char text[1024];
    text[0] = 0;
    if (Compare_140466D30(cmd->Name(), "cmd"))
    {
        Append(text, cmd->Name());
        Append(text, " ");
    }
    if (cmd->count > 1)
        Append(text, cmd->offset ? cmd->text + cmd->offset : "");
    Channel* channel = g_Channel_14180A0F0;
    if (channel)
    {
        Message msg;
        msg.methods = &g_MessageMethods_141344810;
        msg.reliable = true;
        msg.group = 0;
        msg.channel = nullptr;
        msg.text = text;
        msg.reserved = 0;
        if (channel->type)
        {
            Writer* writer = &channel->unreliable;
            if (msg.methods->Reliable(&msg))
                writer = &channel->reliable;
            if (writer != &channel->unreliable || ((writer->bits - writer->pos) & ~7) >= 2048)
            {
                writer = reinterpret_cast<Writer*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(writer))));
                Acquire_141296960(&channel->lock);
                msg.methods->Group(&msg);
                WriteCheckedBits_1401F9620(writer, msg.methods->Type(&msg), 7);
                if (!writer->overflow)
                    msg.methods->Write(&msg, writer);
                Release_141296968(&channel->lock);
            }
        }
        if (Search_14119E548(text, "disconnect"))
            Transmit_140261D10(g_Channel_14180A0F0, false);
    }
}
