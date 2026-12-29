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
extern char g_ServerName_141860150[64], g_ServerAddress_141860194[45];
extern unsigned short g_Port_1418601C8;
extern int g_ServerType_141860190, g_ServerFlags_1418601C4, g_UpdateCount_14185FEFC, g_ChangeNum_14185FEF8;
char* CopyText_1411BD6D0(char*, const char*, size_t);
}

// @decomp va=0x1403326e0 symbol=UpdatePartyServerInfo_1403326E0 status=cleaned name=UpdatePartyServerInfo subsys=network
extern "C" DECOMP_NOINLINE void UpdatePartyServerInfo_1403326E0(const char* name, unsigned short port, const char* address, int type, int flags)
{
    if (g_Status_1418510E8 <= 0)
        return;
    CopyText_1411BD6D0(g_ServerName_141860150, name, 64);
    g_ServerName_141860150[63] = 0;
    g_Port_1418601C8 = port;
    CopyText_1411BD6D0(g_ServerAddress_141860194, address, 45);
    g_ServerAddress_141860194[44] = 0;
    g_ServerType_141860190 = type;
    g_ServerFlags_1418601C4 = flags;
    ++g_UpdateCount_14185FEFC;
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
    WriteFormField_140328590(&buffer, "trackingContext", "client:Party_UpdatePartyServerInfo");
    s64 value = g_ChangeNum_14185FEF8;
    Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_changeNum");
    Print_14047EEA0(&buffer, "%lld\r\n", value);
    if (g_Tracking_141871068->enabled)
        SendTracking_140327BC0(&buffer);
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
