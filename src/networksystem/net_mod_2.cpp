#include "networksystem/network_value.h"
#include "tier0/pointer_bits.h"
#include "tier1/stricmp.h"
#include "networksystem/polygon_transform.h"
#include "networksystem/client_state_copy.h"
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>
#include <string.h>
#include <emmintrin.h>
#include "tier1/utl_buffer_purge.h"

// --- Merged from zqnt_platform.cpp ---
namespace src_m0 {
// Clears listed flags and marks platform items matching parsed list IDs.

namespace
{
struct Item
{
    byte platform;
    bool listed;
    byte pad[6];
    u64 id;
    byte details[32];
};

struct Node
{
    byte pad[16];
    const char* text;
    Node* next;
};

extern "C" Item g_Items_14C1174E0[200];
extern "C" const char* g_Names_1412FF740[8];
extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" u64 ParseNumber_1411ADDDC(const char*, char**, int);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE int Compare_140466D30(const char* left, const char* right)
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

// @decomp va=0x140328d00 symbol=MarkListedItems_140328D00 status=cleaned name=MarkListedItems subsys=network
extern "C" DECOMP_NOINLINE void MarkListedItems_140328D00(Node* list)
{
    for (unsigned i = 0; i < 200; ++i)
        g_Items_14C1174E0[i].listed = false;

    for (; list; list = list->next)
    {
        const char* text = list->text;
        const char* separator = FindChar_14119E744(text, '-');
        if (!separator)
            continue;
        u64 id = ParseNumber_1411ADDDC(separator + 1, nullptr, 0);
        if (!id)
            continue;
        char name[17];
        size_t count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(separator - text)) + 1;
        size_t length = count < sizeof(name) ? count : sizeof(name);
        Copy_1411BD6D0(name, text, length);
        if (s64(length) > 0)
            name[length - 1] = 0;

        byte platform;
        for (unsigned index = 0; index < 8; ++index)
            if (!Compare_140466D30(g_Names_1412FF740[index], name))
            {
                platform = byte(index);
                goto found;
            }
        _ReadWriteBarrier();
        platform = 8;
    found:
        _ReadWriteBarrier();
        if (platform == 8)
            continue;
        for (int i = 0; unsigned(i) < 200u; ++i)
        {
            if (g_Items_14C1174E0[i].id == id && g_Items_14C1174E0[i].platform == platform)
            {
                g_Items_14C1174E0[i].listed = true;
                break;
            }
        }
    }
}
} // namespace src_m0

// --- Merged from zqnt_presenceinit.cpp ---
namespace src_m1 {
// Session transport and rich presence initialization.

namespace
{
struct CommandLine
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual const char *Find(const char *, const char **);
};
using Callback = void (*)();
struct Handlers { Callback handler[6]; };
struct Presence
{
    void *methods;
    void *reserved;
    Callback open, close;
    char application[64];
};
struct Padding { u64 value; };
struct Address { u64 family; Padding padding; };
extern "C"
{
extern CommandLine g_CommandLine_141F07600;
extern bool g_HasCommandLine_167208B0D;
extern void *g_Lock_16710A740;
extern int g_Socket_16710A2A4;
extern const char g_Application_141345320[];
extern byte g_Storage_1428B1B78[], g_Mutex_15FA44C20[], g_Methods_14172E9D0[];
extern void *g_Heap_14B37B748;
extern u32 g_Process_14B3776FC;
extern Handlers g_Pending_14B37B750, g_Active_14B377708;
extern Presence *g_Current_14B377700;
extern Presence g_Presence_15FA65D50;
void Ignore0_1401B3280();
void Ignore1_1401B3280();
void Ignore2_1401B3280();
void Ignore3_1401B3280();
void Ignore4_1401B3280();

void Join_1402DA0C0();
void Open_1401F0A30();
void Close_1401F0A40();
void *Allocate_14117FD24(size_t, void *);
void Register_1401EF590(const wchar_t *, void *);
int Lock_141159080(void *);
int Unlock_1411590E0(void *);
void Report_141158BA8(int);
void Configure_14034D450();
void Start_14034C070();
__declspec(noreturn) void Abort_1411BEAF0();
__declspec(dllimport) void InitializeSRWLock(void **);
__declspec(dllimport) int MultiByteToWideChar(u32, u32, const char *, int, wchar_t *, int);
__declspec(dllimport) u32 GetCurrentProcessId();
__declspec(dllimport) u64 socket(int, int, int);
__declspec(dllimport) int ioctlsocket(u64, int, u32 *);
__declspec(dllimport) int bind(u64, const Address *, int);
}
}

// @decomp va=0x14034d660 symbol=InitializeSession_14034D660 status=cleaned name=InitializeSession subsys=network
extern "C" DECOMP_NOINLINE void InitializeSession_14034D660()
{
    InitializeSRWLock(&g_Lock_16710A740);
    CommandLine *cmd = &g_CommandLine_141F07600;
    if (!g_HasCommandLine_167208B0D)
        cmd = nullptr;
    if (!cmd->Find("-nodiscord", nullptr))
    {
        Handlers handlers = { Ignore0_1401B3280, Ignore1_1401B3280, Ignore2_1401B3280,
                              Ignore3_1401B3280, Ignore4_1401B3280, Join_1402DA0C0 };
        g_Heap_14B37B748 = Allocate_14117FD24(1, g_Storage_1428B1B78);
        if (g_Heap_14B37B748)
        {
            wchar_t app[32];
            MultiByteToWideChar(65001, 0, g_Application_141345320, -1, app, 32);
            Register_1401EF590(app, nullptr);
            g_Process_14B3776FC = GetCurrentProcessId();
            if (int e = Lock_141159080(g_Mutex_15FA44C20))
                Report_141158BA8(e);
            g_Pending_14B37B750 = handlers;
            handlers = {};
            g_Active_14B377708 = handlers;
            if (int e = Unlock_1411590E0(g_Mutex_15FA44C20))
                Report_141158BA8(e);
            if (!g_Current_14B377700)
            {
                Presence &p = g_Presence_15FA65D50;
                p.methods = g_Methods_14172E9D0;
                char *dest = p.application;
                const char *src = g_Application_141345320;
                while (*src && size_t(src - g_Application_141345320) + 1 < 64)
                    *dest++ = *src++;
                unsigned terminator;
                _addcarry_u32(0, 0, 0, &terminator);
                *dest = char(terminator);
                g_Current_14B377700 = &p;
                p.open = Open_1401F0A30;
                p.close = Close_1401F0A40;
            }
        }
    }
    {
        Address address;
        u64 family;
        _addcarry_u64(0, 2, 0, &family);
        u32 nonblocking;
        g_Socket_16710A2A4 = int(socket(int(family), int(family), 0));
        if (g_Socket_16710A2A4 < 0)
            goto fail;
        Configure_14034D450();
        nonblocking = 1;
        if (ioctlsocket(g_Socket_16710A2A4, 0x8004667e, &nonblocking) < 0)
            goto fail;
        address.family = family;
        address.padding = {};
        if (bind(g_Socket_16710A2A4, &address, sizeof(address)) < 0)
            goto fail;
    }
    Start_14034C070();
    return;
fail:
    Abort_1411BEAF0();
}
} // namespace src_m1

// --- Merged from zqnt_profile.cpp ---
namespace src_m2 {
namespace
{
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
struct Profile
{
    u64 owner, persona;
    const char* name;
    const char* path;
    const char* country;
    bool restricted, flag;
};

extern "C" {
extern int g_ErrorLevel_1634F16A8;
extern bool g_Loading_1634F1694, g_Request_1634F1693, g_Loaded_1634F1695;
extern bool g_Flag_1634F16A2, g_Restricted_1634F16A1, g_Cached_16705B8B0;
extern u64 g_Owner_1634F16B0, g_Persona_1634F16B8;
extern char g_PersonaText_14171A4B8[32], g_ProfileName_1634F35D8[64], g_Path_1634F3658[260], g_Country_1634F3618[64];
extern ConVar *g_User_141840598, *g_Player_141742E68, *g_Name_1418404F8, *g_Region_141809CA8;
extern ConVar *g_Limited_141745138, *g_RegionFlag_141809248;
char* Format_1403280D0(char*, const char*, ...);
char* CopyText_1411BD6D0(char*, const char*, size_t);
void Refresh_1402D9E80();
void Reset_140274200(int);
void Clear_1402706C0();
void Update_1402730D0(int, int, int, const char*);
void Label_140275F30(const char*);
}

static FORCEINLINE void Set(ConVar* var, const char* value)
{
    var->methods->SetText(var, value);
}
}

// @decomp va=0x14032e9c0 symbol=ApplyProfile_14032E9C0 status=cleaned name=ApplyProfile subsys=network
extern "C" DECOMP_NOINLINE int ApplyProfile_14032E9C0(void*, const Profile* profile)
{
    g_Loading_1634F1694 = false;
    if (!g_ErrorLevel_1634F16A8 && profile)
    {
        char text[32];
        g_Owner_1634F16B0 = profile->owner;
        const char* owner = Format_1403280D0(text, "%I64u", g_Owner_1634F16B0);
        Set(g_User_141840598, owner);
        Refresh_1402D9E80();
        owner = Format_1403280D0(text, "%I64u", g_Owner_1634F16B0);
        Set(g_Player_141742E68, owner);
        g_Persona_1634F16B8 = profile->persona;
        const char* persona = Format_1403280D0(text, "%I64u", g_Persona_1634F16B8);
        bool changed = strcmp(persona, g_PersonaText_14171A4B8) != 0;
        CopyText_1411BD6D0(g_PersonaText_14171A4B8, persona, 32);
        g_PersonaText_14171A4B8[31] = 0;
        Refresh_1402D9E80();
        if (changed)
        {
            Reset_140274200(0);
            g_Cached_16705B8B0 = false;
            Clear_1402706C0();
            Update_1402730D0(0, 2, 0, "");
            Label_140275F30("unknown");
        }
        g_Request_1634F1693 = true;
        g_Loaded_1634F1695 = true;
        CopyText_1411BD6D0(g_ProfileName_1634F35D8, profile->name, 64);
        g_ProfileName_1634F35D8[63] = 0;
        Set(g_Name_1418404F8, profile->name);
        CopyText_1411BD6D0(g_Path_1634F3658, profile->path, 260);
        g_Path_1634F3658[259] = 0;
        CopyText_1411BD6D0(g_Country_1634F3618, profile->country, 64);
        g_Country_1634F3618[63] = 0;
        Set(g_Region_141809CA8, g_Country_1634F3618);
        g_Flag_1634F16A2 = profile->flag;
        g_Restricted_1634F16A1 = profile->restricted;
        if (g_Restricted_1634F16A1 != byte(g_Limited_141745138->enabled != 0))
        {
            g_Limited_141745138->methods->SetInt(g_Limited_141745138, g_Restricted_1634F16A1);
            Refresh_1402D9E80();
        }
        if (!strcmp(g_Country_1634F3618, "JP"))
            Set(g_RegionFlag_141809248, "1");
    }
    return 0;
}
} // namespace src_m2

