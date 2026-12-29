// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <malloc.h>
#include <cstring>

// --- Merged from c99a_dispatch_directory.cpp ---
namespace src_m0 {
// Dispatch directory and voice updates.

namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;

    template<class T>
    FORCEINLINE T Read()
    {
        if (read + sizeof(T) > u32(write))
        {
            read = write;
            return 0;
        }
        T value = *reinterpret_cast<T *>(data + read);
        read += sizeof(T);
        return value;
    }

    FORCEINLINE void ReadText(char *dest, int capacity)
    {
        int size = Read<short>();
        if (size < 0)
            return;
        int n = size; if (n > capacity) n = capacity;
        int pos = read;
        if (pos + n > write)
        {
            read = write;
            return;
        }
        memcpy(dest, data + pos, n);
        read = pos + n;
        if (n && n != size)
            read = pos + size;
    }
};
struct Setting { void **methods; };
extern "C"
{
extern char g_Expected_16710A7F8[64], g_Current_14C11DF1C[64];
extern int g_State_14C11DC50;
extern bool g_Enabled_141845E60, g_Ready_14C18A004, g_Dirty_141845E61;
extern byte g_Mode_14C18A006, g_Selected_14C18A007;
extern Setting *g_Setting_141875098;
char *CopyText_1411BD6D0(char *, const char *, size_t);
void UpdateDirectory_14034E570(Packet *);
void ReadVoicePacket_14034E7B0(Packet *);
void ResetDirectory_14034BFF0();
void SetActive_14034DE00(bool);
}
}

static FORCEINLINE bool SameName(const char *text)
{
    s64 left = 64;
    size_t i = 0;
    do
    {
        char ch = text[i];
        --left;
        if (ch != g_Expected_16710A7F8[i])
            return false;
        if (!ch)
            return true;
        ++i;
    } while (left > 0);
    return true;
}

// @decomp va=0x14034ea80 symbol=DispatchDirectory_14034EA80 status=cleaned name=DispatchDirectory subsys=network
extern "C" DECOMP_NOINLINE void DispatchDirectory_14034EA80(Packet *packet)
{
    for (int end = _mm_cvtsi128_si32(_mm_cvtsi32_si128(packet->write)); packet->read < end; end = _mm_cvtsi128_si32(_mm_cvtsi32_si128(packet->write)))
    {
        if (packet->Read<byte>() != 13)
            break;
        switch (packet->Read<byte>())
        {
        case 127:
        {
            char name[64];
            packet->ReadText(name, sizeof(name));
            if (SameName(name))
            {
                g_State_14C11DC50 = 2;
                CopyText_1411BD6D0(g_Current_14C11DF1C, name, 64);
                g_Current_14C11DF1C[63] = 0;
                g_Ready_14C18A004 = true;
                SetActive_14034DE00(g_Enabled_141845E60);
            }
            break;
        }
        case 128:
            UpdateDirectory_14034E570(packet);
            break;
        case 129:
            ReadVoicePacket_14034E7B0(packet);
            break;
        case 130:
            if (g_State_14C11DC50 > 1)
            {
                g_State_14C11DC50 = 1;
                ResetDirectory_14034BFF0();
            }
            break;
        case 136:
        {
            int selected = packet->Read<byte>();
            Setting *setting = g_Setting_141875098;
            reinterpret_cast<void (*)(Setting *, int)>(setting->methods[16])(setting, selected);
            g_Selected_14C18A007 = byte(selected);
            g_Dirty_141845E61 = true;
            byte mode = g_Mode_14C18A006;
            if (mode == selected) mode = 2;
            g_Mode_14C18A006 = byte(mode);
        }
        case 131: _ReadBarrier(); break;
        }
    }
}
} // namespace src_m0

// --- Merged from zqnt_bind.cpp ---
namespace src_m1 {
// Network: binds a send/recv property tree to an object instance.

namespace
{
struct Table;
struct Property
{
    byte reserved[0x68];
    byte *(*proxy)(Property *, byte *, byte *, int *, int);
    Table *child;
    u32 offset : 20;
};
struct Table
{
    byte header[16];
    Property *properties[148];
    int count;
    byte reserved[0x44];
    int index;
};
struct Binding
{
    bool active;
    byte *object;
    int id;
    Table *table;
};
}

// @decomp va=0x140339490 symbol=BindPropertyTree_140339490 status=cleaned name=BindPropertyTree subsys=network
extern "C" DECOMP_NOINLINE void BindPropertyTree_140339490(Binding *bindings, int client, Table *table, byte *object, int id)
{
    int index = table->index;
    bindings[index].object = object;
    bindings[index].table = table;
    bindings[index].active = true;
    bindings[index].id = id;
    for (int i = 0; i < table->count; ++i)
    {
        Property *prop = table->properties[i];
        Table *child = prop->child;
        byte *value = nullptr;
        int childId = id;
        if (object)
        {
            auto proxy = prop->proxy;
            value = proxy(prop, object, object + prop->offset, &childId, client);
        }
        BindPropertyTree_140339490(bindings, client, child, value, childId);
    }
}
} // namespace src_m1

// --- Merged from zqnt_bool.cpp ---
namespace src_m2 {
// Network: parses a boolean token (true/false) from a text parser.

namespace
{
struct Token
{
    int kind, length;
    union
    {
        char text[248];
        s64 integer;
        double real;
    };
};
struct Parser
{
    const byte *cursor, *start;
    void *input;
    const byte *savedCursor, *savedStart;
    byte reserved[24];
    unsigned flags;
    int pad;
    bool newline, savedNewline, first, savedFirst;
    byte state[12];
    int line, savedLine;
    byte tail[16];
    void *destination;
};
extern "C" bool Scan_140444130(Parser *, Token *);
static FORCEINLINE bool Read(Parser *p, Token &token)
{
    p->savedCursor = p->cursor;
    p->savedStart = p->start;
    p->savedLine = p->line;
    p->savedNewline = p->newline;
    p->savedFirst = p->first;
    if (!Scan_140444130(p, &token))
        return false;
    if ((p->flags & 0x100) && *p->cursor > ' ')
    {
        const byte *cursor = p->cursor;
        while (*cursor > ' ')
            ++cursor;
        p->cursor = cursor;
        unsigned length = unsigned(p->cursor - p->start);
        if (length < sizeof(token.text))
        {
            token.kind = 4;
            memcpy(token.text, p->start, length);
            token.text[length] = 0;
        }
        else
        {
            token.kind = 0;
            return false;
        }
    }
    return true;
}

static FORCEINLINE bool AtEnd(Parser *p)
{
    Token end;
    Read(p, end);
    int kind = end.kind;
    p->cursor = p->savedCursor;
    p->line = p->savedLine;
    p->newline = p->savedNewline;
    p->first = p->savedFirst;
    p->start = p->savedStart;
    p->savedCursor = nullptr;
    p->savedLine = 0;
    return kind == 1;
}
}

// @decomp va=0x140301a40 symbol=ParseBoolean_140301A40 status=cleaned name=ParseBoolean subsys=network
extern "C" DECOMP_NOINLINE bool ParseBoolean_140301A40(Parser *p)
{
    Token value;
    if (!Read(p, value) || !AtEnd(p))
        return false;
    if (value.kind == 6)
    {
        if (u64(value.integer) > 1)
            return false;
        *static_cast<int *>(p->destination) = int(value.integer);
        return true;
    }
    if (value.kind != 3)
        return false;
    if (!strcmp(value.text, "false"))
    {
        *static_cast<int *>(p->destination) = 0;
        return true;
    }
    if (!strcmp(value.text, "true"))
    {
        *static_cast<int *>(p->destination) = 1;
        return true;
    }
    return false;
}
} // namespace src_m2

