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

// @decomp va=0x1403347e0 symbol=PartyCreated_1403347E0 status=matched name=PartyCreated subsys=network
extern "C" DECOMP_NOINLINE void PartyCreated_1403347E0(s64 value)
{
    if (value == 1)
    {
        g_Status_1418510E8 = int(value);
        g_LastKeepAlive_1418604A0 = Time_140466C00();
        g_Pending_1418512E8 = false;
    }
    if (!g_Tracking_141871068->enabled)
        return;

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
    WriteFormField_140328590(&buffer, "trackingContext", "client:Community_PartyCreated");
    Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_val");
    Print_14047EEA0(&buffer, "%lld\r\n", value);
    float last = float(g_LastKeepAlive_1418604A0);
    Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_lastKeepAliveTime");
    Print_14047EEA0(&buffer, "%f\r\n", last);
    if (g_Tracking_141871068->enabled)
        SendTracking_140327BC0(&buffer);
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