// --- Merged from zqnt_recordtable.cpp ---
namespace src_m3 {
// Reads record entries from an async reader and swaps in a refreshed lookup table under lock.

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


struct Record
{
    byte data[52];
    int type;
    byte tail[40];

    static void* operator new[](size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }
};

extern "C" void EndRead_1410A2BE0(void*);

extern "C" int Read_1410A37C0(void*, Record*, size_t, size_t, size_t, size_t*);

struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

extern "C" void OuterVec_ClearPurge_1401D1990(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);

struct Table
{
    EntryList blocks;
    byte reserved[2];
    bool initialized;
    int indexMask;

    static FORCEINLINE void* operator new(size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }

    FORCEINLINE Table()
    {
        blocks.entries = nullptr;
        _WriteBarrier();
        blocks.capacity = 0;
        blocks.growth = 0;
        blocks.count = 0;
        OuterVec_ClearPurge_1401D1990(&blocks);
        OuterVec_AddMultiple_1401D1BE0(&blocks, blocks.count, 256);
        initialized = true;
        indexMask = 255;
    }
};

extern "C" void AddRecord_14032D4D0(Record*, Table*);
extern "C" void DestroyTable_14032CBF0(Table*);
extern "C" Table* g_Table_1634F1708;
struct CriticalSection { u64 data[5]; };
extern "C" CriticalSection g_Lock_1634F1668;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
}

// @decomp va=0x14032ca20 symbol=RefreshRecordTable_14032CA20 status=cleaned name=RefreshRecordTable subsys=network
extern "C" DECOMP_NOINLINE int RefreshRecordTable_14032CA20(void*, void* reader, size_t count, size_t, int status)
{
    if (!status)
    {
        size_t read = 0;
        Table* table = new Table;
        if (count)
        {
            Record* records = new Record[count];
            if (!Read_1410A37C0(reader, records, count * sizeof(Record), 0, 0xffffffffu, &read))
            {
                for (int i = 0; size_t(i) < count; ++i)
                    if (records[i].type == 2)
                        AddRecord_14032D4D0(&records[i], table);
            }
            EnsureAllocator();
            g_Allocator_14D40B538->methods->release(g_Allocator_14D40B538, records);
        }
        EnterCriticalSection(&g_Lock_1634F1668);
        if (g_Table_1634F1708)
            DestroyTable_14032CBF0(g_Table_1634F1708);
        g_Table_1634F1708 = table;
        LeaveCriticalSection(&g_Lock_1634F1668);
    }
    EndRead_1410A2BE0(reader);
    return 0;
}
} // namespace src_m3

// --- Merged from zqnt_relay.cpp ---
namespace src_m4 {
// Network: looks up peer metadata in the net-relay table by peer ID.

struct RelayPeer
{
    byte header[0xa0];
    u64 id;
    byte state[0x30];
};
static_assert(sizeof(RelayPeer) == 0xd8, "Relay peer layout");

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void *);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void *);
extern "C" void *g_NetRelayLock_14C063640;
extern "C" int g_nNetRelayPeerCount_14C18A008;
extern "C" RelayPeer *g_pNetRelayPeers_14C18A018[2048];

// @decomp va=0x14034c100 symbol=NetRelay_FindPeerInfo status=cleaned name=NetRelay_FindPeerInfo subsys=network
extern "C" DECOMP_NOINLINE bool NetRelay_FindPeerInfo(u64 id, RelayPeer *out)
{
    AcquireSRWLockExclusive(&g_NetRelayLock_14C063640);
    for (int i = 0; i < g_nNetRelayPeerCount_14C18A008; ++i)
    {
        RelayPeer *peer = g_pNetRelayPeers_14C18A018[i];
        if (peer->id == id)
        {
            *out = *peer;
            ReleaseSRWLockExclusive(&g_NetRelayLock_14C063640);
            return true;
        }
    }
    ReleaseSRWLockExclusive(&g_NetRelayLock_14C063640);
    return false;
}
} // namespace src_m4

// --- Merged from zqnt_reset.cpp ---
namespace src_m5 {
// Clears server state, resets signon buffers, and rebinds server DLL class entries.

struct SendTable
{
    byte pad[0x4e0];
    void* precalc;
    void* decoder;
    void* local;
};

struct ServerClass
{
    const char* name;
    SendTable* table;
    ServerClass* next;
    u64 reserved;
    int classID;
};

struct ServerDLL;

struct ServerDLLVTable
{
    void* pad[12];
    ServerClass* (*GetAllServerClasses)(ServerDLL*);
    void* pad2[4];
    void (*Reset)(ServerDLL*);
};

struct ServerDLL
{
    ServerDLLVTable* vtable;
};

struct StringTableContainer
{
    void (**vtable)(StringTableContainer*);
};

struct Server
{
    byte pad[8];
    int state, reserved, tick;
    bool paused;
    char mapName[128];
    byte pad1[0xbc - 0x95];
    int checksum;
    StringTableContainer* strings;
    void* tables[4];
    u64 reserved2;
    byte* stream;
    int bytes, bits, position;
    bool overflow;
    const char* debugName;
    byte* buffer;
    size_t capacity;
    u64 reserved3;
    void* pending;
    byte pad2[0x25264e0 - 0x130];
    void* current;
    byte pad3[0x2d07568 - 0x25264e8];
    bool loaded;
    char name[64];
    byte pad4[0x2d075c0 - 0x2d075a9];
    byte entries[0x2da3608 - 0x2d075c0];
    void* data;
    byte pad5[11];
    bool valid;
    byte pad6[0x2da65d8 - 0x2da361c];
    byte storage[0x10000];
    void* tail;
};

struct TableRange
{
    void* begin;
    void* end;
};

extern "C" TableRange g_Range_141740D50;
extern "C" byte* g_Entries_141845048;
extern "C" void* g_Data_141845050;
extern "C" ServerDLL* g_ServerDLL_141732048;
extern "C" double g_StartTime_14C05F500;
extern "C" double g_EndTime_14C01BB08;
extern "C" void* g_Pending_1670F9EB8;
extern "C" void Reserve_1401C78E0(void*, size_t);

// @decomp va=0x140310020 symbol=Server_Clear_140310020 status=cleaned name=CBaseServer::Clear subsys=network
extern "C" DECOMP_NOINLINE void Server_Clear_140310020(Server* server)
{
    server->tail = nullptr;
    server->valid = false;
    server->loaded = false;
    if (g_Range_141740D50.begin)
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&g_Range_141740D50), _mm_setzero_si128());

    memset(server->name, 0, sizeof(server->name));
    g_Entries_141845048 = server->entries;
    g_Data_141845050 = server->data;

    if (g_ServerDLL_141732048)
    {
        for (ServerClass* c = g_ServerDLL_141732048->vtable->GetAllServerClasses(g_ServerDLL_141732048); c; c = c->next)
            c->classID = 0xffff;
    }
    if (g_ServerDLL_141732048)
    {
        for (ServerClass* c = g_ServerDLL_141732048->vtable->GetAllServerClasses(g_ServerDLL_141732048); c; c = c->next)
        {
            SendTable* table = c->table;
            table->decoder = nullptr;
            table->precalc = nullptr;
            table->local = nullptr;
        }
    }

    if (server->strings)
    {
        server->strings->vtable[2](server->strings);
        ServerDLL* dll = g_ServerDLL_141732048;
        server->strings = nullptr;
        if (dll)
            dll->vtable->Reset(dll);
        memset(server->storage, 0, sizeof(server->storage));
    }

    __m128d zero = _mm_set_sd(0.0);
    _WriteBarrier();
    server->tables[0] = nullptr;
    _mm_store_sd(&g_StartTime_14C05F500, zero);
    _mm_store_sd(&g_EndTime_14C01BB08, zero);
    server->tables[1] = nullptr;
    server->tables[2] = nullptr;
    server->tables[3] = nullptr;
    server->state = 0;
    server->tick = 0;
    memset(server->mapName, 0, sizeof(server->mapName));
    server->checksum = 0;

    Reserve_1401C78E0(&server->buffer, 0x40000);
    size_t bytes = static_cast<volatile Server*>(server)->capacity & ~size_t(3);
    server->stream = server->buffer;
    server->position = 0;
    server->overflow = false;
    size_t bits = bytes << 3;
    server->bits = int(bits);
    static_cast<volatile Server*>(server)->bytes = int(bytes);
    static_cast<volatile Server*>(server)->pending = nullptr;
    static_cast<volatile Server*>(server)->current = nullptr;
    g_Pending_1670F9EB8 = nullptr;
    server->debugName = "m_Signon";
}
} // namespace src_m5