// --- Merged from zqnt_client_state.cpp ---
namespace src_m3 {
// Network: server client limit, flags, and connected client accessors.

namespace
{
struct Client
{
    byte prefix[0x37c];
    bool flag37C;
    byte gap37D[12];
    bool flag389;
    byte gap38A[0x3b0 - 0x38a];
    int signon;
    byte gap3B4[12];
    int value;
    byte tail[0x4a4c0 - 0x3c4];
};

struct Server
{
    byte header[0x400];
    Client clients[128];
};

extern "C" Server g_Server_16073AE00;
extern "C" int g_MaxClients_16073B1BC;
extern "C" Client g_Clients_16073B200[];
}

// @decomp va=0x140314060 symbol=ClientLimit_140314060 status=cleaned name=ClientLimit subsys=network
extern "C" DECOMP_NOINLINE int ClientLimit_140314060(void*, int index)
{
    if (index < 1 || index > g_MaxClients_16073B1BC)
        return 0;
    return 64;
}

// @decomp va=0x140314fa0 symbol=ClientFlag389_140314FA0 status=cleaned name=ClientFlag389 subsys=network
extern "C" DECOMP_NOINLINE bool ClientFlag389_140314FA0(void*, int index)
{
    return g_Clients_16073B200[static_cast<ptrdiff_t>(index) - 1].flag389;
}

// @decomp va=0x140314fe0 symbol=ClientFlag37C_140314FE0 status=cleaned name=ClientFlag37C subsys=network
extern "C" DECOMP_NOINLINE bool ClientFlag37C_140314FE0(void*, int index)
{
    return g_Clients_16073B200[static_cast<ptrdiff_t>(index) - 1].flag37C;
}

// @decomp va=0x140315c60 symbol=ConnectedClientValue_140315C60 status=cleaned name=ConnectedClientValue subsys=network
extern "C" DECOMP_NOINLINE int ConnectedClientValue_140315C60(void*, int slot)
{
    const Client& client = g_Server_16073AE00.clients[slot];
    return client.signon >= 2 ? client.value : 0;
}
} // namespace src_m3

// --- Merged from zqnt_command.cpp ---
namespace src_m4 {
// Network: CVEngineServer::ServerCommand buffer append under critical section.

extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" byte g_CommandLock_15FA75EB8[];
extern "C" byte g_CommandBuffer_15FA851A8[];
extern "C" void Warning_140295820(const char*, ...);
extern "C" void InsertText_14046EDF0(void*, const char*, int, int);

// @decomp va=0x140314290 symbol=ServerCommand_140314290 status=cleaned name=CVEngineServer::ServerCommand subsys=network
extern "C" DECOMP_NOINLINE void ServerCommand_140314290(void*, const char* text)
{
    if (!text)
        Warning_140295820("ServerCommand with NULL string\n");

    size_t length = strlen(text);
    if (!length || (text[length - 1] != '\n' && text[length - 1] != ';'))
        return;

    EnterCriticalSection(g_CommandLock_15FA75EB8);
    InsertText_14046EDF0(g_CommandBuffer_15FA851A8, text, 0, -1);
    LeaveCriticalSection(g_CommandLock_15FA75EB8);
}
} // namespace src_m4

// --- Merged from zqnt_composite.cpp ---
namespace src_m5 {
// Network: destroys a composite network server object.

namespace {
struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct CUtlMemoryRaw
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CUtlVectorRaw
{
    CUtlMemoryRaw m_Memory; // +0x00
    s32           m_Size;   // +0x18
    u32           m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};


struct Channel
{
    byte pad[8];
    int active;
    byte reserved[0x108ac0-12];
    int handle;
};
struct Slot { byte storage[0x4a4c0]; };
struct Frame
{
    CUtlMemoryRaw memory;
    byte reserved[0xf840-24];
};
struct Server
{
    void* vtable;
    byte pad[0x108];
    CUtlMemoryRaw memory;
    byte gap[0x400-0x128];
    Slot slots[128];
    void* deltas;
    byte gap2[8];
    CUtlVectorRaw first;
    byte gap3[0x90];
    CUtlVectorRaw second;
    byte gap4[0x25351a0-0x25264e0];
    Frame frames[130];
    byte gap5[0x2da3608-0x2d16220];
    Channel* channel;
    byte gap6[0x30];
    CUtlMemoryRaw tail;
    byte gap7[0x2da65a8-0x2da3658];
    byte lock[40];
};
extern "C" {
extern byte g_ServerTable_141348E40[], g_BaseTable_141344D50[];
void ReleaseHandle_14045BF20(int, int, s64);
void Shutdown_140339CE0(Channel*);
struct Pool
{
    void* reserved;
    void (*release)(Pool*, Channel*);
};
extern Pool g_Pool_14171C180;
void DestroySnapshotDeltaArray_14030CDA0(void*);
extern void (*DeleteLock_1412969A0)(void*);
void NetCompositeObj_Dtor(Slot*);
}
}

// @decomp va=0x14030ca70 symbol=DestroyServer_14030CA70 status=cleaned name=DestroyServer subsys=network
extern "C" DECOMP_NOINLINE void DestroyServer_14030CA70(Server* self)
{
    self->vtable = g_ServerTable_141348E40;
    Channel* channel = self->channel;
    if (channel->active > 0)
    {
        if (channel->handle)
        {
            ReleaseHandle_14045BF20(channel->handle, 0, -1);
            channel->handle = 0;
        }
        Shutdown_140339CE0(self->channel);
    }
    if (self->channel)
        g_Pool_14171C180.release(&g_Pool_14171C180, self->channel);
    self->channel = nullptr;
    if (self->deltas)
    {
        DestroySnapshotDeltaArray_14030CDA0(self->deltas);
        self->deltas = nullptr;
    }
    DeleteLock_1412969A0(self->lock);
    self->tail.Purge();
    for (size_t i = 130; i; )
        self->frames[--i].memory.Purge();
    self->second.ClearAndPurge();
    self->first.ClearAndPurge();
    for (size_t i = 128; i; )
        NetCompositeObj_Dtor(&self->slots[--i]);
    self->memory.Purge();
    self->vtable = g_BaseTable_141344D50;
}
} // namespace src_m5

