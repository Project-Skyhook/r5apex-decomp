// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

// --- Merged from zqnt_baseline.cpp ---
namespace src_m0 {
// Serializes server send tables and class infos into the baseline storage buffer.

namespace
{
struct Table;
struct Property
{
    int type;
    byte pad[0x70 - 4];
    Table* child;
    byte gap[16];
};
struct Table
{
    Property* props;
    int count;
    byte pad[0x500 - 12];
    byte flags;
    Table* next;
};
struct ServerClass
{
    const char* name;
    Table* table;
    ServerClass* next;
};
struct Game
{
    struct Methods
    {
        void* slots[12];
        ServerClass* (*GetAllClasses)(Game*);
    }* methods;
};
struct Writer
{
    void* data;
    int bytes, bits, position;
    bool overflow;
};
struct Storage
{
    void* data;
    size_t capacity;
    ptrdiff_t grow;
};

extern "C" {
extern Game* g_Game_141732048;
extern Writer g_Writer_1634DE420;
extern Storage g_Storage_1634DE440;
void EnsureByteCapacity_1401C78E0(Storage*, ptrdiff_t);
void WriteTable_14030BD30(Table*, Writer*, bool);
void WriteChildren_14030BE60(Table*, Writer*);
void WriteServerClasses_14030BED0(ServerClass*, Writer*);
void Warning_14022FAB0(const char*, ...);

static DECOMP_NOINLINE void CNetChan_SetTailFlag(Table* table, byte flag)
{
    for (Table* next = table->next; next; next = next->next)
        table = next;
    table->flags = (table->flags & 0xfd) | byte(flag * 2);
}

static DECOMP_NOINLINE void SendTable_ClearChangedFlags(Table* table);

static FORCEINLINE void Clear(Table* table)
{
    if (table->next)
        CNetChan_SetTailFlag(table->next, 0);
    else
        table->flags &= 0xfd;
    for (int i = 0; i < table->count; ++i)
        if (table->props[i].type == 10)
            SendTable_ClearChangedFlags(table->props[i].child);
}

static DECOMP_NOINLINE void SendTable_ClearChangedFlags(Table* table)
{
    if (table->next)
        CNetChan_SetTailFlag(table->next, 0);
    else
        table->flags &= 0xfd;
    for (int i = 0; i < table->count; ++i)
        if (table->props[i].type == 10)
            SendTable_ClearChangedFlags(table->props[i].child);
}
}
}

// @decomp va=0x140309240 symbol=CreateBaseline_140309240 status=cleaned name=SV_CreateBaseline subsys=network
extern "C" DECOMP_NOINLINE bool CreateBaseline_140309240()
{
    if (!g_Game_141732048)
        return false;
    ServerClass* classes = g_Game_141732048->methods->GetAllClasses(g_Game_141732048);
    EnsureByteCapacity_1401C78E0(&g_Storage_1634DE440, 0x40000);
    Writer& writer = g_Writer_1634DE420;
    size_t bytes = g_Storage_1634DE440.capacity & ~size_t(3);
    writer.data = g_Storage_1634DE440.data;
    writer.bytes = int(bytes);
    writer.position = 0;
    writer.overflow = false;
    writer.bits = int(bytes << 3);
    for (ServerClass* item = classes; item; item = item->next)
        Clear(item->table);
    for (ServerClass* item = classes; item; item = item->next)
        WriteTable_14030BD30(item->table, &writer, true);
    for (ServerClass* item = classes; item; item = item->next)
    {
        Table* table = item->table;
        WriteTable_14030BD30(table, &writer, false);
        for (int i = 0; i < table->count; ++i)
            if (table->props[i].type == 10)
                WriteChildren_14030BE60(table->props[i].child, &writer);
    }
    if (writer.overflow)
    {
        Warning_14022FAB0("SV_CreateBaseline: WriteSendTables overflow.\n");
        return false;
    }
    WriteServerClasses_14030BED0(classes, &writer);
    if (writer.overflow)
    {
        Warning_14022FAB0("SV_CreateBaseline: WriteClassInfos overflow.\n");
        return false;
    }
    return true;
}

extern "C" __declspec(dllexport) void SetTableFlag(Table* table, byte flag)
{
    CNetChan_SetTailFlag(table, flag);
}
} // namespace src_m0

// --- Merged from zqnt_chat.cpp ---
namespace src_m1 {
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
} // namespace src_m1