// --- Merged from zqnt_server.cpp ---
namespace src_m6 {
// Initializes the global server object, client slots, allocators, and synchronization primitives.

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void *Allocate(size_t) = 0;
};
struct Buffer
{
    byte *data;
    ptrdiff_t capacity, grow, get, put;
    u16 flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer *, ptrdiff_t);
    bool (*putOverflow)(Buffer *, ptrdiff_t);
    unsigned swapped;
};
struct Slot
{
    int index;
    void *object;
    Slot() { object = nullptr; index = 0; }
};
struct Record
{
    Buffer buffer;
    byte reserved[0xf840 - sizeof(Buffer)];
};
struct AlignedHeap
{
    byte *(*allocate)(AlignedHeap *, size_t, size_t);
};

extern "C" Allocator *g_Allocator_14D40B538;
extern "C" Allocator *CreateAllocator_140462930();
extern "C" AlignedHeap g_Heap_14171C180;
extern "C" bool GetOverflow_1401F9930(Buffer *, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer *, ptrdiff_t);
extern "C" void *InitializeClientStorage_14030C660(byte *);
extern "C" void InitElement_14030CA50(void *);
extern "C" void ConstructArray_1401B32C0(void *, size_t, size_t, void (*)(void *));
extern "C" void *Clear_14119FFD0(void *, int, size_t);
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(void *, unsigned long);
extern "C" byte g_ServerMethods_141348E40[];
extern "C" __declspec(align(64)) byte g_Server_16073AE00[0x2db6600];

template<class T> FORCEINLINE T &Field(size_t address)
{
    return *reinterpret_cast<T *>(g_Server_16073AE00 + (address - 0x16073ae00));
}

static FORCEINLINE void InitState(byte *p)
{
    *reinterpret_cast<u64 *>(p) = 0;
    *reinterpret_cast<int *>(p + 8) = 0;
    *reinterpret_cast<int *>(p + 12) = -1;
    *reinterpret_cast<int *>(p + 16) = 0;
    p[20] = 0;
    p[21] = 1;
    *reinterpret_cast<u64 *>(p + 24) = 0;
    *reinterpret_cast<u64 *>(p + 32) = 0;
    *reinterpret_cast<u64 *>(p + 40) = 0;
    *reinterpret_cast<u64 *>(p + 48) = 0;
}

static FORCEINLINE void InitQueue(byte *p)
{
    *reinterpret_cast<u64 *>(p) = 0;
    *reinterpret_cast<u64 *>(p + 8) = 0;
    *reinterpret_cast<u64 *>(p + 64) = 0;
    *reinterpret_cast<u64 *>(p + 128) = 0;
    *reinterpret_cast<u64 *>(p + 192) = 0;
    *reinterpret_cast<u64 *>(p + 256) = 0;
}
}

// @decomp va=0x14030c1a0 symbol=InitServer_14030C1A0 status=cleaned name=InitServer subsys=network
extern "C" DECOMP_NOINLINE byte *InitServer_14030C1A0()
{
    Field<void *>(0x16073ae00) = g_ServerMethods_141348E40;
    InitState(&Field<byte>(0x16073aef0));
    byte *client = &Field<byte>(0x16073b200);
    for (size_t i = 128; i; --i, client += 0x4a4c0)
        InitializeClientStorage_14030C660(client);

    Field<__m128i>(0x162c61210) = _mm_set_epi64x(1024, 0);
    Field<u64>(0x162c61220) = 0;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateAllocator_140462930();
    Field<void *>(0x162c61210) = g_Allocator_14D40B538->Allocate(0xa000);
    Field<int>(0x162c61228) = 0;
    Field<__m128i>(0x162c612c0) = _mm_setzero_si128();
    Field<u64>(0x162c612d0) = 0;
    Field<int>(0x162c612d8) = 0;

    Record *record = &Field<Record>(0x162c6ffa0);
    for (size_t i = 130; i; --i, ++record)
    {
        Buffer &b = record->buffer;
        b.data = nullptr;
        b.capacity = 0;
        *reinterpret_cast<ptrdiff_t*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)&b.grow))) = 0;
        *reinterpret_cast<u16*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)&b.flags))) = 0;
        b.swapped &= ~3u;
        b.get = 0;
        b.put = 0;
        b.tabs = 0;
        b.offset = 0;
        b.maxPut = 0;
        b.getOverflow = GetOverflow_1401F9930;
        b.putOverflow = PutOverflow_14047F000;
        ConstructArray_1401B32C0(reinterpret_cast<byte *>(record) + 0x85c, 80, 10, InitElement_14030CA50);
    }
    Field<u64>(0x1634423c0) = 0;
    Clear_14119FFD0(&Field<byte>(0x163442400), 0, 0x18000);
    Clear_14119FFD0(&Field<byte>(0x16345a400), 255, 0x4000);
    Clear_14119FFD0(&Field<byte>(0x16345e400), 0, 0x40000);
    Field<byte>(0x16349e404) = 0;
    Field<int>(0x16349e400) = 0;
    Clear_14119FFD0(&Field<byte>(0x16349e408), 0, 0x40000);
    InitState(&Field<byte>(0x1634de420));
    InitializeCriticalSectionAndSpinCount(&Field<byte>(0x1634e13a8), 4000);
    Field<u16>(0x1634e13d4) = 0;
    Field<int>(0x1634e13d0) = 0;
    Field<byte>(0x1634e13d6) = 0;
    Slot *slot = &Field<Slot>(0x1634e13d8) + 1;
    size_t remaining = 4096;
    do
    {
        slot[-1].object = nullptr;
        slot[-1].index = 0;
        slot[0].object = nullptr;
        slot[0].index = 0;
        slot[1].object = nullptr;
        slot[1].index = 0;
        slot[2].object = nullptr;
        slot[2].index = 0;
        slot += 4;
        remaining -= 4;
    } while (remaining > 0);
    Field<u64>(0x162c61200) = 0;
    _mm_store_si128(&Field<__m128i>(0x16073aec0), _mm_castps_si128(_mm_setzero_ps()));
    _mm_store_si128(&Field<__m128i>(0x16073aed0), _mm_castpd_si128(_mm_setzero_pd()));
    Field<u64>(0x16073aee0) = 0;
    Field<u64>(0x162c61234) = 0;
    Field<int>(0x162c61230) = 0;
    Field<u64>(0x16073ae0c) = 1;
    Field<u16>(0x16073ae14) = 0;
    Field<byte>(0x16073ae55) = 0;
    Field<byte>(0x16073ae95) = 0;
    Field<int>(0x16073aebc) = 0;
    Field<u64>(0x16073af28) = 0;
    Field<u64>(0x16073b1b8) = 0;
    Field<int>(0x16073b1c0) = 0;
    Field<int>(0x16073b1b4) = 0;
    Field<float>(0x16073b1d0) = 0.0167f;
    Field<float>(0x16073b1d4) = 1.0f;
    Clear_14119FFD0(&Field<byte>(0x162c6123c), 1, 128);
    Field<byte>(0x16073aeea) = 0;
    Field<int>(0x16073aeb8) = 1;
    Field<byte>(0x16073af30) = 0;
    Field<int>(0x16073afb0) = 0;
    Field<u64>(0x1634de410) = 0;
    Field<byte>(0x1634f13e0) = 0;
    Field<u64>(0x16073b1c8) = 2;

    byte *storage = g_Heap_14171C180.allocate(&g_Heap_14171C180, 0x110c80, 64);
    *reinterpret_cast<u64 *>(storage + 0x108580) = 0;
    *reinterpret_cast<int *>(storage + 0x108588) = 0;
    InitQueue(storage + 0x1085c0);
    InitQueue(storage + 0x108700);
    InitQueue(storage + 0x108840);
    InitQueue(storage + 0x108980);
    InitQueue(storage + 0x110b00);
    Clear_14119FFD0(storage, 0, 0x110c80);
    Field<byte *>(0x1634de408) = storage;
    Field<byte>(0x162c61208) = 0;
    Field<int>(0x1634de4c4) = 0;
    return g_Server_16073AE00;
}
} // namespace src_m6