// --- Merged from zqnt_connect.cpp ---
namespace src_m6 {
// Network client connection setup.

namespace
{
struct Address
{
    u16 family, port;
    u32 ip, pad0, pad1;
};
struct AddressInfo
{
    int flags, family, type, protocol;
    size_t length;
    char *name;
    Address *address;
    AddressInfo *next;
};
struct ConVar
{
    byte pad[88];
    const char *text;
};
struct Connection
{
    int state;
    char host[128];
    u16 port;
    char name[64];
    char detail[512];
};
struct Session
{
    byte reserved[32];
    u64 start;
    byte data[0x99b8 - 40];
};
extern "C"
{
extern Session g_Session_14C18F080;
extern Connection g_Connection_14C11DC50;
extern int g_Socket_16710A2A4;
extern char g_Label_16710A748[36], g_Mode_14C18F028[24], g_Name_14C198A40[64];
extern int g_LabelFlags_141840588, g_ModeFlags_1418404E8;
extern ConVar *g_LabelVar_141840598, *g_ModeVar_1418404F8;
void Disconnect_14034DB20();
u32 Milliseconds_140466C70();
void BeginSession_14034C070();
int Format_14047CBE0(char *, int, const char *, ...);
char *CopyText_1411BD6D0(char *, const char *, size_t);
__declspec(dllimport) int getaddrinfo(const char *, const char *, const AddressInfo *, AddressInfo **);
__declspec(dllimport) void freeaddrinfo(AddressInfo *);
__declspec(dllimport) u16 htons(u16);
__declspec(dllimport) int connect(u64, const Address *, int);
}
static FORCEINLINE const char *Text(int flags, ConVar *const &var)
{
    if (flags & 0x1000)
        return "FCVAR_NEVER_AS_STRING";
    return var->text ? var->text : "";
}
}

// The resolver uses a caller stack slot as scratch storage. Its incoming value is ignored.
// @decomp va=0x14034d200 symbol=ConnectSession_14034D200 status=cleaned name=ConnectSession subsys=network
extern "C" DECOMP_NOINLINE int ConnectSession_14034D200(
    const char *host, u16 port, const char *name, const char *detail,
    AddressInfo *result = nullptr)
{
    if (g_Connection_14C11DC50.state >= 2)
        Disconnect_14034DB20();
    u32 start = Milliseconds_140466C70();
    memset(&g_Session_14C18F080, 0, sizeof(Session));
    g_Session_14C18F080.start = start;
    Address address = {};
    Format_14047CBE0(g_Label_16710A748, 36, Text(g_LabelFlags_141840588, g_LabelVar_141840598));
    CopyText_1411BD6D0(g_Mode_14C18F028, Text(g_ModeFlags_1418404E8, g_ModeVar_1418404F8), 24);
    g_Mode_14C18F028[23] = 0;
    result = nullptr;
    Format_14047CBE0(g_Name_14C198A40, 64, "%s", name);
    AddressInfo hints = {};
    hints.family = 2;
    hints.type = 2;
    hints.protocol = 17;
    if (getaddrinfo(host, nullptr, &hints, &result))
        return 0;
    address = *result->address;
    address.port = htons(port);
    freeaddrinfo(result);
    Connection &c = g_Connection_14C11DC50;
    c.state = 1;
    c.port = port;
    CopyText_1411BD6D0(c.host, host, sizeof(c.host));
    c.host[127] = 0;
    CopyText_1411BD6D0(c.name, name, sizeof(c.name));
    c.name[63] = 0;
    CopyText_1411BD6D0(c.detail, detail, sizeof(c.detail));
    c.detail[511] = 0;
    if (connect(g_Socket_16710A2A4, &address, sizeof(address)) < 0)
        return 0;
    BeginSession_14034C070();
    return 1;
}
} // namespace src_m6

// --- Merged from zqnt_contents.cpp ---
namespace src_m7 {
// Writes a base64-encoded multipart HTTP form-data contents field into a buffer.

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
};
}
extern "C" void Put_14047EC90(Buffer*, const void*, ptrdiff_t);
extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" const char* FindChar_14119E744(const char*, int);

extern "C" void Print_14047EEA0(Buffer*, const char*, ...);

namespace
{
static FORCEINLINE byte LastByte(Buffer* b)
{
    return (b->data - b->offset)[b->put - 1];
}

static FORCEINLINE void WriteMessage(Buffer* __restrict b, const char* text)
{
    if (!(b->flags & 1))
    {
        Put_14047EC90(b, text, strlen(text) + 1);
        return;
    }
    if (!(b->flags & 16) && b->tabs > 0)
    {
        if (b->put && LastByte(b) == '\n')
            Tabs_1401C7E70(b);
        while (const char* newline = FindChar_14119E744(text, '\n'))
        {
            Put_14047EC90(b, text, int(newline - text + 1));
            text = newline + 1;
            if (!*text)
                break;
            Tabs_1401C7E70(b);
        }
    }
    size_t length = strlen(text);
    if (length)
        Put_14047EC90(b, text, length);
}
}

extern "C" void ConvertExternalBuffer_140269550(Buffer*, ptrdiff_t);
extern "C" void EnsureByteCapacity_1401C78E0(Buffer*, ptrdiff_t);
extern "C" void Base64Encode_1403174E0(const void*, int, byte*);
extern "C" void AddNullTermination_14047F070(Buffer*, ptrdiff_t);

// @decomp va=0x140328300 symbol=WriteFormContents_140328300 status=cleaned name=WriteFormContents subsys=network
extern "C" DECOMP_NOINLINE bool WriteFormContents_140328300(Buffer* buffer, const char*, const void* data, int bytes)
{
    int length = ((bytes + 2) / 3) * 4;
    Print_14047EEA0(buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(buffer, "Content-Disposition: form-data; name=\"%s\"\r\n", "contents");
    Print_14047EEA0(buffer, "Content-Transfer-Encoding: base64\r\nContent-Type: application/octet-stream\r\n");
    Print_14047EEA0(buffer, "Content-Length: %u\r\n", length);
    WriteMessage(buffer, "\r\n");
    unsigned sum;
    _addcarry_u32(0, unsigned(buffer->put), length, &sum);
    ptrdiff_t size = int(sum);
    ptrdiff_t required = size + 1;
    if (buffer->grow < 0)
    {
        if ((buffer->flags & 2) && buffer->capacity < required)
            ConvertExternalBuffer_140269550(buffer, 0);
        else
            required = size;
    }
    EnsureByteCapacity_1401C78E0(buffer, required);
    u64 pos;
    _subborrow_u64(0, buffer->put, buffer->offset, &pos);
    Base64Encode_1403174E0(data, bytes, buffer->data + pos);
    u64 start = static_cast<volatile Buffer*>(buffer)->put;
    ptrdiff_t end = length + start;
    buffer->putOverflow(buffer, ~end);
    buffer->put = end;
    AddNullTermination_14047F070(buffer, end);
    WriteMessage(buffer, "\r\n");
    return true;
}
} // namespace src_m7

// --- Merged from zqnt_directoryentry.cpp ---
namespace src_m8 {
// Decode one member of the network directory.

namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;

    template<class T>
    FORCEINLINE T Read()
    {
        if (read + sizeof(T) > u32(write))
        {
            read = write;
            return 0;
        }
        T value = *reinterpret_cast<T *>(data + read);
        read += sizeof(T);
        return value;
    }

    FORCEINLINE void ReadText(char *dest, int capacity)
    {
        int size = Read<short>();
        if (size < 0)
            return;
        int n = size > capacity ? capacity : size;
        int pos = read;
        if (pos + n > write)
        {
            read = write;
            return;
        }
        memcpy(dest, data + pos, n);
        read = pos + n;
        if (n && n != size)
            read = pos + size;
    }
};
struct Member
{
    byte active;
    int reserved, group;
    char name[24];
    wchar_t display[24];
    byte pad[24];
    byte type;
    char label[36];
    bool flag, local, muted, blocked, friendStatus;
    int platform;
    u64 id, last;
    byte state;
    char tag[16];
    byte tail[23];
};
static_assert(sizeof(Member) == 216, "Member size");
struct Mute { u64 id; byte data[88]; };
extern "C"
{
extern char g_Label_16710A748[36];
extern byte g_Dirty_1418465C1;
extern bool g_Active_14C18A00C;
extern Mute *g_Mutes_1634F16F8;
extern size_t g_Count_1634F1700;
char *CopyText_1411BD6D0(char *, const char *, unsigned);
u64 ParseNumber_1411ADDDC(const char *, char **, int);
u64 ParseID_1411ADD28(const char *);
int FriendStatus_14032CD20(u64);
void SetActive_14034DE00(bool);
__declspec(dllimport) int MultiByteToWideChar(u32, u32, const char *, int, wchar_t *, int);
}
}

