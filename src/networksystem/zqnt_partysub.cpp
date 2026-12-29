#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);


struct ConVar { byte pad[108]; int enabled; };
extern "C" {
extern ConVar* g_Tracking_141871068;
extern int g_Status_1418510E8;
extern double g_LastKeepAlive_1418604A0;
extern bool g_Pending_1418512E8;
double Time_140466C00();
bool WriteFormField_140328590(Buffer*, const char*, const char*);
void Print_14047EEA0(Buffer*, const char*, ...);
void SendTracking_140327BC0(Buffer*);
}
}

extern "C" {
extern bool g_Subscribed_141846D74, g_Changed_141845E60, g_Refresh_141845E62, g_Queued_141845E63;
extern char g_Room_141846D7C[64], g_Prev_141846DBC[64], g_Tag_141846DFC[32];
extern int g_Handle_141846E1C, g_Phase_1418604B0;
char* CopyText_1411BD6D0(char*, const char*, size_t);
void AbortSearch_14032A670(int);
void Heartbeat_14034DE00(byte);
void UpdateParty_1403349B0();
void SetRegion_14032FAC0(const char*);
void Disconnect_140334430();
}

// @decomp va=0x1403345b0 symbol=SetPartySub_1403345B0 status=matched name=SetPartySub subsys=network
extern "C" DECOMP_NOINLINE void SetPartySub_1403345B0(const char* room)
{
    if (g_Tracking_141871068->enabled)
    {
        Buffer buffer;
        buffer.data = nullptr;
        buffer.capacity = 0;
        buffer.grow = 0;
        buffer.tabs = 0;
        buffer.getOverflow = GetOverflow_1401F9930;
        buffer.putOverflow = PutOverflow_14047F000;
        buffer.error = 0;
        buffer.flags = 5;
        buffer.swap = buffer.bigEndian = false;
        buffer.get = 0;
        buffer.put = 0;
        buffer.offset = 0;
        buffer.maxPut = -1;
        if (!PutOverflow_14047F000(&buffer, 1))
        {
            byte error;
            _addcarry_u8(0, buffer.error | 1, 0, &error);
            buffer.error = error & ~1;
        }
        else
            buffer.data[-buffer.offset] = 0;
        buffer.maxPut = 0;
        WriteFormField_140328590(&buffer, "trackingContext", "client:Community_SetPartySub");
        WriteFormField_140328590(&buffer, "t_roomName", room);
        WriteFormField_140328590(&buffer, "t_currentPartySubName", g_Room_141846D7C);
        if (g_Tracking_141871068->enabled)
            SendTracking_140327BC0(&buffer);
        if (buffer.grow >= 0 && buffer.data)
            Memory()->Free(buffer.data);

    }
    if (*room)
    {
        if (g_Subscribed_141846D74 && !strcmp(g_Room_141846D7C, room))
            return;
        g_Subscribed_141846D74 = true;
        g_Prev_141846DBC[0] = 0;
        g_Tag_141846DFC[0] = 0;
        CopyText_1411BD6D0(g_Room_141846D7C, room, 64);
        g_Room_141846D7C[63] = 0;
        AbortSearch_14032A670(g_Handle_141846E1C);
        g_Changed_141845E60 = true;
        Heartbeat_14034DE00(1);
        UpdateParty_1403349B0();
        g_Phase_1418604B0 = 1;
        g_Pending_1418512E8 = false;
        UpdateParty_1403349B0();
        SetRegion_14032FAC0(room);
    }
    else
    {
        Disconnect_140334430();
        UpdateParty_1403349B0();
        g_Queued_141845E63 = g_Refresh_141845E62 ? true : g_Queued_141845E63;
    }
}

