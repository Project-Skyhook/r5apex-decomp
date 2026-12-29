// Clears server state, resets signon buffers, and rebinds server DLL class entries.
#include <intrin.h>
#include "tier0/platform.h"
#include <string.h>
#include <emmintrin.h>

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