static FORCEINLINE bool IsMuted(u64 id)
{
    for (size_t i = 0; i < g_Count_1634F1700; ++i)
        if (id == g_Mutes_1634F16F8[i].id)
            return true;
    return false;
}

// @decomp va=0x14034e140 symbol=ReadEntry_14034E140 status=cleaned name=ReadEntry subsys=network
extern "C" DECOMP_NOINLINE void ReadEntry_14034E140(int scratch, Packet *packet, Member *member)
{
    char label[36], name[24], tag[16];
    packet->ReadText(label, sizeof(label));
    *reinterpret_cast<byte *>(&scratch) = packet->Read<byte>();
    packet->ReadText(name, sizeof(name));
    int platform = packet->Read<byte>();
    bool flag = packet->Read<byte>() != 0;
    bool blocked = packet->Read<byte>() != 0;
    int group = packet->Read<byte>();
    char *out = tag;
    while (packet->read != packet->write)
    {
        char ch = packet->Read<char>();
        if (out - tag < 16)
            *out++ = ch;
        if (!ch)
            break;
    }
    byte state = packet->Read<byte>();
    if (packet->read >= packet->write)
        return;
    member->type = *reinterpret_cast<volatile byte *>(&scratch);
    char *labelDest = member->label;
    CopyText_1411BD6D0(labelDest, label, 36);
    labelDest[35] = 0;
    member->id = ParseNumber_1411ADDDC(label, nullptr, 0);
    char *nameDest = member->name;
    CopyText_1411BD6D0(nameDest, name, 24);
    nameDest[23] = 0;
    member->local = strcmp(labelDest, g_Label_16710A748) == 0;
    member->friendStatus = FriendStatus_14032CD20(ParseID_1411ADD28(labelDest)) == 1;
    u64 one;
    _addcarry_u64(0, 1, 0, &one);
    member->flag = flag;
    member->blocked = blocked;
    if (member->group != group)
        g_Dirty_1418465C1 = true;
    member->active = byte(one);
    member->group = group;
    member->last = 0;
    member->platform = platform;
    u64 dest;
    _addcarry_u64(0, u64(member), 0, &dest);
    CopyText_1411BD6D0(reinterpret_cast<Member *>(dest)->tag, tag, one + 15);
    member->tag[15] = 0;
    member->state = state;
    wchar_t *displayDest = member->display;
    const char *text = member->name;
    if (text)
    {
        displayDest[0] = 0;
        MultiByteToWideChar(65001, 0, text, -1, displayDest, 24);
        displayDest[23] = 0;
    }
    member->muted = IsMuted(member->id);
    if (member->local && g_Active_14C18A00C && member->group)
        SetActive_14034DE00(g_Active_14C18A00C);
}
} // namespace src_m8

// --- Merged from zqnt_form.cpp ---
namespace src_m9 {
// Writes a plain multipart HTTP form-data field into a buffer, warning on boundary collisions.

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
};
}
extern "C" void Put_14047EC90(Buffer*, const void*, ptrdiff_t);
extern "C" void Tabs_1401C7E70(Buffer*);
extern "C" const char* FindChar_14119E744(const char*, int);

extern "C" const char* FindText_14119E548(const char*, const char*);
extern "C" void Warning_140464C60(const char*, ...);
extern "C" void Print_14047EEA0(Buffer*, const char*, ...);

namespace
{
static FORCEINLINE byte LastByte(Buffer* b)
{
    return (b->data - b->offset)[b->put - 1];
}

static FORCEINLINE void WriteMessage(Buffer* __restrict b, const char* text)
{
    if (!(b->flags & 1))
    {
        Put_14047EC90(b, text, strlen(text) + 1);
        return;
    }
    if (!(b->flags & 16) && b->tabs > 0)
    {
        if (b->put && LastByte(b) == '\n')
            Tabs_1401C7E70(b);
        while (const char* newline = FindChar_14119E744(text, '\n'))
        {
            Put_14047EC90(b, text, int(newline - text + 1));
            text = newline + 1;
            if (!*text)
                break;
            Tabs_1401C7E70(b);
        }
    }
    size_t length = strlen(text);
    if (length)
        Put_14047EC90(b, text, length);
}
}

// @decomp va=0x140328590 symbol=WriteFormField_140328590 status=cleaned name=WriteFormField subsys=network
extern "C" DECOMP_NOINLINE bool WriteFormField_140328590(Buffer* buffer, const char* name, const char* value)
{
    int length = int(strlen(value));
    if (FindText_14119E548(value, "------------0xKhTmLbOuNdArY"))
        Warning_140464C60("Incredibly unlikely thing just happened! Not sending http request.");
    Print_14047EEA0(buffer, "--------------0xKhTmLbOuNdArY\r\n");
    Print_14047EEA0(buffer, "Content-Disposition: form-data; name=\"%s\"\r\n", name);
    Print_14047EEA0(buffer, "Content-Length: %u\r\n", length);
    WriteMessage(buffer, "\r\n");
    Put_14047EC90(buffer, value, length);
    WriteMessage(buffer, "\r\n");
    return true;
}
} // namespace src_m9

// --- Merged from zqnt_fragmentheader.cpp ---
namespace src_m10 {
// Network session fragment header.


namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;

    template<class T>
    FORCEINLINE void Append(const T &value)
    {
        if (write + int(sizeof(T)) < 0x5140)
        {
            *reinterpret_cast<T *>(data + write) = value;
            write += sizeof(T);
        }
    }
};
extern "C"
{
extern char g_Label_16710A748[36];
extern u64 g_Session_14C18F020;
extern int g_Sequence_14C18F084, g_First_14C18F088, g_Second_14C18F08C;
extern int g_Update_14C18F094, g_Sent_14C18F0C4;
extern s64 g_LastUpdate_14C18F0B0;
extern int g_Ack_14C194220, g_AckBits_14C194228;
}
}

// @decomp va=0x14034cb90 symbol=WriteFragmentHeader_14034CB90 status=cleaned name=WriteFragmentHeader subsys=network
extern "C" DECOMP_NOINLINE void WriteFragmentHeader_14034CB90(
    void *, Packet *packet, void *, int, byte type, int index, s64 count, s64 now)
{
    packet->Append(byte(7));
    packet->Append(type);
    if (type == 3)
    {
        int length = int(strlen(g_Label_16710A748)) + 1;
        if (packet->write + (length + 2) < 0x5140)
        {
            packet->Append(u16(length));
            memcpy(packet->data + packet->write, g_Label_16710A748, length);
            packet->write += length;
        }
    }
    else
        packet->Append(g_Session_14C18F020);

    int offset = packet->write;
    byte flags = 0;
    if (!index)
    {
        if (!g_First_14C18F088 || !g_Second_14C18F08C)
            flags = 1;
        if (now - g_LastUpdate_14C18F0B0 > 1000)
        {
            g_LastUpdate_14C18F0B0 = now;
            flags |= 2;
            offset = packet->write;
        }
    }
    if (offset + 1 < 0x5140)
    {
        packet->data[offset] = flags;
        ++packet->write;
    }
    packet->Append(g_Sequence_14C18F084);
    packet->Append(byte((((count - 1) & 15) << 4) | index));
    packet->Append(g_Ack_14C194220);
    packet->Append(g_AckBits_14C194228);
    if (flags & 2)
        packet->Append(g_Update_14C18F094);
    ++g_Sent_14C18F0C4;
}
} // namespace src_m10