// --- Merged from zqnt_session.cpp ---
namespace src_m7 {
// Clears and initializes network session state from mode, name, and local identifier parameters.
namespace
{
struct Session { byte pad[0x3cd]; bool ready; };
struct ConVar
{
    struct Methods
    {
        void* pad[16];
        void (*SetInt)(ConVar*, int);
    }* methods;
    byte pad[0x30];
    int flags;
    byte gap[12];
    ConVar* parent;
    byte reserved[8];
    const char* text;
};
struct State
{
    int phase;
    byte status;
    byte pad[3];
    u64 id;
    byte gap[0x110 - 0x10];
    int mode;
    byte gap2[0x134 - 0x114];
    char map[64];
    float time;
    byte gap3[0x1fe - 0x178];
    bool enabled, pending;
    byte gap4[2];
    bool complete;
    byte gap5[0xee14 - 0x203];
    int generation, revision;
    byte gap6[0xefe0 - 0xee1c];
    int count;
    char local[64], name[64];
    byte tail[0xf3d0 - 0xf064];
};
static_assert(sizeof(State) == 0xf3d0, "State size");
extern "C" State g_State_1418510E8;
extern "C" Session* g_Session_141845ED8;
extern "C" ConVar g_Owner_141840550;
extern "C" ConVar* g_Setting_14173E758;
extern "C" int g_Available_141846E40;
extern "C" char g_Map_14C198A40[];
extern "C" int Count_140331F50(const char*);
extern "C" u64 ParseNumber_1411ADDDC(const char*, char**, int);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE void CopyName(char* dest, const char* source)
{
    Copy_1411BD6D0(dest, source, 64);
    dest[63] = 0;
}
}

// @decomp va=0x140333150 symbol=InitSessionState_140333150 status=cleaned name=InitSessionState subsys=network
extern "C" DECOMP_NOINLINE bool InitSessionState_140333150(const char* name, int mode, const char* local)
{
    State& state = g_State_1418510E8;
    memset(&state, 0, sizeof(state));
    if (mode && (!g_Session_141845ED8 || !g_Session_141845ED8->ready))
        return false;
    state.mode = mode;
    if (mode == 2)
    {
        if (!*name)
            return false;
        state.count = Count_140331F50(name);
        if (state.count < 2)
            return false;
    }
    else
        state.count = 3;
    const char* owner = g_Owner_141840550.flags & 0x1000 ? "FCVAR_NEVER_AS_STRING" :
        (g_Owner_141840550.parent->text ? g_Owner_141840550.parent->text : "");
    state.id = ParseNumber_1411ADDDC(owner, nullptr, 0);
    state.time = 0;
    state.status = 2;
    if (!mode)
        CopyName(state.local, local);
    else
    {
        if (!g_Available_141846E40 || !*g_Map_14C198A40)
            return false;
        CopyName(state.map, g_Map_14C198A40);
        CopyName(state.name, name);
    }
    CopyName(state.name, name);
    ++state.generation;
    ++state.revision;
    state.phase = 0;
    state.enabled = true;
    state.pending = true;
    state.complete = false;
    g_Setting_14173E758->methods->SetInt(g_Setting_14173E758, 0);
    return true;
}
} // namespace src_m7

// --- Merged from zqnt_sessiondata.cpp ---
namespace src_m8 {
// Network session message writer.

namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;
};
extern "C"
{
extern Packet g_Packet_16710AAB0;
extern void *g_Lock_16710A740;
__declspec(dllimport) void AcquireSRWLockExclusive(void **);
__declspec(dllimport) void ReleaseSRWLockExclusive(void **);
void FlushPacket_14034CE80();
u32 Milliseconds_140466C70();
struct Client { byte reserved[0x3ce]; bool active; };
struct Setting { byte reserved[0x6c]; int value; };
extern Client *g_Client_141845ED8;
extern Setting *g_Enabled_14173A2B8, *g_Override_141845A48;
extern int g_State_14C11DC50, g_Ready_14C11DF18, g_Pending_14C11DF5C;
extern int g_Frame_1427D7CCC;
extern bool g_Active_14C18A00C;
extern volatile bool g_Default_1634F16A1;
extern s64 g_LastFlush_1696A9E90;
}

template<class T>
static FORCEINLINE void Append(T value)
{
    Packet &p = g_Packet_16710AAB0;
    if (p.write + int(sizeof(T)) < 0x5140)
    {
        *reinterpret_cast<T *>(p.data + p.write) = value;
        p.write += sizeof(T);
    }
}

static FORCEINLINE void AppendPayload(const char *text, int length)
{
    Packet &p = g_Packet_16710AAB0;
    if (p.write + (length + 2) < 0x5140)
    {
        Append(u16(length));
        memcpy(p.data + p.write, text, length);
        p.write += length;
    }
}
}

// @decomp va=0x14034dba0 symbol=SendSessionData_14034DBA0 status=cleaned name=SendSessionData subsys=network
extern "C" DECOMP_NOINLINE void SendSessionData_14034DBA0(
    int channel, const char *data, int length, float time)
{
    int frame = g_Frame_1427D7CCC;
    if (g_State_14C11DC50 < 2)
        return;
    if (!g_Ready_14C11DF18 && (!g_Client_141845ED8 || !g_Client_141845ED8->active))
        return;
    if (!g_Active_14C18A00C || !g_Enabled_14173A2B8->value)
        return;
    int setting = g_Override_141845A48->value;
    bool skip = setting >= 0 ? bool(setting) : g_Default_1634F16A1;
    if (skip)
        return;

    s64 now = Milliseconds_140466C70();
    if (now - g_LastFlush_1696A9E90 > 32 || g_Packet_16710AAB0.write + 119 + length >= 1246)
    {
        g_LastFlush_1696A9E90 = now;
        if (g_Pending_14C11DF5C)
        {
            AcquireSRWLockExclusive(&g_Lock_16710A740);
            FlushPacket_14034CE80();
            g_Packet_16710AAB0.read = g_Packet_16710AAB0.write = 0;
            ReleaseSRWLockExclusive(&g_Lock_16710A740);
        }
        g_Pending_14C11DF5C = 0;
    }

    AcquireSRWLockExclusive(&g_Lock_16710A740);
    Append(byte(0xff));
    Append(byte(0x36));
    Append(now);
    *reinterpret_cast<float *>(&channel) = time;
    if (g_Packet_16710AAB0.write + 4 < 0x5140)
    {
        *reinterpret_cast<int *>(g_Packet_16710AAB0.data + g_Packet_16710AAB0.write) = channel;
        g_Packet_16710AAB0.write += 4;
    }
    Append(frame);
    AppendPayload(data, length);
    Append(-1);
    g_Pending_14C11DF5C += length;
    ReleaseSRWLockExclusive(&g_Lock_16710A740);
}
} // namespace src_m8

// --- Merged from zqnt_sessioninfo.cpp ---
namespace src_m9 {
// Network session message writer.

namespace
{
struct Packet
{
    byte data[0x5140];
    int read, write;
};
extern "C"
{
extern char g_Name_14C11DCD6[64], g_Detail_14C11DD16[512], g_Mode_14C18F028[24];
extern void *g_Context_14B383678;
extern Packet g_Packet_16710AAB0;
extern void *g_Lock_16710A740;
__declspec(dllimport) void AcquireSRWLockExclusive(void **);
__declspec(dllimport) void ReleaseSRWLockExclusive(void **);
void FlushPacket_14034CE80();
}

template<class T>
static FORCEINLINE void Append(T value)
{
    Packet &p = g_Packet_16710AAB0;
    if (p.write + int(sizeof(T)) < 0x5140)
    {
        *reinterpret_cast<T *>(p.data + p.write) = value;
        p.write += sizeof(T);
    }
}

static FORCEINLINE void AppendString(const char *text, int length)
{
    Packet &p = g_Packet_16710AAB0;
    if (p.write + (length + 2) < 0x5140)
    {
        Append(u16(length));
        memcpy(p.data + p.write, text, length);
        p.write += length;
    }
}
}

// @decomp va=0x14034d8e0 symbol=SendSessionInfo_14034D8E0 status=cleaned name=SendSessionInfo subsys=network
extern "C" DECOMP_NOINLINE void SendSessionInfo_14034D8E0()
{
    int nameLength = int(strlen(g_Name_14C11DCD6)) + 1;
    int detailLength = int(strlen(g_Detail_14C11DD16)) + 1;
    AcquireSRWLockExclusive(&g_Lock_16710A740);
    u64 marker = ~0ull;
    marker = _mm_cvtsi128_si64(_mm_cvtsi64_si128(marker));
    Append(byte(marker));
    Append(byte(0x33));
    Append(byte(g_Context_14B383678 != nullptr));
    Append(byte(2));
    unsigned length = unsigned(strlen(g_Mode_14C18F028)) + 1;
    _addcarry_u32(0, length, 0, &length);
    AppendString(g_Mode_14C18F028, length);
    AppendString(g_Name_14C11DCD6, nameLength);
    AppendString(g_Detail_14C11DD16, detailLength);
    ReleaseSRWLockExclusive(&g_Lock_16710A740);

    AcquireSRWLockExclusive(&g_Lock_16710A740);
    FlushPacket_14034CE80();
    g_Packet_16710AAB0.read = g_Packet_16710AAB0.write = 0;
    ReleaseSRWLockExclusive(&g_Lock_16710A740);
}
} // namespace src_m9

// --- Merged from zqnt_setup.cpp ---
namespace src_m10 {
// Clears a client slot, loads userinfo KeyValues, sets name/datacenter, and notifies listeners.

namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Channel { byte pad[0x164]; bool active; };
struct Client
{
    byte pad[0x360];
    KeyValues* info;
    byte gap[0x3a0 - 0x368];
    Channel* channel;
    byte gap2[8];
    int state;
    byte gap3[0x3dc - 0x3b4];
    char datacenter[64];
    char platformName[16];
    byte gap4[0x5a0 - 0x42c];
    bool fake;
    byte gap5[0x48788 - 0x5a1];
    byte platform;
};
struct Events
{
    struct Methods
    {
        void* pad[11];
        void (*Signal)(Events*, int, int);
    }* methods;
};
struct Var { byte pad[0x6c]; int value; };
extern "C" Events g_Events_141741310;
extern "C" Var* g_Reject_1418430B8;
extern "C" const char* g_Platforms_141300FD0[];
extern "C" void Clear_140302FD0(Client*);
extern "C" void ApplyInfo_140306620(Client*, const void*);
extern "C" const char* GetClientUserInfoValue_140302F20(const Client*, const char*);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" void SetName_140303740(Client*, const char*);
extern "C" int Format_14047CBE0(char*, ptrdiff_t, const char*, ...);
extern "C" void Notify_140312A90();
}

