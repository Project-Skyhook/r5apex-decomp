#include "tier0/pointer_bits.h"

namespace
{
struct Stream
{
    byte pad[12];
    int capacity;
    int pos;
    bool overflow;
    byte reserved[35];
};
struct Channel
{
    byte pad[32];
    size_t lock;
    Stream reliable;
    Stream normal;
    byte reserved[0x1ab0 - 0x98];
    int active;
};
struct Message
{
    struct Methods
    {
        void* slots[5];
        bool (*Write)(Message*, Stream*);
        bool (*Reliable)(Message*);
        void* slot7;
        int (*Type)(Message*);
        void* (*Name)(Message*);
    }* methods;
    int flags;
    bool reliable;
    void* channel;
    void* data;
    char text[256];
    u8 option;
};
struct State
{
    byte pad[0x3ce];
    bool active;
};
extern "C" Message::Methods g_MessageMethods_141329D90;
extern "C" Channel* g_Channel_14180A0F0;
extern "C" int g_Mode_14C11DF18;
extern "C" State* g_State_141845ED8;
extern "C" byte g_CommandLock_15FA75EB8[];
extern "C" byte g_CommandBuffer_15FA82B10[];
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" void WriteBits_1401F9620(Stream*, int, int);
extern "C" void Submit_140320EC0(const char*);
extern "C" void AddCommand_14046EDF0(void*, const char*, int, int);

static FORCEINLINE void Send(Channel* channel, Message* message)
{
    if (!channel->active)
        return;
    Stream* stream = &channel->normal;
    if (message->methods->Reliable(message))
        stream = &channel->reliable;
    if (stream == &channel->normal && ((stream->capacity - stream->pos) & ~7) < 2048)
        return;
    AcquireSRWLockExclusive(&channel->lock);
    message->methods->Name(message);
    WriteBits_1401F9620(stream, message->methods->Type(message), 7);
    if (!stream->overflow)
        message->methods->Write(message, stream);
    ReleaseSRWLockExclusive(&channel->lock);
}
}

// @decomp va=0x140202150 symbol=SendText_140202150 status=cleaned name=CEngineClient::vfunc_269 subsys=engine_core
extern "C" DECOMP_NOINLINE void SendText_140202150(void*, const char* text, int mode, u8 option)
{
    struct Storage
    {
        byte reserved[16];
        Message message;
    } storage;
    Message& message = storage.message;
    message.flags = 0;
    message.reliable = true;
    message.channel = nullptr;
    message.methods = &g_MessageMethods_141329D90;
    Copy_1411BD6D0(message.text, text, 256);
    message.text[255] = 0;
    message.option = option;
    if (mode == 1)
    {
        Send(PointerOps::ThroughCarry(g_Channel_14180A0F0), &message);
    }
    else if (mode == 0)
    {
        if (g_Mode_14C11DF18 || (g_State_141845ED8 && g_State_141845ED8->active))
            Submit_140320EC0(text);
        EnterCriticalSection(g_CommandLock_15FA75EB8);
        AddCommand_14046EDF0(g_CommandBuffer_15FA82B10, "resetidletimer\n", 0, -1);
        LeaveCriticalSection(g_CommandLock_15FA75EB8);
    }
}