// --- Merged from zqnt_huff.cpp ---
namespace src_m11 {
// Network: loads Huffman coding tables from net_prophuff.dat.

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
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);


struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};
struct Node { u64 weight; Node* left; Node* right; };
struct Frequency { unsigned index; u64 weight; };

extern "C" {
extern Node* g_Root_14C198A80;
extern void* g_Codes_14C198A88;
extern FileSystem* g_FS_14D40B390;
void DestroyTree_140350A20(Node*);
Node* BuildTree_140350610(Frequency*);
}

static FORCEINLINE void Release(void* memory)
{
    Memory()->Free(memory);
}
}

// @decomp va=0x140350a70 symbol=LoadPropHuffman_140350A70 status=cleaned name=LoadPropHuffman subsys=network
extern "C" DECOMP_NOINLINE void LoadPropHuffman_140350A70()
{
    u64 counts[2048] = {};
    Node* root = g_Root_14C198A80;
    if (root)
    {
        if (root->left)
        {
            DestroyTree_140350A20(root->left);
            DestroyTree_140350A20(root->right);
        }
        Release(root);
    }
    if (g_Codes_14C198A88)
        Release(g_Codes_14C198A88);

    Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 8;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D40B390 + 1;
    if (fs->table->Read(fs, "net_prophuff.dat", nullptr, &buffer, 0, 0, nullptr))
    {
        if (buffer.maxPut - buffer.get >= sizeof(counts))
            memcpy(counts, buffer.data, sizeof(counts));
        auto* freq = static_cast<Frequency*>(_alloca(sizeof(Frequency) * 2048));
        auto* item = freq;
        for (unsigned i = 0; i < 2048; i += 8)
        {
            // The third weight anchors each batch of eight symbols.
            const auto* source = counts + i + 2;
            item[0].index = i;
            item[0].weight = source[-2];
            item[1].index = i + 1;
            item[1].weight = source[-1];
            item[2].index = i + 2;
            item[2].weight = source[0];
            item[3].index = i + 3;
            item[3].weight = source[1];
            item[4].index = i + 4;
            item[4].weight = source[2];
            item[5].index = i + 5;
            item[5].weight = source[3];
            item[6].index = i + 6;
            item[6].weight = source[4];
            item[7].index = i + 7;
            item[7].weight = source[5];
            item += 8;
        }
        g_Root_14C198A80 = BuildTree_140350610(freq);
    }
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
}
} // namespace src_m11

// --- Merged from zqnt_list.cpp ---
namespace src_m12 {
// Parses a list of string IDs and dispatches a worker thread to process them when online.

namespace
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
}



struct Request
{
    u64 owner;
    u64* ids;
    size_t count;
};
extern "C" {
extern bool g_Ready_1634F1690;
extern int g_ErrorLevel_1634F16A8;
extern u64 g_Owner_1634F16B0;
extern bool g_Enabled_1634F1695;
extern int g_Mode_141809DDC;
extern byte g_Status_1634F30D8;
extern byte g_Status_1634F31D8;
extern int g_State_14180A128;
extern bool g_Active_1634F3FA4;
u64 ParseNumber_1411ADDDC(const char*, char**, int);
unsigned ProcessList_14032F840(Request*);
void* StartThread_140463010(unsigned (*)(Request*), Request*, size_t);
}
}

// @decomp va=0x14032f8d0 symbol=QueueIdList_14032F8D0 status=cleaned name=QueueIdList subsys=network
extern "C" DECOMP_NOINLINE bool QueueIdList_14032F8D0(const char* const* strings, int count)
{
    if (g_Ready_1634F1690 && !g_ErrorLevel_1634F16A8 && g_Owner_1634F16B0 && g_Enabled_1634F1695 &&
        (g_Mode_141809DDC != 1 || (g_Status_1634F30D8 && g_Status_1634F31D8)) &&
        g_State_14180A128 == 8 && (g_Mode_141809DDC == 1 || g_Mode_141809DDC == 2) && g_Active_1634F3FA4)
    {
        EnsureAllocator();
        Request* request = static_cast<Request*>(g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, sizeof(Request)));
        if (request)
        {
            request->owner = g_Owner_1634F16B0;
            request->count = count;
            EnsureAllocator();
            request->ids = static_cast<u64*>(g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, sizeof(u64) * count));
            if (request->ids)
            {
                for (int i = 0; i < count; ++i)
                    request->ids[i] = ParseNumber_1411ADDDC(strings[i], nullptr, 0);
                StartThread_140463010(ProcessList_14032F840, request, 0x40000);
            }
            else
            {
                EnsureAllocator();
                g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, request);
            }
        }
        return true;
    }
    return false;
}
} // namespace src_m12

// --- Merged from zqnt_lookup.cpp ---
namespace src_m13 {
// Network: looks up an object index inside a network hash map.

namespace
{
struct Entry
{
    void *key;
    byte value;
};
struct MapNode
{
    int left, right, parent, color;
    Entry entry;
};
struct Map
{
    bool (*less)(const Entry *, const Entry *);
    MapNode *nodes;
    size_t capacity, grow;
    int root;
    byte state[20];
};
static_assert(sizeof(Map) == 0x38, "Map layout");
extern "C" MapNode *GetNode_140363290(Map *, int);
}

// @decomp va=0x14035d930 symbol=LookupObjectIndex_14035D930 status=cleaned name=LookupObjectIndex subsys=network
extern "C" DECOMP_NOINLINE bool LookupObjectIndex_14035D930(Map *maps, size_t *table, void *object, size_t *out)
{
    Map *map = &maps[table[1] + 0x2da8];
    if (object)
    {
        Entry key;
        key.key = object;
        int i = map->root;
        while (i != -1)
        {
            if (map->less(&key, &map->nodes[i].entry))
                i = GetNode_140363290(map, i)->left;
            else if (map->less(&map->nodes[i].entry, &key))
                i = GetNode_140363290(map, i)->right;
            else
                break;
        }
        if (i != -1)
        {
            *out = map->nodes[i].entry.value;
            return true;
        }
    }
    return false;
}
} // namespace src_m13