// --- Merged from zqnt_classes.cpp ---
namespace src_m2 {
// Network: deserializes an SVC_ClassInfo message from a bitstream reader.

static const u32 g_BitMasks_141314490[] = {
    0x0, 0x1, 0x3, 0x7, 0xf, 0x1f, 0x3f, 0x7f, 0xff,
    0x1ff, 0x3ff, 0x7ff, 0xfff, 0x1fff, 0x3fff, 0x7fff, 0xffff,
    0x1ffff, 0x3ffff, 0x7ffff, 0xfffff, 0x1fffff, 0x3fffff, 0x7fffff, 0xffffff,
    0x1ffffff, 0x3ffffff, 0x7ffffff, 0xfffffff, 0x1fffffff, 0x3fffffff, 0x7fffffff, 0xffffffff
};

struct MessageReader
{
    byte pad[8];
    bool overflow;
    byte reserved[7];
    s64 bitCount;
    int byteCount, reserved2;
    u32 word;
    int available;
    const u32* next;
    const u32* end;
    const u32* start;

    FORCEINLINE void Grab(bool immediate)
    {
        if (next == end)
        {
            available = 1;
            word = 0;
            ++next;
            if (immediate) overflow = true;
        }
        else if (next > end)
        {
            if (!overflow) overflow = true;
            word = 0;
        }
        else
            word = *next++;
    }

    FORCEINLINE int One()
    {
        int result = word & 1;
        if (--available == 0)
        {
            available = 32;
            Grab(false);
        }
        else
            word >>= 1;
        return result;
    }

    FORCEINLINE u32 Read(int bits)
    {
        if (available >= bits)
        {
            u32 result = word & g_BitMasks_141314490[bits];
            available -= bits;
            if (available)
                word >>= bits;
            else
            {
                available = 32;
                Grab(false);
            }
            return result;
        }
        else
        {
            u32 result = word;
            bits -= available;
            Grab(true);
            if (overflow)
                return 0;
            result |= (word & g_BitMasks_141314490[bits]) << available;
            available = 32 - bits;
            word >>= bits;
            return result;
        }
    }
};

extern "C" {
static DECOMP_NOINLINE bool BitRead_ReadString(MessageReader* reader, char* output, int capacity, bool, int* length)
{
    bool truncated = false;
    int count = 0;
    while (char c = char(reader->Read(8)))
    {
        if (count < capacity - 1)
            output[count++] = c;
        else
            truncated = true;
    }
    output[count] = 0;
    if (length)
        *length = count;
    return !reader->overflow && !truncated;
}

}

namespace
{
template<class T> struct Entries
{
    T* entries;
    s64 capacity, growSize;
    int count;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE s64 CalcCapacity(s64 current, s64 grow, s64 needed)
{
    if (grow)
    {
        s64 previous = needed - 1;
        return previous - previous % grow + grow;
    }
    if (!current)
        current = 1;
    while (current < needed)
        current *= 2;
    return current;
}

template<class T> static FORCEINLINE void Grow(Entries<T>& list, s64 needed)
{
    s64 grow = list.growSize;
    if (grow < 0)
        return;

    s64 capacity = CalcCapacity(list.capacity, grow, needed);
    if (capacity < needed)
    {
        if (!capacity && needed < 0)
            --capacity;
        else
            while (capacity < needed)
                capacity = (capacity + needed) / 2;
    }
    Allocator* cached = g_Allocator_14D40B538;
    list.capacity = capacity;
    _ReadWriteBarrier();
    T* current = list.entries;

    if (current)
    {
        T* memory = current;
        long long size = capacity;
        Allocator* allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)cached)));
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.capacity;
            memory = list.entries;
            g_Allocator_14D40B538 = allocator;
        }
        list.entries = (T*)allocator->Realloc(memory, size * sizeof(T));
    }
    else
    {
        unsigned long long size = capacity * sizeof(T);
        Allocator* allocator = cached;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.entries = (T*)allocator->Alloc(size);
    }
}

template<class T> static FORCEINLINE void Append(Entries<T>& list, const T& system)
{
    int index = list.count;
    u64 difference;
    _subborrow_u64(0, u64(s64(index + 1)), u64(list.capacity), &difference);
    s64 extra = s64(difference);
    if (extra > 0)
        Grow(list, index + 1);
    ++list.count;
    list.entries[index] = system;
}

struct ClassInfo { int index; char table[256], name[256]; };
struct Classes { byte header[32]; bool local; Entries<ClassInfo> entries; int total; };
}

