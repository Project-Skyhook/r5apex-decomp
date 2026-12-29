// @decomp-ltcg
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


struct ConVar { byte pad[88]; const char* text; byte extra[12]; int enabled; };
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

namespace
{
struct Subscription
{
    bool active;
    int party;
    char name[64], modified[64], etag[32];
    int handle;
};
struct Slot { int handle; byte rest[0x574]; };
struct Transaction { void* request; int* state; };
// Unused argument slots in the shared request interface.
struct Unused {};
using Callback = void (*)();
extern "C" {
extern Subscription g_Subs_141846CC8[2];
extern Slot g_Slots_14C064494[];
extern Transaction g_Transactions_14C113490[];
extern int g_State_14180A128, g_Mode_141809DDC, g_Last_1418601CC, g_Change_14185FEF8;
extern bool g_Changed_141845E60, g_Leader_1418512E6;
extern ConVar *g_Read_141872758, *g_Party_141870708, *g_Chat_141870668;
extern int g_PartyFlags_1418706F8, g_ChatFlags_141870658;
int Format_14047CBE0(char*, size_t, const char*, ...);
void OnResponse_140329F50();
void Chatroom_SubmitRequest(int*, const char*, const char*, const char*, int, const char*, const void*, int, int, Callback, char*, char*, int, int);

static DECOMP_NOINLINE void Request_14032A310(int* handle, Unused, const char* host, Unused,
    const char* method, Unused, const char* path, int mode, const char* headers, const void* body,
    int length, int flags, Callback callback, char* modified, char* etag, int priority, Unused, int timeout)
{
    Chatroom_SubmitRequest(handle, host, method, path, mode, headers, body, length, flags, callback, modified, etag, priority, timeout);
}
}

// Keep the general request entry point available for callers with a body.
extern "C" __declspec(dllexport) DECOMP_NOINLINE void Chatroom_SubmitForm(int* handle, const char* host, const char* method,
    const char* path, int mode, const char* headers, const void* body, int length, int flags,
    Callback callback, char* modified, char* etag, int priority, int timeout)
{
    Request_14032A310(handle, {}, host, {}, method, {}, path, mode, headers, body, length, flags,
        callback, modified, etag, priority, {}, timeout);
}

static FORCEINLINE byte Ready(int handle)
{
    unsigned index = handle & 0xffff;
    if (index > 512 || g_Slots_14C064494[index].handle != handle)
        return true;
    Transaction* transaction = &g_Transactions_14C113490[index];
    if (!transaction)
        return true;
    byte ready;
    _addcarry_u8(0, *transaction->state == 2, 0, &ready);
    return ready;
}

static FORCEINLINE const char* Host(ConVar* var, int flags)
{
    if (flags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    return var->text ? var->text : "";
}
}

// @decomp va=0x140331570 symbol=ReadChatroomSubs_140331570 status=cleaned name=ReadChatroomSubs subsys=network
extern "C" DECOMP_NOINLINE void ReadChatroomSubs_140331570()
{
    byte playing = g_State_14180A128 >= 2 && g_Mode_141809DDC == 1;
    if (!g_Read_141872758->enabled && playing && !g_Changed_141845E60 &&
        (!g_Leader_1418512E6 || g_Change_14185FEF8 == g_Last_1418601CC))
        return;

    Subscription* it = g_Subs_141846CC8;
    for (size_t left = 2; left; ++it, --left)
    {
        Subscription& sub = *it;
        if (!sub.active)
            continue;
        byte ready = Ready(sub.handle);
        byte valid;
        _addcarry_u8(0, ready, 0, &valid);
        if (!valid)
            continue;
        char path[128], headers[128];
        const char* host;
        if (!sub.party)
        {
            if (!playing)
                continue;
            Format_14047CBE0(path, sizeof(path), "sub/%s?qt=sub&", sub.name);
            host = sub.name[0] == 'p' ? Host(g_Party_141870708, g_PartyFlags_1418706F8) :
                Host(g_Chat_141870668, g_ChatFlags_141870658);
        }
        else
        {
            Format_14047CBE0(path, sizeof(path), "party/%s?qt=party&", sub.name);
            host = Host(g_Party_141870708, g_PartyFlags_1418706F8);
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
                WriteFormField_140328590(&buffer, "trackingContext", "client:Communities_ReadChatroomSubs:party");
                WriteFormField_140328590(&buffer, "t_subName", sub.name);
                WriteFormField_140328590(&buffer, "t_lastModifiedTime", sub.modified);
                WriteFormField_140328590(&buffer, "t_etag", sub.etag);
                if (g_Tracking_141871068->enabled)
                    SendTracking_140327BC0(&buffer);
                if (buffer.grow >= 0 && buffer.data)
                    Memory()->Free(buffer.data);
            }
        }
        if (sub.modified[0])
            Format_14047CBE0(headers, sizeof(headers), "If-Modified-Since: %s\r\nIf-None-Match: %s\r\n", sub.modified, sub.etag);
        else
            Format_14047CBE0(headers, sizeof(headers), "", sub.modified);
        Request_14032A310(&sub.handle, {}, host, {}, "GET", {}, path, 1, headers,
            nullptr, 0, 0, OnResponse_140329F50, sub.modified, sub.etag, 0, {}, -1);
    }
}