// --- Merged from zqnt_model_tree_insert.cpp ---
namespace src_m14 {
// Network: inserts a 72-byte node into the model red-black tree.

namespace
{
struct TreeNodeData
{
    u16 key;
    byte padding[6];
    volatile u64 storage;
    volatile u64 capacity;
    volatile u64 growth;
    volatile u64 comparator;
    volatile u16 root;
    volatile u16 count;
    volatile u16 free;
    u16 last;
    volatile u64 elements;
};

struct TreeNode
{
    union
    {
        u32 children;
        struct
        {
            u16 left;
            u16 right;
        };
    };
    u16 parent;
    u16 color;
    TreeNodeData data;
    byte padding[8];
};

struct ModelTree
{
    bool (*less)(const TreeNodeData*, const TreeNodeData*);
    TreeNode* nodes;
    s64 capacity;
    s64 grow;
    u16 root;
    u16 count;
};

extern "C" TreeNode* TreeLinks_1402CE560(ModelTree*, u16);
extern "C" u16 AllocateShortTreeNode72_1402CE360(ModelTree*);
extern "C" void BalanceTreeInsertion_1402CF260(ModelTree*, u16);

template <typename T>
__forceinline void Exchange(volatile T& a, volatile T& b)
{
    const T temporary = a;
    const T replacement = b;
    b = temporary;
    a = replacement;
}
}

// @decomp va=0x1402cdbb0 symbol=InsertModelTreeNode_1402CDBB0 status=cleaned name=InsertModelTreeNode subsys=network
extern "C" DECOMP_NOINLINE u16 InsertModelTreeNode_1402CDBB0(ModelTree* tree, TreeNodeData* data)
{
    constexpr u16 invalid = 0xffff;
    u16 parent = invalid;
    bool left = false;
    for (u16 child = tree->root; child != invalid;)
    {
        parent = child;
        const bool isLess = tree->less(data, &tree->nodes[child].data);
        auto* node = TreeLinks_1402CE560(tree, child);
        if (isLess)
        {
            child = node->left;
            left = true;
        }
        else
        {
            child = node->right;
            left = false;
        }
    }

    const u16 index = AllocateShortTreeNode72_1402CE360(tree);
    auto* node = &tree->nodes[index];
    node->parent = parent;
    node->children = ~0u;
    node->color = 0;
    if (parent != invalid)
    {
        if (left)
            tree->nodes[parent].left = index;
        else
            tree->nodes[parent].right = index;
    }
    else
        tree->root = index;
    BalanceTreeInsertion_1402CF260(tree, index);
    ++tree->count;

    auto& value = tree->nodes[index].data;
    value.key = data->key;
    value.storage = 0;
    value.capacity = 0;
    value.growth = 0;
    value.comparator = 0;
    value.elements = value.capacity;
    *reinterpret_cast<volatile u32*>(&value.root) = invalid;
    *reinterpret_cast<volatile u32*>(&value.free) = ~0u;

    Exchange(value.comparator, data->comparator);
    Exchange(value.capacity, data->capacity);
    Exchange(value.growth, data->growth);
    const auto oldStorage = value.storage;
    const auto newStorage = data->storage;
    data->storage = oldStorage;
    value.storage = newStorage;
    Exchange(value.root, data->root);
    Exchange(value.count, data->count);
    Exchange(value.free, data->free);
    Exchange(value.elements, data->elements);
    const u16 replacement = value.last;
    const u16 last = static_cast<volatile TreeNodeData*>(data)->last;
    static_cast<volatile TreeNodeData*>(data)->last = replacement;
    value.last = last;
    return index;
}
} // namespace src_m14

// --- Merged from zqnt_offers.cpp ---
namespace src_m15 {
namespace
{

struct CommandLine
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual const char* CheckParm(const char*, const char**);
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual int FindParm(const char*);
};
struct Setting { byte pad[108]; int enabled; };
using OptionCallback = int (*)(void*, const char**, void*, int);
using ReadCallback = int (*)(void*, void*, size_t, size_t, int);
extern "C" {
extern int g_ErrorLevel_1634F16A8;
extern bool g_Ready_1634F1695, g_Enabled_1634F1696, g_Request_1634F1693, g_Available_1634F1692;
extern byte g_Option0_1634F1697, g_Option1_1634F1698, g_Option2_1634F1699, g_Option3_1634F169A;
extern bool g_HasCommandLine_167208B0D;
extern CommandLine g_CommandLine_141F07600;
extern Setting* g_Metrics_141871D58;
extern u64 g_Owner_1634F16B0;
void QueryReady_1410A2B60(byte*);
int OnConfig_14032EDE0(void*, const char**, void*, int);
void QueryOption_1410A2EE0(int, OptionCallback, void*);
void QuerySetting_1410A2DA0(int, OptionCallback, void*);
void Prepare_14032C870();
int ReadProgress_1403308D0(void*, void*, size_t, size_t, int);
int RefreshRecords_14032C920(void*, void*, size_t, size_t, int);
int RefreshRecordTable_14032CA20(void*, void*, size_t, size_t, int);
int QueryOffers_1410A3550(u64, const char**, size_t, const char**, size_t, ReadCallback, void*, int, void**);
void SubmitMetric_140234980(const char*, ...);
void QueryRecords_1410A3240(u64, ReadCallback, void*, int, void**);
void QueryTable_1410A34A0(u64, ReadCallback, void*, int, void**);
void Refresh_14034D450();
}
}

// @decomp va=0x140330000 symbol=RefreshOffers_140330000 status=cleaned name=RefreshOffers subsys=network
extern "C" DECOMP_NOINLINE bool RefreshOffers_140330000()
{
    if (g_ErrorLevel_1634F16A8)
        return false;
    if (!g_Ready_1634F1695)
        return false;
    if (!g_Enabled_1634F1696)
        return false;
    if (g_Request_1634F1693)
    {
        {
            byte available = 0;
            QueryReady_1410A2B60(&available);
            g_Request_1634F1693 = false;
            g_Available_1634F1692 = available != 0;
        }
        if (g_Available_1634F1692)
        {
            QueryOption_1410A2EE0(2, OnConfig_14032EDE0, &g_Option2_1634F1699);
            QueryOption_1410A2EE0(3, OnConfig_14032EDE0, &g_Option3_1634F169A);
            QuerySetting_1410A2DA0(0, OnConfig_14032EDE0, &g_Option0_1634F1697);
            QuerySetting_1410A2DA0(2, OnConfig_14032EDE0, &g_Option1_1634F1698);
            Prepare_14032C870();
            union { const char* offer; void* handle; };
            offer = "Origin.CTY.50.0000081";
            int error = QueryOffers_1410A3550(g_Owner_1634F16B0, &offer, 1, nullptr, 0,
                ReadProgress_1403308D0, nullptr, 10000, nullptr);
            if (error)
            {
                CommandLine* cmd = !g_HasCommandLine_167208B0D ? nullptr : &g_CommandLine_141F07600;
                cmd->FindParm("-noorigin");
                Setting* __restrict metrics = g_Metrics_141871D58;
                g_ErrorLevel_1634F16A8 = error;
                if (metrics->enabled)
                    SubmitMetric_140234980("s_origin.errorLevel.%s.%d:1|c\n", "OriginQueryOffers", error);
            }
            QueryRecords_1410A3240(g_Owner_1634F16B0, RefreshRecords_14032C920, nullptr, 10000, &handle);
            QueryTable_1410A34A0(g_Owner_1634F16B0, RefreshRecordTable_14032CA20, nullptr, 10000, &handle);
            Refresh_14034D450();
        }
    }
    return g_Available_1634F1692;
}
} // namespace src_m15

