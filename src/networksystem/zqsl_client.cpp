// @decomp-ltcg
extern "C" __declspec(selectany) int _fltused = 0x9875;
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Manager
{
    struct Methods
    {
        void* slots[6];
        void (*Select)(Manager*, int);
        void* pad[8];
        void (*Mark)(Manager*, const char*, int, bool);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* slots[11];
        void (*Transition)(Engine*, int, int);
        void* pad[23];
        void (*Disconnect)(Engine*);
        void* reserved;
        bool (*Paused)(Engine*);
    }* methods;
};
struct Var
{
    struct Methods
    {
        void* slots[16];
        void (*Set)(Var*, int);
    }* methods;
    byte pad[0x64];
    int value;
};
struct Channel
{
    byte pad[0xd8];
    double lastReceived;
    byte pad1[0x16c - 0xe0];
    float timeout;
    byte pad2[0x1ab0 - 0x170];
    int state;
};

extern "C" Manager g_Manager_14180A080;
extern "C" Var* g_Enabled_14173E938;
extern "C" Var* g_Flag_14173C018;
extern "C" int g_Frame_14B37D06C;
extern "C" int g_Last_1427D7C8C;
extern "C" int g_State_14180A128;
extern "C" bool g_Pending_14B37D96B;
extern "C" Engine g_Engine_141741310;
extern "C" bool g_Paused_14180A1F0;
extern "C" bool g_Running_14B37D969;
extern "C" bool g_UseTicks_141822D48;
extern "C" s64 g_ClientTick_14180A1D4;
extern "C" int g_Tick_141809DE0;
extern "C" float g_Interval_141740D60;
extern "C" float g_ClientTime_14180A140;
extern "C" float g_Time_141809DB0;
extern "C" float g_ClientDelta_141822D58;
extern "C" float g_Delta_141809DD0;
extern "C" Var* g_Defer_141809088;
extern "C" Var* g_CheckState_141807F28;
extern "C" byte g_Client_14180A098[];
extern "C" Channel* g_Channel_14180A0F0;
extern "C" double g_Clock_14B37C838;
struct Packet
{
    byte pad[0x28];
    int* data;
    byte pad1[8];
    bool overflow;
    byte pad2[0x17];
    unsigned word;
    int available;
    const unsigned* next;
    const unsigned* end;

    FORCEINLINE void SkipHeader()
    {
        int left = available;
        if (left > 32)
        {
            available -= 32;
            word = 0;
            return;
        }
        available = left == 32 ? 32 : left;
        if (next == end)
        {
            ++next;
            available = 1;
            if (left < 32)
                overflow = true;
            word = 0;
        }
        else if (next > end)
        {
            overflow = true;
            word = 0;
        }
        else
        {
            word = *next++;
            if (left < 32 && !overflow)
                word >>= 32 - left;
        }
    }
};

struct Handler
{
    struct Methods
    {
        void* reserved;
        void (*Receive)(Handler*, Packet*);
    }* methods;
};
struct Allocator
{
    struct Methods
    {
        void* reserved;
        byte* (*Allocate)(Allocator*, size_t);
    }* methods;
};
struct Sample { float elapsed; byte reserved[56]; };
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" bool g_Stop_14B37C972;
extern "C" Var* g_Reset_141739DB8;
extern "C" double Time_140466C00();
extern "C" byte g_BufferPool_160676E90[];
extern "C" byte g_SampleLock_1634E13A8[];
extern "C" unsigned g_SampleIndex_1634DE4C4;
extern "C" Sample g_Samples_1634DE4E0[];
extern "C" __declspec(dllimport) byte* InterlockedPopEntrySList(void*);
extern "C" __declspec(dllimport) byte* InterlockedPushEntrySList(void*, void*);
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Packet* NextPacket_140265970(int, byte*, bool);
extern "C" Channel* FindChannel_140264920(int, Packet*);
extern "C" void ProcessPacket_1402630C0(Channel*, Packet*);

static FORCEINLINE byte* Allocate(size_t bytes)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator->methods->Allocate(allocator, bytes);
}