// @decomp va=0x1403047f0 symbol=SetupClient_1403047F0 status=cleaned name=SetupClient subsys=network
extern "C" DECOMP_NOINLINE bool SetupClient_1403047F0(Client* client, const char* name, Channel* channel, bool fake,
    const void* info, char* reason, int reasonSize)
{
    if (!fake)
        g_Events_141741310.methods->Signal(&g_Events_141741310, 14, 0);
    Clear_140302FD0(client);
    client->info = new KeyValues("userinfo");
    if (info)
    {
        ApplyInfo_140306620(client, info);
        const char* center = GetClientUserInfoValue_140302F20(client, "match_myDatacenter");
        Copy_1411BD6D0(client->datacenter, center, _mm_cvtsi128_si64(_mm_cvtsi64_si128(64)));
        client->datacenter[63] = 0;
        Copy_1411BD6D0(client->platformName, g_Platforms_141300FD0[client->platform], sizeof(client->platformName));
        client->platformName[15] = 0;
    }
    client = reinterpret_cast<Client*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(size_t(client))));
    SetName_140303740(client, name);
    if (g_Reject_1418430B8->value)
    {
        Format_14047CBE0(reason, reasonSize, "sv_rejectClientConnects is true\n");
        return false;
    }
    client->fake = fake;
    client->channel = channel;
    if (channel)
        channel->active = true;
    int old = client->state;
    client->state = 2;
    if (old < 2 && !client->fake)
        Notify_140312A90();
    return true;
}
} // namespace src_m10

// --- Merged from zqnt_shutdown.cpp ---
namespace src_m11 {
// Network: closes buffers and frees resources for a network state object.

namespace
{
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void Reserved4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
extern "C" void CloseBuffer_14030AA40(void*);
extern "C" void DestroyItem_1401FB480(void*);
extern "C" void DestroyBlock_1401FB430(void*);
extern "C" void DestructArray_1401F96C0(void*, size_t, size_t, void (*)(void*));
extern "C" void DeleteArray_14117FCF0(void*, size_t);
extern "C" void* Clear_14119FFD0(void*, int, size_t);

static FORCEINLINE void Release(void* memory)
{
    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    allocator->Free(memory);
}

struct Record
{
    void* data;
    void* items;
    byte blocks[3][24];

    FORCEINLINE void Destroy()
    {
        Release(data);
        if (items)
        {
            auto* count = static_cast<size_t*>(items) - 1;
            DestructArray_1401F96C0(items, 72, *count, DestroyItem_1401FB480);
            DeleteArray_14117FCF0(count, 8 + 72 * *count);
        }
        data = nullptr;
        items = nullptr;
        DestructArray_1401F96C0(blocks, 24, 3, DestroyBlock_1401FB430);
    }
};

struct State
{
    bool ownsRecords;
    byte pad[23];
    void* primary;
    void* auxiliary;
    Record* records;
    byte reserved[0x1085c0-48];
    byte buffers[4][0x140];
    byte gap[0x110b00-0x108ac0];
    byte last[0x140];
    void* storage;
    byte tail[56];
};
static_assert(sizeof(State) == 0x110c80, "State size");
}

// @decomp va=0x140339ce0 symbol=ShutdownState_140339CE0 status=cleaned name=ShutdownState subsys=network
extern "C" DECOMP_NOINLINE void ShutdownState_140339CE0(State* state)
{
    CloseBuffer_14030AA40(state->buffers[1]);
    CloseBuffer_14030AA40(state->buffers[0]);
    CloseBuffer_14030AA40(state->last);
    Release(state->storage);
    CloseBuffer_14030AA40(state->buffers[2]);
    CloseBuffer_14030AA40(state->buffers[3]);
    if (state->ownsRecords)
    {
        Release(state->auxiliary);
        Record* records = state->records;
        if (records)
        {
            auto* count = reinterpret_cast<size_t*>(records) - 1;
            size_t remaining = *count;
            auto* end = records + remaining;
            while (remaining)
            {
                --remaining;
                (--end)->Destroy();
            }
            DeleteArray_14117FCF0(count, 8 + *count * sizeof(Record));
        }
    }
    Release(state->primary);
    Clear_14119FFD0(state, 0, sizeof(*state));
}
} // namespace src_m11

// --- Merged from zqnt_slots.cpp ---
namespace src_m12 {
// Network: split-screen slot active query, iteration, and thread flag helpers.

namespace
{
struct Slot
{
    bool active;
    byte reserved[0x34a27];
};

struct SplitScreen
{
    void* methods;
    Slot slots[1];
};

struct ThreadState
{
    u16 slot;
    u16 flags;
};

extern "C" int g_SplitCount_141740D64;
extern "C" ThreadState* GetThreadState_1402C31F0(SplitScreen*, const char*, int);
}

// @decomp va=0x1402c3360 symbol=IsSlotActive_1402C3360 status=cleaned name=IsSlotActive subsys=network
extern "C" DECOMP_NOINLINE bool IsSlotActive_1402C3360(SplitScreen* self, int slot)
{
    if (slot < 0 || slot >= g_SplitCount_141740D64)
        return false;
    return self->slots[slot].active;
}

// @decomp va=0x1402c3380 symbol=NextActiveSlot_1402C3380 status=cleaned name=NextActiveSlot subsys=network
extern "C" DECOMP_NOINLINE int NextActiveSlot_1402C3380(SplitScreen* self, int slot)
{
    for (++slot; slot < g_SplitCount_141740D64; ++slot)
        if (self->slots[slot].active)
            return slot;
    return -1;
}

// @decomp va=0x1402c3420 symbol=SetThreadFlag_1402C3420 status=cleaned name=SetThreadFlag subsys=network
extern "C" DECOMP_NOINLINE bool SetThreadFlag_1402C3420(SplitScreen* self, const char* file, int line, bool value)
{
    ThreadState* state = GetThreadState_1402C31F0(self, file, line);
    bool old = (state->flags & 1) != 0;
    state->flags &= ~1;
    state->flags |= value;
    return old;
}
} // namespace src_m12

// --- Merged from zqnt_snapshot_tree.cpp ---
namespace src_m13 {
// Snapshot tree node allocation.

namespace
{
using Index = unsigned short;
struct Node
{
    Index left, right, parent, tag;
    int value[38];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    list.capacity = capacity;
    if (list.memory)
    {
        Allocator* allocator = g_Allocator_14D40B538;
        Node* memory = list.memory;
        long long size = list.capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            size = list.capacity;
            memory = list.memory;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, size * sizeof(Node));
    }
    else
    {
        unsigned long long size = list.capacity * sizeof(Node);
        Allocator* allocator = g_Allocator_14D40B538;
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x14033fc00 symbol=NewTreeNode_14033FC00 status=cleaned name=NewTreeNode subsys=network
extern "C" Index NewTreeNode_14033FC00(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m13

// --- Merged from zqnt_storage.cpp ---
namespace src_m14 {
// Network: allocates and initializes per-client network storage.
extern "C" void (*InitLock_141296970)(void*);

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Allocate)(Allocator*, size_t);
    }* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" const void* g_ClientVtable_141349808[];
extern "C" const void* g_ClientSecondaryVtable_141348EC8[];
extern "C" const void* g_ClientBufferBaseVtable_14132BC40[];
extern "C" const void* g_ClientBufferVtable_1413490D8[];
extern "C" bool GetOverflow_1401F9930(void*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(void*, ptrdiff_t);
extern "C" void* ClearClientStorage_14119FFD0(void*, int, size_t);

template <typename T>
__forceinline T& Field(byte* storage, size_t offset)
{
    return *reinterpret_cast<T*>(storage + offset);
}
}

// @decomp va=0x14030c660 symbol=InitializeClientStorage_14030C660 status=cleaned name=InitializeClientStorage subsys=network
extern "C" DECOMP_NOINLINE void* InitializeClientStorage_14030C660(byte* client)
{
    Field<const void*>(client, 0) = g_ClientVtable_141349808;
    Field<const void*>(client, 8) = g_ClientSecondaryVtable_141348EC8;

    Field<volatile u64>(client, 0x186a8) = 0;
    Field<volatile u64>(client, 0x186b0) = 0;
    Field<volatile u64>(client, 0x186b8) = 0;
    Field<volatile u16>(client, 0x186d0) = 0;
    Field<unsigned>(client, 0x186f8) &= ~3u;
    Field<decltype(&GetOverflow_1401F9930)>(client, 0x186e8) = GetOverflow_1401F9930;
    Field<decltype(&PutOverflow_14047F000)>(client, 0x186f0) = PutOverflow_14047F000;
    auto* first = reinterpret_cast<u64*>(client + 0x48718);
    Field<u64>(client, 0x186c0) = 0;
    Field<u64>(client, 0x186c8) = 0;
    Field<unsigned>(client, 0x186d4) = 0;
    Field<u64>(client, 0x186e0) = 0;
    Field<u64>(client, 0x186d8) = 0;
    if (first)
    {

        memset(first, 0, 8);
    }

    Field<u64>(client, 0x48720) = 0;
    _WriteBarrier();
    Field<u64>(client, 0x48728) = 0;
    Field<u64>(client, 0x48730) = 0;
    Field<unsigned>(client, 0x48738) = 0;
    Field<u64>(client, 0x48750) = 0;
    Field<unsigned>(client, 0x48758) = 0;
    Field<u64>(client, 0x48760) = 0;
    Field<u64>(client, 0x48768) = 0;
    Field<u64>(client, 0x48770) = 0;
    Field<unsigned>(client, 0x48778) = 0;

    Field<const void* volatile>(client, 0x487c0) = g_ClientBufferBaseVtable_14132BC40;
    auto* allocator = g_Allocator_14D40B538;
    Field<u64>(client, 0x48840) = 0;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    auto* storage = allocator->methods->Allocate(allocator, 0xc0001);
    Field<unsigned>(client, 0x48868) = 0;
    Field<void*>(client, 0x4a3c8) = storage;
    InitLock_141296970(client + 0x48800);

    Field<u16>(client, 0x48848) = 0;
    _WriteBarrier();
    Field<u64>(client, 0x4884c) = 0;
    Field<u64>(client, 0x48854) = 0;
    Field<u64>(client, 0x48870) = 0;
    Field<u64>(client, 0x48878) = 0;
    Field<unsigned>(client, 0x48860) = 0;
    Field<u64>(client, 0x48880) = 0;
    Field<byte>(client, 0x4a088) = 0;
    Field<byte>(client, 0x4a3d0) = 0;
    Field<int>(client, 0x4885c) = -1;
    Field<unsigned>(client, 0x48864) = 0;
    ClearClientStorage_14119FFD0(client + 0x4a0c8, 0, 0x300);
    ClearClientStorage_14119FFD0(client + 0x48888, 0, 0x1800);
    Field<const void*>(client, 0x487c0) = g_ClientBufferVtable_1413490D8;
    auto* tail = reinterpret_cast<u64*>(client + 0x4a404);
    if (tail)
    {

        memset(tail, 0, 8);
        memset(tail + 1, 0, 8);
    }
    return client;
}
} // namespace src_m14

// --- Merged from zqnt_tree32.cpp ---
namespace src_m15 {
// Source Engine network: NewTreeNode implementation.

namespace
{
using Index = unsigned short;

struct Node
{
    Index left, right, parent, tag;
    unsigned long long reserved[2];
    Index data;
    Index reservedTail[3];
};
struct Iterator
{
    Index index;
    Iterator(Index i) : index(i) {}
};
struct Tree
{
    void* compare;
    Node* memory;
    long long capacity;
    long long growSize;
    Index root, count, firstFree;
    Iterator last;
    Node* elements;