// --- Merged from zqnt_parse.cpp ---
namespace src_m16 {
// Network: implements ParseInteger, ParseFloat.

namespace
{
struct Token
{
    int kind, length;
    union
    {
        char text[248];
        s64 integer;
        double real;
    };
};
struct Parser
{
    const byte *cursor, *start;
    void *input;
    const byte *savedCursor, *savedStart;
    byte reserved[24];
    unsigned flags;
    int pad;
    bool newline, savedNewline, first, savedFirst;
    byte state[12];
    int line, savedLine;
    byte tail[16];
    void *destination;
};
extern "C" bool Scan_140444130(Parser *, Token *);
extern "C" bool ExpectedToken_140444710(Parser *, const char *);
extern "C" const char *g_Integer_1413136B0, *g_Real_1413136B8;

static FORCEINLINE bool Read(Parser *p, Token &token)
{
    p->savedCursor = p->cursor;
    p->savedStart = p->start;
    p->savedLine = p->line;
    p->savedNewline = p->newline;
    p->savedFirst = p->first;
    if (!Scan_140444130(p, &token))
        return false;
    if ((p->flags & 0x100) && *p->cursor > ' ')
    {
        const byte *cursor = p->cursor;
        while (*cursor > ' ')
            ++cursor;
        p->cursor = cursor;
        unsigned length = unsigned(p->cursor - p->start);
        if (length < sizeof(token.text))
        {
            token.kind = 4;
            memcpy(token.text, p->start, length);
            token.text[length] = 0;
        }
        else
        {
            token.kind = 0;
            return false;
        }
    }
    return true;
}

static FORCEINLINE bool AtEnd(Parser *p)
{
    Token end;
    Read(p, end);
    int kind = end.kind;
    p->cursor = p->savedCursor;
    p->line = p->savedLine;
    p->newline = p->savedNewline;
    p->first = p->savedFirst;
    p->start = p->savedStart;
    p->savedCursor = nullptr;
    p->savedLine = 0;
    return kind == 1;
}
}

// @decomp va=0x140301c90 symbol=ParseInteger_140301C90 status=cleaned name=ParseInteger subsys=network
extern "C" DECOMP_NOINLINE bool ParseInteger_140301C90(Parser *p)
{
    Token value;
    p->first = true;
    if (!Read(p, value))
        return false;
    p = reinterpret_cast<Parser *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(p))));
    if (value.kind != 6 && !ExpectedToken_140444710(p, g_Integer_1413136B0))
        return false;
    if (!AtEnd(p))
        return false;
    int result = int(value.integer);
    if (result != value.integer)
        return false;
    *static_cast<int *>(p->destination) = result;
    return true;
}

// @decomp va=0x140301e50 symbol=ParseFloat_140301E50 status=cleaned name=ParseFloat subsys=network
extern "C" DECOMP_NOINLINE bool ParseFloat_140301E50(Parser *p)
{
    Token value;
    p->first = true;
    if (!Read(p, value))
        return false;
    if (value.kind != 7)
    {
        if (value.kind == 6)
        {
            value.real = double(value.integer);
            value.kind = 7;
        }
        else if (!ExpectedToken_140444710(p, g_Real_1413136B8))
            return false;
    }
    if (!AtEnd(p))
        return false;
    *static_cast<float *>(p->destination) = float(value.real);
    return true;
}
} // namespace src_m16

// --- Merged from zqnt_party.cpp ---
namespace src_m17 {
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

// @decomp va=0x1403347e0 symbol=PartyCreated_1403347E0 status=cleaned name=PartyCreated subsys=network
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
} // namespace src_m17

// --- Merged from zqnt_partylist.cpp ---
namespace src_m18 {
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


struct ConVar
{
    struct Methods
    {
        void* pad[14];
        void (*SetText)(ConVar*, const char*);
        void* reserved;
        void (*SetInt)(ConVar*, int);
    }* methods;
    byte pad[80];
    const char* text;
    byte tail[12];
    int enabled;
};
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
extern ConVar *g_Private_14173D868, *g_Minimum_1418722F8, *g_Playlist_14173E118, *g_Reset_14173E758, *g_Refresh_141736478;
extern char g_Name_14186010C[64];
extern int g_UpdateCount_14185FEFC, g_ChangeNum_14185FEF8, g_PlaylistChanges_14185FF00;
extern int g_Size_1418600C8, g_Flags_14173E108, g_State_14180A128, g_Mode_14180A380;
extern bool g_Ready_1418512EA;
char* CopyText_1411BD6D0(char*, const char*, size_t);
byte PrivateSize_140279B60(const char*);
int PlaylistSize_140331F50(const char*);
const char* CurrentName_140245D50();
void Refresh_1402014C0(const char*, bool);
}

// @decomp va=0x140332070 symbol=UpdatePartyPlaylist_140332070 status=cleaned name=UpdatePartyPlaylist subsys=network
extern "C" DECOMP_NOINLINE void UpdatePartyPlaylist_140332070(const char* playlist)
{
    if (g_Status_1418510E8 > 0)
    {
        if (*playlist && !strcmp(g_Name_14186010C, "private_match") && g_Private_14173D868->enabled)
            return;
        if (!strcmp(playlist, "private_match"))
        {
            byte minimum = byte(static_cast<volatile ConVar*>(g_Minimum_1418722F8)->enabled);
            byte size = PrivateSize_140279B60(playlist);
            g_Size_1418600C8 = minimum < size ? size : minimum;
            _ReadWriteBarrier();
        }
        else
        {
            int minimum = static_cast<volatile ConVar*>(g_Minimum_1418722F8)->enabled;
            int size = PlaylistSize_140331F50(playlist);
            g_Size_1418600C8 = minimum < size ? size : minimum;
        }
        CopyText_1411BD6D0(g_Name_14186010C, playlist, 64);
        g_Name_14186010C[63] = 0;
        ++g_UpdateCount_14185FEFC;
        const char* current = g_Flags_14173E108 & 0x1000 ? "FCVAR_NEVER_AS_STRING" :
            (g_Playlist_14173E118->text ? g_Playlist_14173E118->text : "");
        if (strcmp(playlist, current))
        {
            ++g_PlaylistChanges_14185FF00;
            g_Ready_1418512EA = false;
            g_Reset_14173E758->methods->SetInt(g_Reset_14173E758, 0);
        }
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
            WriteFormField_140328590(&buffer, "trackingContext", "client:Party_UpdatePartyPlaylist");
            WriteFormField_140328590(&buffer, "t_info", "leader_updated_playlist");
            WriteFormField_140328590(&buffer, "t_playlist", playlist);
            s64 value = g_ChangeNum_14185FEF8;
            Print_14047EEA0(&buffer, "--------------0xKhTmLbOuNdArY\r\n");
            Print_14047EEA0(&buffer, "Content-Disposition: form-data; name=\"%s\"\r\n\r\n", "t_changeNum");
            Print_14047EEA0(&buffer, "%lld\r\n", value);
            if (g_Tracking_141871068->enabled)
                SendTracking_140327BC0(&buffer);
            if (buffer.grow >= 0 && buffer.data)
                Memory()->Free(buffer.data);
        }
    }
    g_Playlist_14173E118->methods->SetText(g_Playlist_14173E118, playlist);
    if (g_Refresh_141736478->enabled && (g_State_14180A128 < 2 || (g_State_14180A128 == 8 && g_Mode_14180A380 == 1)))
    {
        const char* name = CurrentName_140245D50();
        if (*name)
            Refresh_1402014C0(name, true);
    }
}
} // namespace src_m18