extern "C" {
static DECOMP_NOINLINE void Process_140265D60(int socket, Handler* handler, int header, bool active, void* = nullptr)
{
    if (g_Stop_14B37C972)
    {
        if (g_Reset_141739DB8->value)
            g_Stop_14B37C972 = false;
        return;
    }
    float start = float(Time_140466C00());
    byte* entry = InterlockedPopEntrySList(g_BufferPool_160676E90);
    if (!entry)
    {
        byte* raw = Allocate(0x40037);
        if (raw)
        {
            entry = reinterpret_cast<byte*>((reinterpret_cast<u64>(raw) + 23) & ~u64(15));
            reinterpret_cast<byte**>(entry)[-1] = raw;
        }
    }
    byte* buffer = reinterpret_cast<byte*>(reinterpret_cast<u64>(entry) + 16);
    if (!buffer)
        buffer = Allocate(0x40010);
    while (Packet* packet = NextPacket_140265970(socket, buffer, active))
    {
        if (*packet->data == header)
        {
            packet->SkipHeader();
            handler->methods->Receive(handler, packet);
        }
        else
        {
            if (Channel* channel = FindChannel_140264920(socket, packet))
                ProcessPacket_1402630C0(channel, packet);
            if (g_Stop_14B37C972)
                break;
        }
    }
    InterlockedPushEntrySList(g_BufferPool_160676E90, buffer - 16);
    float elapsed = float(Time_140466C00() - start);
    EnterCriticalSection(g_SampleLock_1634E13A8);
    g_Samples_1634DE4E0[g_SampleIndex_1634DE4C4].elapsed = elapsed;
    LeaveCriticalSection(g_SampleLock_1634E13A8);
}

// Other callers supply their own socket, handler and packet header.
__declspec(dllexport) DECOMP_NOINLINE void ProcessClientPackets(int socket, Handler* handler, int header, bool active)
{
    Process_140265D60(socket, handler, header, active);
}
}

extern "C" void Warning_140210590(int, const char*, ...);
extern "C" void Disconnect_14023CCA0(bool);

static FORCEINLINE void Mark(int line, bool active)
{
    g_Manager_14180A080.methods->Mark(&g_Manager_14180A080,
        "c:\\depot\\r5launch\\src\\engine\\client\\cl_main.cpp", line, active);
}
static FORCEINLINE bool Running()
{
    return !g_Paused_14180A1F0 && g_Running_14B37D969 && !g_Engine_141741310.methods->Paused(&g_Engine_141741310);
}
static FORCEINLINE bool TimedOut(Channel* channel)
{
    if (!channel || channel->timeout < 0.0f)
        return false;
    bool timedOut = g_Clock_14B37C838 > channel->lastReceived + channel->timeout;
    if (timedOut && g_CheckState_141807F28->value)
        timedOut = channel->state != 1;
    return timedOut;
}
}

// @decomp va=0x1402bdba0 symbol=ClientFrame_1402BDBA0 status=cleaned name=ClientFrame subsys=network
extern "C" DECOMP_NOINLINE void ClientFrame_1402BDBA0()
{
    g_Manager_14180A080.methods->Select(&g_Manager_14180A080, 0);
    Mark(492, false);
    if (g_Enabled_14173E938->value)
    {
        if (g_Flag_14173C018->value)
        {
            if (g_Last_1427D7C8C != g_Frame_14B37D06C - 1)
            {
                g_Flag_14173C018->methods->Set(g_Flag_14173C018, 0);
                return;
            }
        }
        else
        {
            g_Last_1427D7C8C = g_Frame_14B37D06C;
            return;
        }
    }
    Mark(497, true);
    if (g_State_14180A128 == 8 && g_Pending_14B37D96B)
        g_Engine_141741310.methods->Transition(&g_Engine_141741310, -1, 0);
    if (g_State_14180A128 == 9 && g_Pending_14B37D96B)
        g_Engine_141741310.methods->Transition(&g_Engine_141741310, 1, 0);
    if (Running())
    {
        g_Tick_141809DE0 = int(_mm_cvtsi128_si64(_mm_cvtsi64_si128(g_ClientTick_14180A1D4)));
        g_Time_141809DB0 = g_UseTicks_141822D48 ? g_Tick_141809DE0 * g_Interval_141740D60 : g_ClientTime_14180A140;
    }
    float delta = Running() ? g_ClientDelta_141822D58 : 0.0f;
    g_Delta_141809DD0 = delta;
    if (!g_Defer_141809088->value)
        Process_140265D60(0, reinterpret_cast<Handler*>(g_Client_14180A098), -1, true);
    if (g_State_14180A128 >= 2 && TimedOut(g_Channel_14180A0F0))
    {
        Warning_140210590(1, "#DISCONNECT_TIMEDOUT_NETCHAN");
        g_Engine_141741310.methods->Disconnect(&g_Engine_141741310);
        Disconnect_14023CCA0(true);
        return;
    }
    Mark(603, false);
}
