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

struct Search
{
    int state;
    char text[64], detail[6][64];
};
struct Status
{
    bool active;
    char text[64], detail[6][64];
};
struct Party
{
    byte reserved[0x1a0a4];
    Status local;
    byte pad[0x1a378 - 0x1a0a4 - sizeof(Status)];
    Status server;
};

extern "C" {
extern Party g_Party_141845E60;
extern int g_UpdateCount_14185FEFC, g_ChangeNum_14185FEF8;
extern bool g_Leader_1418512E6;
char* CopyText_1411BD6D0(char*, const char*, size_t);
void ClearSearch_1401FE8E0();
}

// @decomp va=0x140332360 symbol=UpdatePartySearchStatus_140332360 status=cleaned name=UpdatePartySearchStatus subsys=network
extern "C" DECOMP_NOINLINE void UpdatePartySearchStatus_140332360(const Search* search)
{
    if (g_Status_1418510E8 <= 0)
        return;
    Status& local = g_Party_141845E60.local;
    Status& server = g_Party_141845E60.server;
    local.active = search->state != 0;
    CopyText_1411BD6D0(local.text, search->text, 64);
    local.text[63] = 0;
    auto* dest = local.detail;
    for (int i = 0; i < 6u; ++i, ++dest)
    {
        unsigned index;
        _addcarry_u32(0, i, 0, &index);
        i = int(index);
        CopyText_1411BD6D0(*dest, search->detail[i], 64);
        (*dest)[63] = 0;
    }
    if (!g_Leader_1418512E6)
        return;
    if (search->state == 6)
    {
        local.active = false;
        ClearSearch_1401FE8E0();
    }
    bool diff = strcmp(local.text, server.text) != 0;
    if (search->state == 2 && local.active == server.active && !diff)
        return;
    if (!local.active)
    {
        if (!server.active && !diff)
            return;
    }
    else if (local.active == server.active && !diff)
    {
        for (int i = 0; i < 6; ++i)
            if (strcmp(local.detail[i], server.detail[i]))
                goto changed;
        return;
    }
changed:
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
    WriteFormField_140328590(&buffer, "trackingContext", "client:Party_UpdatePartySearchStatus");
    s64 value = g_ChangeNum_14185FEF8;
    Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_changeNum");
    Print_14047EEA0(&buffer, "%lld\r\n", value);
    s64 localSearching = local.active;
    Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_localSearching");
    Print_14047EEA0(&buffer, "%lld\r\n", localSearching);
    s64 serverSearching = server.active;
    Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_serverSearching");
    Print_14047EEA0(&buffer, "%lld\r\n", serverSearching);
    WriteFormField_140328590(&buffer, "t_localStatusString", local.text);
    WriteFormField_140328590(&buffer, "t_serverStatusString", server.text);
    if (g_Tracking_141871068->enabled)
        SendTracking_140327BC0(&buffer);
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}