// @decomp va=0x14035ac00 symbol=ReadClasses_14035AC00 status=cleaned name=SVC_ClassInfo::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool ReadClasses_14035AC00(Classes* msg, MessageReader* reader)
{
    msg->entries.count = 0;
    msg->total = short(reader->Read(16));
    if (msg->total <= 0) return false;
    msg->local = reader->One() != 0;
    if (msg->local) return !reader->overflow;
    {
        int width = 0;
        for (unsigned n = msg->total; n >>= 1;) ++width;
        ++width;
        for (int i = 0; i < msg->total; ++i)
        {
            ClassInfo entry;
            entry.index = reader->Read(width);
            BitRead_ReadString(reader, entry.name, 256, false, nullptr);
            BitRead_ReadString(reader, entry.table, 256, false, nullptr);
            Append(msg->entries, entry);
        }
    }
    return !reader->overflow;
}

// Keep the shared string reader callable with variable capacities and lengths.
extern "C" DECOMP_NOINLINE __declspec(dllexport) bool ReadClassString(MessageReader* reader, char* dest, int size, int* length)
{
    return BitRead_ReadString(reader, dest, size, false, length);
}
} // namespace src_m2

// --- Merged from zqnt_cmd.cpp ---
namespace src_m3 {
// Tokenizes and dispatches a client string command, ignoring demorestart and enforcing flags.

namespace
{
extern "C" {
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

}
struct Message { byte header[32]; const char* text; };
struct Client { byte header[8]; int slot; u16 user; };
struct Command
{
    int source, count;
    u64 offset;
    char text[1024];
    const char* args[64];
    FORCEINLINE const char* Name() const { return count > 0 ? args[0] : ""; }
};
struct ConsoleCommand
{
    struct Methods
    {
        void* reserved;
        bool (*IsCommand)(ConsoleCommand*);
        bool (*HasFlag)(ConsoleCommand*, int);
    }* methods;
};
struct Console
{
    struct Methods
    {
        void* reserved[14];
        ConsoleCommand* (*Find)(Console*, const char*);
    }* methods;
};
struct Game
{
    struct Methods
    {
        void* reserved[6];
        void (*CommandForUser)(Game*, int, Command*);
        void* gap[7];
        void (*SetClient)(Game*, int);
    }* methods;
};
struct Option { byte reserved[108]; int value; };
extern "C" {
extern const char* g_Commands_141300D00[];
extern Console* g_Console_14D40B348;
extern Option* g_override_1418450E8;
extern bool g_exempt_14B37B885;
extern Game* g_Game_14B383428;
void InitCommand_14046F570(Command*);
bool Tokenize_14046F5F0(Command*, const char*);
void Dispatch_14020E950(int, ConsoleCommand*, Command*);
void Execute_14020EB20(int, Command*, bool, int);
}
}

// @decomp va=0x140306450 symbol=ClientStringCommand_140306450 status=cleaned name=CClient::ProcessStringCmd subsys=network
extern "C" DECOMP_NOINLINE bool ClientStringCommand_140306450(Client* client, Message* msg)
{
    const char* text = msg->text;
    if (!text || !*text || !Compare_140466D30(text, "demorestart"))
        return true;
    Command args;
    InitCommand_14046F570(&args);
    args.source = -1;
    args.count = 0;
    args.offset = 0;
    args.text[0] = 0;
    if (!Tokenize_14046F5F0(&args, text) || !args.count)
        return true;
    {
        for (size_t i = 0; g_Commands_141300D00[i]; ++i)
        {
            if (!Compare_140466D30(args.Name(), g_Commands_141300D00[i]))
            {
                Execute_14020EB20(1, &args, false, client->slot);
                return true;
            }
        }
        ConsoleCommand* cmd = g_Console_14D40B348->methods->Find(g_Console_14D40B348, args.Name());
        if (cmd && cmd->methods->IsCommand(cmd) && cmd->methods->HasFlag(cmd, 4))
        {
            if (!cmd->methods->HasFlag(cmd, 0x4000) || g_override_1418450E8->value || g_exempt_14B37B885)
            {
                g_Game_14B383428->methods->SetClient(g_Game_14B383428, client->slot);
                Dispatch_14020E950(1, cmd, &args);
            }
        }
        else
            g_Game_14B383428->methods->CommandForUser(g_Game_14B383428, client->user, &args);
    }
    return true;
}
} // namespace src_m3