    bool Valid(const Iterator& it) const { return it.index < (Index)capacity; }
    Iterator Next(const Iterator& it) const
    {
        Index next = it.index + 1;
        return Valid(next) ? Iterator(next) : Iterator(0xffff);
    }
    Iterator First() const { return Valid(0) ? Iterator(0) : Iterator(0xffff); }
};
struct Allocator
{
    virtual void Reserved0() = 0;
    virtual Node* Allocate(unsigned long long size) = 0;
    virtual void Reserved2() = 0;
    virtual Node* Reallocate(Node* memory, unsigned long long size) = 0;
};
}
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();

static __forceinline void Grow(Tree& list)
{
    long long step = list.growSize;
    if (step < 0)
        return;
    long long requested = list.capacity + 1;
    long long capacity = list.capacity;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((Index)capacity < requested)
    {
        if (!(Index)capacity && requested <= 0xffff)
            --capacity;
        else
        {
            if ((Index)requested != requested)
                return;
            while ((Index)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    Node* memory = list.memory;
    Allocator* allocator = g_Allocator_14D40B538;
    list.capacity = capacity;
    if (memory)
    {
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            memory = list.memory;
            capacity = list.capacity;
            g_Allocator_14D40B538 = allocator;
        }
        list.memory = allocator->Reallocate(memory, capacity * sizeof(Node));
    }
    else
    {
        unsigned long long size = capacity * sizeof(Node);
        if (!allocator)
            g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc();
        list.memory = allocator->Allocate(size);
    }
}

// @decomp va=0x1402CE0F0 symbol=NewTreeNode_1402CE0F0 status=cleaned name=NewTreeNode subsys=network
extern "C" __declspec(noinline) Index NewTreeNode_1402CE0F0(Tree* tree)
{
    Index index;
    if (tree->firstFree == 0xffff)
    {
        Iterator it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        if (!tree->Valid(it))
        {
            Grow(*tree);
            it = tree->Valid(tree->last) ? tree->Next(tree->last) : tree->First();
        }
        tree->last = it;
        index = tree->last.index;
    }
    else
    {
        index = tree->firstFree;
        tree->firstFree = tree->memory[tree->firstFree].right;
    }
    _ReadWriteBarrier();
    tree->memory[index].data = 0xffff;
    tree->elements = tree->memory;
    return index;
}
} // namespace src_m15

// --- Merged from zqnt_tree_shutdown.cpp ---
namespace src_m16 {
// Network: purges and shuts down cached network trees.

namespace
{
using Tree = ContainerPurge::Tree<u32>;
using LargeTree = ContainerPurge::Tree<u64>;

extern "C" void TreePurge_1403629A0(LargeTree*);
extern "C" void TreeFreeValues_140362D00(Tree*);
extern "C" void TreeFreeValues_140362AF0(Tree*);
extern "C" void TreeRemoveAll_140362FA0(Tree*);
extern "C" void TreeRemoveAll_140362F10(Tree*);

struct TreeEntry
{
    Tree tree;
    void* elements;
};

struct TreeCache
{
    TreeEntry first[192];
    TreeEntry second[40];
    LargeTree index;
};

extern "C" TreeCache g_TreeCache_1635942F0;

template<void (*Clear)(Tree*)>
static FORCEINLINE void PurgeTree(Tree& tree)
{
    Clear(&tree);
    tree.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree.memory);
    tree.lastAllocated = static_cast<u32>(-1);
}

template<void (*FreeValues)(Tree*), void (*Clear)(Tree*), size_t N>
static FORCEINLINE void DestroyTrees(TreeEntry (&entries)[N])
{
    TreeEntry* end = entries + N;
    for (size_t remaining = N; remaining;)
    {
        Tree& tree = (--end)->tree;
        --remaining;
        FreeValues(&tree);
        PurgeTree<Clear>(tree);
        PurgeTree<Clear>(tree);
        BufferCleanup::Purge(tree.memory);
    }
}
}

// @decomp va=0x14035fde0 symbol=ShutdownTreeCache_14035FDE0 status=cleaned name=ShutdownTreeCache subsys=network
extern "C" DECOMP_NOINLINE void ShutdownTreeCache_14035FDE0()
{
    auto& cache = g_TreeCache_1635942F0;
    TreePurge_1403629A0(&cache.index);
    BufferCleanup::Purge(cache.index.memory);
    DestroyTrees<TreeFreeValues_140362D00, TreeRemoveAll_140362FA0>(cache.second);
    DestroyTrees<TreeFreeValues_140362AF0, TreeRemoveAll_140362F10>(cache.first);
}
} // namespace src_m16

// --- Merged from zqnt_update_var.cpp ---
namespace src_m17 {
// Network: CLC_AntiCheat::ReadFromBuffer deserializer.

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

    FORCEINLINE s64 Position() const
    {
        if (!start) return 0;
        s64 bits = 8 * ((byteCount & 3) + (next - start) * 4 - 4) + (32 - available);
        return bits < bitCount ? bits : bitCount;
    }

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

extern "C" void ReadBits_14047A470(MessageReader*, void*, int);

struct CLC_AntiCheat
{
    byte header[32];
    byte* payload;
    int length;
    byte data[1];
};

// @decomp va=0x140353a70 symbol=CLC_AntiCheat_Read status=cleaned name=CLC_AntiCheat::ReadFromBuffer subsys=network
extern "C" DECOMP_NOINLINE bool CLC_AntiCheat_Read(CLC_AntiCheat* msg, MessageReader* reader)
{
    msg->payload = msg->data;
    msg->length = static_cast<s16>(reader->Read(16));
    ReadBits_14047A470(reader, msg->data, msg->length * 8);
    return !reader->overflow;
}
} // namespace src_m17

// --- Merged from zqnt_vector.cpp ---
namespace src_m18 {
// Network: parses a vector token sequence from a text parser.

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
    int errors, stopped;
    const byte *type;
    void *destination;
};
extern "C" bool Scan_140444130(Parser *, Token *);
extern "C" bool ExpectedToken_140444710(Parser *, const char *);
extern "C" const char *g_Real_1413136B8;
extern "C" const char *g_TokenNames_141313680[];
extern "C" bool Report_140444620(Parser *, Token *);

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
            memcpy(token.text, "String too long to fit in a token", 34);
            return false;
        }
    }
    return true;
}

static FORCEINLINE void Restore(Parser *p)
{
    p->cursor = p->savedCursor;
    p->line = p->savedLine;
    p->newline = p->savedNewline;
    p->first = p->savedFirst;
    p->start = p->savedStart;
    p->savedCursor = nullptr;
    p->savedLine = 0;
}

static FORCEINLINE bool ReadNumber(Parser *p, Token &value)
{
    p->first = true;
    if (!Read(p, value))
        return false;
    if (value.kind == 7)
        return true;
    if (value.kind == 6)
    {
        value.real = double(value.integer);
        value.kind = 7;
        return true;
    }
    return ExpectedToken_140444710(p, g_Real_1413136B8);
}

static FORCEINLINE bool Require(Parser *p, int kind)
{
    Token token;
    bool ok;
    if (!Read(p, token))
    {
        if (p->stopped)
            ok = false;
        else
            ok = Report_140444620(p, &token);
    }
    else if (token.kind != kind)
        ok = ExpectedToken_140444710(p, g_TokenNames_141313680[kind]);
    else
        return true;
    _ReadWriteBarrier();
    return ok;
}
}

// @decomp va=0x140302030 symbol=ParseVector_140302030 status=cleaned name=ParseVector subsys=network
extern "C" DECOMP_NOINLINE bool ParseVector_140302030(Parser *p)
{
    unsigned count = *p->type - 4;
    Token token;
    float components[4];
    if (!Read(p, token))
        goto failed;
    if (token.kind == 36)
    {
        for (unsigned i = 0; i < count; ++i)
        {
            if (!ReadNumber(p, token) || !Require(p, i + 1 == count ? 38 : 13))
                goto failed;
            float number = _mm_cvtss_f32(_mm_set_ss(float(token.real)));
            components[unsigned(_mm_cvtsi128_si32(_mm_cvtsi32_si128(i)))] = number;
        }
    }
    else
    {
        Restore(p);
        for (unsigned i = 0; i < count; ++i)
        {
            if (!ReadNumber(p, token))
                goto failed;
            float number = _mm_cvtss_f32(_mm_set_ss(float(token.real)));
            components[unsigned(_mm_cvtsi128_si32(_mm_cvtsi32_si128(i)))] = number;
        }
    }
    memcpy(p->destination, components, sizeof(float) * count);
    return true;
failed:
    return false;
}
} // namespace src_m18