// --- Merged from zqnt_partymap.cpp ---
namespace src_m19 {
extern "C" int ParseNumber_1411ADD80(const char*);

namespace
{
struct MapEntry
{
    byte reserved[3];
    byte variant;
    byte pad[0x26];
    u16 map;
};

struct MapNames
{
    struct Methods
    {
        void* slots[4];
        const char* (*GetName)(MapNames*, int);
    }* methods;
};

struct MapConVar
{
    byte reserved[0x58];
    const char* value;
};

extern "C" const char g_EmptyMapName_141324120[];
extern "C" const char g_PartyMapName_14B37C574[];
extern "C" const char g_DefaultPartyMap_14186010C[];
struct PartyState
{
    int state;
    byte pad[64];
    char map[128];
    char group[64];
    char variant[64];
};
extern "C" PartyState g_PartyState_14B37C530;
extern "C" int g_DefaultMapFlags_14173E108;
extern "C" MapConVar* g_DefaultMap_14173E118;
extern "C" MapNames g_MapNames_141F105C0;
extern "C" MapEntry* g_PreferredMap_16705B9F0;
extern "C" void* g_MapDefinitions_166EEDFB8;

extern "C" MapEntry* FindMap_1402797A0(const char*, byte, byte);
extern "C" void* FindKey_1404744E0(void*, const char*, bool);
extern "C" byte IsPlayableMap_140279800(void*);
extern "C" bool IsEnabledMap_1402793A0(void*);

FORCEINLINE const char* GetMapName(const MapEntry* entry)
{
    return g_MapNames_141F105C0.methods->GetName(&g_MapNames_141F105C0, (entry->map << 8) | entry->variant);
}
}

static FORCEINLINE const char* ChooseMap(const char* map)
{
    if (!*reinterpret_cast<const volatile char*>(map))
    {
        map = g_DefaultPartyMap_14186010C;
        if (!*reinterpret_cast<const volatile char*>(map))
        {
            if (g_DefaultMapFlags_14173E108 & 0x1000)
            {
                return "FCVAR_NEVER_AS_STRING";
            }
            else
            {
                const char* configured = g_DefaultMap_14173E118->value;
                map = configured ? configured : g_EmptyMapName_141324120;
                if (!*map)
                {
                    if (!g_PreferredMap_16705B9F0)
                        return nullptr;
                    map = GetMapName(g_PreferredMap_16705B9F0);
                }
            }
        }
    }

    return map;
}

// @decomp va=0x140245d50 symbol=Party_GetTargetMap_140245D50 status=cleaned name=Party_GetTargetMap subsys=network
extern "C" DECOMP_NOINLINE const char* Party_GetTargetMap_140245D50()
{
    const char* result = g_EmptyMapName_141324120;
    const char* map = result;
    if (g_PartyState_14B37C530.state == 3)
    {
        const int group = ParseNumber_1411ADD80(g_PartyState_14B37C530.group);
        const int variant = ParseNumber_1411ADD80(g_PartyState_14B37C530.variant);
        if (group >= 0 && variant >= 0)
        {
            const auto* entry = FindMap_1402797A0(g_PartyState_14B37C530.map, static_cast<byte>(variant), static_cast<byte>(group));
            if (entry)
            {
                const char* name = GetMapName(entry);
                if (*name)
                    return name;
            }
        }
        map = g_PartyMapName_14B37C574;
    }

    map = ChooseMap(map);
    if (!map || !*map)
        return result;

    void* key = FindKey_1404744E0(g_MapDefinitions_166EEDFB8, map, false);
    if (!key || IsPlayableMap_140279800(key) != 1 || !*map)
        return result;
    key = FindKey_1404744E0(g_MapDefinitions_166EEDFB8, map, false);
    if (!key || !IsEnabledMap_1402793A0(key))
        return result;

    const auto* entry = FindMap_1402797A0(map, 0, 0);
    if (entry)
        result = GetMapName(entry);
    return result;
}
} // namespace src_m19

// --- Merged from zqnt_partysearch.cpp ---
namespace src_m20 {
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
} // namespace src_m20

// --- Merged from zqnt_partyserver.cpp ---
namespace src_m21 {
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
} // namespace src_m21

// --- Merged from zqnt_partysub.cpp ---
namespace src_m22 {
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

// @decomp va=0x1403345b0 symbol=SetPartySub_1403345B0 status=cleaned name=SetPartySub subsys=network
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
} // namespace src_m22

// --- Merged from zqnt_pdef.cpp ---
namespace src_m23 {
// Network: receives and stores a persistence definition transaction.

namespace
{
struct Request
{
    byte pad[0x494];
    int serial;
};
struct Response
{
    byte pad[8];
    int status;
    byte reserved[0x14];
    const char *text;
    int length;
};
struct Transaction
{
    Request *request;
    Response *response;
};
struct Token
{
    int reserved, handle;
    byte pad[0x570];
};
extern "C" Token g_Tokens_14C064490[513];
extern "C" Transaction g_Transactions_14C113490[513];
extern "C" int Format_14047CBE0(char *, size_t, const char *, ...);
extern "C" size_t FormatText_14029A840(char *, const char *, ...);
static FORCEINLINE Transaction *Lookup(int handle)
{
    int index = handle & 0xffff;
    if (index > 512 || g_Tokens_14C064490[index].handle != handle)
        return nullptr;
    return &g_Transactions_14C113490[index];
}

static FORCEINLINE bool StartsWith(const char *text, const char *prefix, ptrdiff_t length)
{
    while (length-- > 0)
    {
        if (*text != *prefix)
            return false;
        if (!*text)
            break;
        ++prefix;
        ++text;
    }
    return true;
}

struct Definition
{
    u64 version;
    int state, handle;
    byte data[32];
    int serial;
    double lastError;
};
extern "C" Definition *g_Definitions_1634F44D0;
extern "C" size_t BoundedLength_1411BEB48(const char *, size_t);
extern "C" void SetData_140269670(void *, const char *, size_t);
extern "C" void ReadVersion_14035C800(void *, u64 *);
extern "C" double Time_140466C00();

static FORCEINLINE void FormatVersion(char *text, u64 version)
{
    if (!version)
        Format_14047CBE0(text, 256, "INVALID-%d", int(version));
    else if (version <= 0xffff)
        Format_14047CBE0(text, 256, "LEGACY-%d", int(version));
    else
        Format_14047CBE0(text, 256, "DG-%016llX", version);
}
}

// @decomp va=0x14035c900 symbol=ReceiveDefinition_14035C900 status=cleaned name=ReceiveDefinition subsys=network
extern "C" DECOMP_NOINLINE bool ReceiveDefinition_14035C900(Transaction *transaction, int index)
{
    Definition *item = &g_Definitions_1634F44D0[index];
    char error[256], received[256], expected[256];
    error[0] = 0;
    FormatVersion(expected, item->version);
    Transaction *active = Lookup(item->handle);
    int status = active ? active->response->status : -1;
    if (status != 200)
        FormatText_14029A840(error, "HTTP status %d(0x%08x)", status, status);
    else if (StartsWith(transaction->response->text, "OK_NOT_PRESENT", 14))
        FormatText_14029A840(error, "not present");
    else
    {
        unsigned size = unsigned(BoundedLength_1411BEB48(transaction->response->text, transaction->response->length));
        if (!size)
            FormatText_14029A840(error, "Got zero-sized pdef");
        else if (size > 0x100000)
            FormatText_14029A840(error, "Got too-big (%zu) pdef", size_t(size));
        else
        {
            SetData_140269670(item->data, transaction->response->text, size);
            u64 version = 0;
            ReadVersion_14035C800(item->data, &version);
            if (version == item->version)
            {
                item->state = 3;
                return true;
            }
            FormatVersion(received, version);
            FormatText_14029A840(error, "Got wrong or corrupt version %s (size %d) head:\"%.32s\" ", received, size, transaction->response->text);
        }
    }
    SetData_140269670(item->data, error, unsigned(strlen(error) + 1));
    active = Lookup(item->handle);
    int serial = active ? active->request->serial : -1;
    if (serial == item->serial)
    {
        item->state = 4;
        item->lastError = Time_140466C00();
    }
    return false;
}
} // namespace src_m23