// --- Merged from zqnt_version.cpp ---
namespace src_m19 {
// Network: handles a persistence version response transaction.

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
union Version
{
    u64 value;
    u32 legacy;
};

extern "C" Token g_Tokens_14C064490[513];
extern "C" Transaction g_Transactions_14C113490[513];
extern "C" Version g_Version_1634F44F8;
extern "C" int g_State_1634F44F0, g_Handle_1634F4620, g_Serial_1634F4624;
extern "C" char g_Message_1634F4500[256];
extern "C" int Format_14047CBE0(char *, size_t, const char *, ...);
extern "C" size_t FormatText_14029A840(char *, const char *, ...);
extern "C" size_t FormatNetworkText_14035D3E0(char *, const char *, ...);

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
}

// @decomp va=0x14035ccf0 symbol=HandleVersionResponse_14035CCF0 status=cleaned name=HandleVersionResponse subsys=network
extern "C" DECOMP_NOINLINE bool HandleVersionResponse_14035CCF0(Transaction *transaction, int query)
{
    const char *operation = query ? "query" : "upload";
    char version[256];
    if (!g_Version_1634F44F8.value)
        Format_14047CBE0(version, sizeof(version), "INVALID-%d", g_Version_1634F44F8.legacy);
    else if (g_Version_1634F44F8.value <= 0xffff)
        Format_14047CBE0(version, sizeof(version), "LEGACY-%d", static_cast<volatile Version &>(g_Version_1634F44F8).legacy);
    else
        Format_14047CBE0(version, sizeof(version), "DG-%016llX", g_Version_1634F44F8.value);
    Transaction *active = Lookup(g_Handle_1634F4620);
    int status = active ? active->response->status : -1;
    if (status == 200)
    {
        if (StartsWith(transaction->response->text, "OK_PRESENT", 10))
        {
            FormatText_14029A840(g_Message_1634F4500, "Persistence: version %s present on server (%s).", version, operation);
            g_State_1634F44F0 = 2;
            return true;
        }
        if (StartsWith(transaction->response->text, "OK_NOT_PRESENT", 14) && query)
        {
            g_State_1634F44F0 = 3;
            return true;
        }
    }
    const char *text = transaction->response->text;
    if (status != 200)
        FormatText_14029A840(g_Message_1634F4500, "HTTP %s status %d(0x%08x) \"%.128s\"", operation, status, status, text);
    else
        // The original call supplies only two arguments for this three-field diagnostic.
        FormatNetworkText_14035D3E0(g_Message_1634F4500, "Unexpected %s response %s \"%.128s\"", operation, text);

    active = Lookup(g_Handle_1634F4620);
    int serial = active ? active->request->serial : -1;
    if (serial == g_Serial_1634F4624)
        g_State_1634F44F0 = 6;
    return false;
}
} // namespace src_m19

// --- Merged from zqsl_community.cpp ---
namespace src_m20 {
namespace
{
using NetworkValues::Value;
struct Community
{
    int id;
    bool active;
    char name[64], tag[16], motd[256];
    byte pad[3];
    byte open;
    byte reserved[0x3c4 - 0x159];
    float start, end;
    bool inHappyHour, invites, chat;
    float xpRate;
    unsigned short port;
    int population;
    char room[64], host[128];
    byte tail[0x1c];
};
static_assert(sizeof(Community) == 0x4b8, "Community size");
struct Lock { void* value; };

struct GroupStore { Community* current; Community groups[1]; };
extern "C" GroupStore g_Store_141845ED8;
extern "C" int g_Count_141845ED4;
extern "C" bool g_Changed_141845E61;
extern "C" const char* g_Open_14171A580[];
extern "C" Lock g_Lock_14C063640;
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(Lock*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(Lock*);
extern "C" double Time_140466C00();
extern "C" void LocalizeText_14031E900(const char*, char*, int);
extern "C" int Compare_1411BE9F4(const char*, const char*);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE const Value* Find(const Value* entry, const char* key)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
            return (const Value*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)entry));
        entry = entry->next;
    }
    return nullptr;
}

static FORCEINLINE bool ReadInt(const Value* values, const char* key, int* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64))
    {
        *out = static_cast<int>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

template<typename Result = bool, size_t N>
static FORCEINLINE Result ReadText(const Value* values, const char* key, char (&out)[N])
{
    const Value* v = Find(values, key);
    if (v && v->type == 2)
    {
        Strncpy_1411BD6D0(out, v->text, N);
        out[N - 1] = 0;
        return true;
    }
    memset(out, 0, N);
    return false;
}

template<typename Number>
static FORCEINLINE const Value* ReadNumber(const Value* entry, const char* key, Number& result)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
        {
            if (_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)entry)))
                result = static_cast<Number>(entry->number);
            break;
        }
        entry = entry->next;
        if (!entry)
            return nullptr;
    }
    return entry;
}

static FORCEINLINE Community* GetGroup(int id)
{
    for (int i = 0; i < g_Count_141845ED4; ++i)
        if (g_Store_141845ED8.groups[i].id == id)
            return &g_Store_141845ED8.groups[i];
    return nullptr;
}
}

namespace
{
struct BrowseEntry
{
    int id, users;
    char name[64], tag[16];
    byte membership;
    bool pending, verified;
    byte hardware;
    s64 creator;
};
static_assert(sizeof(BrowseEntry) == 104, "Community browse entry stride");
extern "C" const char* g_Names_1412FF740[8];
extern "C" BrowseEntry g_BrowseEntries_1418465D0[17];
extern "C" unsigned g_BrowseCount_1418465CC;
extern "C" int g_BrowseStart_141846CB8;
extern "C" int g_BrowseEnd_141846CBC;
extern "C" int g_BrowseTotal_141846CC0;

// @decomp va=0x140325870 symbol=ReadBrowseEntry_140325870 status=cleaned name=ReadBrowseEntry subsys=network
extern "C" DECOMP_NOINLINE bool ReadBrowseEntry_140325870(BrowseEntry* entry, const Value* values)
{
    ReadInt(values, "id", &entry->id);
    ReadText(values, "name", entry->name);
    ReadText(values, "clantag", entry->tag);
    char hardware[16];
    ReadText(values, "creatorHardware", hardware);
    byte platform;
    for (unsigned index = 0; index < 8; ++index)
    {
        if (!V_stricmp_Unrolled(g_Names_1412FF740[index], hardware))
        {
            platform = static_cast<byte>(index);
            goto found;
        }
    }
    _ReadWriteBarrier();
    platform = 8;
found:
    entry->hardware = platform;
    GetInt64_14031E7F0(values, "creatorUID", &entry->creator);
    ReadInt(values, "users", &entry->users);
    char membership[32];
    ReadText(values, "membership", membership);
    int mode = 0;
    if (*g_Open_14171A580[0])
    {
        u64 idx = 0;
        do
        {
            if (!strcmp(g_Open_14171A580[idx], membership))
                break;
            ++mode;
            ++idx;
        } while (*g_Open_14171A580[idx]);
    }
    entry->membership = static_cast<byte>(mode);
    int verified;
    ReadInt(PointerOps::ThroughCarry(values), "verified", &verified);
    entry->verified = verified != 0;
    if (entry->name[0] == '#')
        LocalizeText_14031E900(entry->name, entry->name, sizeof(entry->name));
    entry->pending = false;
    return true;
}
}

// @decomp va=0x140325cd0 symbol=ReadBrowseCommunities status=cleaned subsys=network
extern "C" DECOMP_NOINLINE void ReadBrowseCommunities(const Value* root)
{
    g_BrowseCount_1418465CC = 0;
    int start, end, total;
    ReadInt(root->children, "start", &start);
    ReadInt(root->children, "end", &end);
    ReadInt(root->children, "total", &total);
    g_BrowseStart_141846CB8 = start;
    g_BrowseEnd_141846CBC = end;
    g_BrowseTotal_141846CC0 = total;
    if (end < start && total > 0)
        return;
    for (const Value* item = root->children; item; item = item->next)
    {
        if (item->type != 8)
            continue;
        if (g_BrowseCount_1418465CC >= 17)
            break;
        if (ReadBrowseEntry_140325870(&g_BrowseEntries_1418465D0[g_BrowseCount_1418465CC], item->children))
            ++g_BrowseCount_1418465CC;
    }
}

// @decomp va=0x140321580 symbol=ReadCommunities_140321580 status=cleaned name=ReadCommunities subsys=network
extern "C" DECOMP_NOINLINE void ReadCommunities_140321580(const Value* root)
{
    AcquireSRWLockExclusive(&g_Lock_14C063640);
    int partial;
    ReadInt(root->children, "partial", &partial);
    unsigned count = 0;
    for (const Value* entry = root->children; entry && count < 1; entry = entry->next)
    {
        if (entry->type != 8)
            continue;
        const Value* values = entry->children;
        int id;
        if (!ReadInt(values, "id", &id))
            continue;
        Community* group = nullptr;
        if (partial)
        {
            group = GetGroup(id);
            if (!group)
            {
                g_Count_141845ED4 = g_Count_141845ED4 < 0 ? g_Count_141845ED4 : 0;
                group = &g_Store_141845ED8.groups[g_Count_141845ED4];
                memset(group, 0, sizeof(*group));
                _ReadWriteBarrier();
                ++g_Count_141845ED4;
            }
        }
        if (!group)
        {
            group = &g_Store_141845ED8.groups[count];
            memset(group, 0, sizeof(*group));
        }
        group->id = id;
        char* name = group->name;
        Strncpy_1411BD6D0(name, entry->key, sizeof(group->name));
        name[63] = 0;
        bool valid = ReadText(values, "motd", group->motd);
        valid &= ReadText(values, "clantag", group->tag);
        valid &= ReadText(values, "host", group->host);
        int room = ReadText<int>(values, "room", group->room);
        valid = room & valid;
        char open[32];
        if (!ReadText(values, "open", open))
            valid = false;
        int mode = 0;
        u64 idx = 0;
        while (*g_Open_14171A580[idx])
        {
            if (!strcmp(g_Open_14171A580[idx], open))
                break;
            ++mode;
            ++idx;
        }
        group->open = (byte)mode;
        const Value* port = ReadNumber(values, "port", group->port);
        const Value* pop = ReadNumber(values, "pop", group->population);
        if (const Value* start = Find(values, "nextHappyHour"))
        {
            group->start = (float)(Time_140466C00() + start->number);
            group->inHappyHour = start->number < 0;
        }
        if (const Value* end = Find(values, "nextHappyHourEnd"))
            group->end = (float)(Time_140466C00() + end->number);
        if (const Value* rate = Find(values, "xpRate"))
            group->xpRate = (float)rate->real;
        if (const Value* invites = Find(values, "invitesAllowed"))
            group->invites = invites->number > 0;
        if (const Value* chat = Find(values, "chatAllowed"))
            group->chat = chat->number > 0;

        if (valid && port && pop)
        {
            if (*name == '#')
                LocalizeText_14031E900(name, name, sizeof(group->name));
            if (*group->motd == '#')
                LocalizeText_14031E900(group->motd, group->motd, sizeof(group->motd));
            ++count;
        }
        else
        {
            group->id = 0;
            Community* current = static_cast<Community* volatile&>(g_Store_141845ED8.current);
            if (group == current)
                current = nullptr;
            g_Store_141845ED8.current = current;
        }
    }
    if (!partial)
        g_Count_141845ED4 = count;
    g_Changed_141845E61 = true;
    ReleaseSRWLockExclusive(&g_Lock_14C063640);
}
} // namespace src_m20

// --- Merged from zqsl_copystate.cpp ---
namespace src_m21 {
using NetworkState::State;
using NetworkState::Block;

// @decomp va=0x1402d01d0 symbol=CopyState_1402D01D0 status=cleaned name=CopyState subsys=network
extern "C" DECOMP_NOINLINE void CopyState_1402D01D0(State* __restrict dst, const State* src)
#include "networksystem/client_state_copy.inl"
} // namespace src_m21

// --- Merged from zqsl_group.cpp ---
namespace src_m22 {
namespace
{
using PolygonDraw::Polygon;
struct Quad { float x[4], y[4]; };
struct Layout
{
    unsigned reserved;
    u16 count, split;
    byte pad[8];
    unsigned masks;
    unsigned unused;
    unsigned quads;
};
struct Item { byte data[96]; };
struct Group
{
    byte pad[16];
    Layout* layout;
    Item* items;
};
using PolygonDraw::Project;
using PolygonDraw::ProjectFirst_1402FE870;
using PolygonDraw::ProjectSecond_1402FEBE0;
extern "C" __declspec(noalias) void PolygonCoverage_1402FF0B0(const Polygon*, u16*, u16*);
extern "C" Polygon* ClipPolygon_1402FF270(const Polygon*, const Quad*, Polygon*);

static FORCEINLINE Polygon* Unpack(const Quad* quad, Polygon* poly)
{
    __m128 x = _mm_loadu_ps(quad->x);
    __m128 lo = _mm_unpacklo_ps(x, *reinterpret_cast<const __m128*>(quad->y));
    __m128 hi = _mm_unpackhi_ps(x, *reinterpret_cast<const __m128*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<size_t>(quad->y)))));
    __m128 swap = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_castps_si128(hi), 0x4e));
    unsigned same = _mm_movemask_ps(_mm_cmpeq_ps(swap, hi));
    _mm_storeu_ps(&poly->vertices[0].x, lo);
    poly->count = 4 - ((same + 1) >> 4);
    _mm_storeu_ps(&poly->vertices[2].x, hi);
    return poly;
}
}

// @decomp va=0x1402ff7a0 symbol=DrawGroup_1402FF7A0 status=cleaned name=DrawGroup subsys=network
extern "C" DECOMP_NOINLINE int DrawGroup_1402FF7A0(Group* group, void* context, const Polygon* clip, void* target)
{
    Layout* layout = group->layout;
    int result = 2;
    Polygon poly;
    poly.capacity = 12;
    u16 covered = 0xffff;
    u16 edges = 0xffff;
    auto* masks = reinterpret_cast<u16*>(reinterpret_cast<byte*>(layout) + layout->masks);
    auto* quads = reinterpret_cast<Quad*>(reinterpret_cast<byte*>(layout) + layout->quads);
    const unsigned initial = layout->count;
    if (initial >= 8)
        PolygonCoverage_1402FF0B0(clip, &covered, &edges);
    const auto coverage = covered, boundary = edges;
    Project project = reinterpret_cast<Project>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<size_t>(ProjectFirst_1402FE870))));
    unsigned i = 0;
    if (i < initial)
        do
        {
            if (i == layout->split)
                project = ProjectSecond_1402FEBE0;
            if (!(masks[i] & coverage))
                continue;
            Polygon* clipped = (masks[i] & boundary)
                ? ClipPolygon_1402FF270(clip, &quads[i], &poly)
                : Unpack(&quads[i], &poly);
            if (clipped)
            {
                result = 1;
                if (!SimdBatch_Transform_1402FEF50(reinterpret_cast<const __m128*>(&group->items[i]), context, clipped, static_cast<PolygonDraw::IndexBuffer*>(target), project))
                    return 0;
            }
        } while (++i < layout->count);
    return result;
}
} // namespace src_m22

// --- Merged from zqsl_inithistory.cpp ---
namespace src_m23 {
namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t) = 0;
};
extern "C" Allocator* g_Memory_14D40B538;
extern "C" Allocator* GetMemory_140462930();
struct Storage
{
    static FORCEINLINE void* operator new[](size_t size)
    {
        if (!g_Memory_14D40B538)
            g_Memory_14D40B538 = GetMemory_140462930();
        return g_Memory_14D40B538->Allocate(size);
    }
};
struct Index : Storage { int value; };
struct Mask { u64 words[2]; };
struct Word : Storage { u64 value; };
struct Record : Storage { int values[9]; };
struct Buffer
{
    int capacity, count, cursor;
    void* data;
    Buffer() : capacity(0), count(0), cursor(0), data(nullptr) {}
    ~Buffer();
};
struct Row : Storage
{
    int* indices;
    void* slots;
    Buffer parts[3];
    Row() { indices = nullptr; slots = nullptr; }
};
struct List { int count; byte pad[0x13c]; };
struct Cache
{
    u64 first, second;
    byte pad[48];
    struct Line { u64 value; byte pad[56]; } lines[4];

    FORCEINLINE void Reset()
    {
        first = 0;
        second = 0;
        for (int i = 0; i < 4; ++i)
            lines[i].value = 0;
    }
};
struct History
{
    bool enabled, active;
    int rows, length, size, bits, count;
    Index* indices;
    Record* records;
    Row* entries;
    bool filter[128][257];
    byte pad[16];
    byte scratch[0x100500];
    List primary;
    List first;
    Cache caches[2];
    byte gap[0x110b00 - 0x108ac0];
    List second;
    Word (*masks)[2];
};
static_assert(offsetof(History, masks) == 0x110c40, "");
extern "C" void InitList_14030A7B0(List*, int, int, int);
extern "C" void InitRow_140337EF0(Row*, int);
extern "C" void ResetHistory_14033A620(History*);
}

// @decomp va=0x1403397c0 symbol=InitHistory_1403397C0 status=cleaned name=InitHistory subsys=network
extern "C" DECOMP_NOINLINE void InitHistory_1403397C0(History* __restrict self, bool enabled, bool active,
    int rows, int length, int size, int bits)
{
    self->enabled = enabled;
    self->rows = rows;
    self->active = active;
    self->length = length;
    self->size = size;
    self->bits = bits;
    self->indices = new Index[length];
    InitList_14030A7B0(&self->first, length, size, bits);
    InitList_14030A7B0(&self->primary, 1, 0x4000, 0x4000);
    self->caches[0].Reset();
    self->caches[1].Reset();
    InitList_14030A7B0(&self->second, length + 1, 0x1000, 0x1000);
    self->masks = new Word[self->second.count * 128][2];
    memset(self->masks, 0, size_t(self->second.count) * 128 * sizeof(Mask));
    if (enabled)
    {
        self->records = new Record[rows * length];
        self->entries = new Row[rows];
        for (int i = 0; i < rows; ++i)
            InitRow_140337EF0(&self->entries[i], length);
    }
    ResetHistory_14033A620(self);
    memset(self->scratch, 0, sizeof(self->scratch));
    for (int i = 0; i < 128; ++i)
    {
        for (int j = 0; j < 257; ++j)
        {
            Mask masks[2];
            Mask& mask = masks[1];
            if (j >= 129)
            {
                unsigned bit = j - 129;
                mask.words[0] = ~0ull;
                mask.words[1] = ~0ull;
                mask.words[bit / 64] &= ~(1ull << (bit % 64));
            }
            else if (j >= 1)
            {
                unsigned bit = j - 1;
                memset(&mask, 0, sizeof(mask));
                mask.words[bit / 64] |= 1ull << (bit % 64);
            }
            else
            {
                mask.words[0] = ~0ull;
                mask.words[1] = ~0ull;
            }
            self->filter[i][j] = (mask.words[unsigned(i) >> 6] & _rotl64(1, _mm_cvtsi128_si64(_mm_cvtsi64_si128(i)))) == 0;
        }
    }
}
} // namespace src_m23
