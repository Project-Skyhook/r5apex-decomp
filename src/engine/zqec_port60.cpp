// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>
#include <cstring>

namespace
{
struct Cmd
{
    struct Methods
    {
        void* pad[11];
        int (*Find)(Cmd*, const char*);
        const char* (*Get)(Cmd*, int);
    }* methods;
};
struct Address
{
    int type;
    byte ip[16];
    unsigned short port;
    byte extra, flags;
    FORCEINLINE void Clear()
    {
        memset(ip, 0, sizeof(ip));
        port = 0;
        flags = 0;
        type = 2;
    }
};
template<class T> struct Vector
{
    T* data;
    s64 capacity, grow;
    int count;
};
struct Parsed
{
    char* data;
    s64 capacity, grow, size;
    Vector<void> a,b;
    Vector<float> values;
    void* next;
    bool error;
};
struct Console
{
    void* vtable;
    Console* self;
    Vector<void> clients;
    s64 socket;
    Address local;
    char password[256];
    Address listen;
    bool enabled, secure;
};
extern "C"
{
extern Cmd g_Command_141F07600;
extern bool g_Ready_167208B0D;
extern byte g_Default_160676D78[];
extern void* g_Methods_14132C008[];
void Copy_1411BD6D0(char*, const char*, size_t);
void Set_14047FA30(Parsed*, const char*, size_t);
void Grow_1401C8320(Parsed*, s64);
bool Parse_140427510(Parsed*, char**);
void Free_1404298B0(Parsed*);
void Start_1402DA920(Console**, Address*);
}
static FORCEINLINE Cmd* Command()
{
    Cmd* cmd = &g_Command_141F07600;
    if (!g_Ready_167208B0D)
        cmd = nullptr;
    return cmd;
}
static FORCEINLINE int ReadPort(const char* value)
{
    alignas(16) Parsed p;
    p.data = nullptr;
    p.capacity = 0;
    p.grow = 0;
    p.size = 0;
    Set_14047FA30(&p, value, value ? strlen(value) + 1 : 0);
    p.a.data = nullptr;
    p.a.capacity = 0;
    p.a.grow = 0;
    p.a.count = 0;
    p.b.data = nullptr;
    p.b.capacity = 0;
    p.b.grow = 0;
    p.b.count = 0;
    p.values.data = nullptr;
    p.values.capacity = 0;
    p.values.grow = 0;
    p.next = nullptr;
    p.error = false;
    p.values.count = 0;
    if (!p.size)
    {
        p.size = 1;
        if (p.capacity < 1)
        {
            Grow_1401C8320(&p, 1 - p.capacity);
            p.size = p.capacity < 1 ? p.capacity : p.size;
        }
        *p.data = 0;
    }
    char* cursor = p.data;
    float result = cursor && Parse_140427510(&p, &cursor) && p.values.count == 1 ? *p.values.data : -1.0f;
    Free_1404298B0(&p);
    return int(result);
}
}

// @decomp va=0x14025a760 symbol=NetConsole_14025A760 status=cleaned name=sub_14025a760 subsys=engine_core
extern "C" DECOMP_NOINLINE Console* NetConsole_14025A760(Console* c)
{
    c->vtable = g_Methods_14132C008;
    Vector<void>* clients = &c->clients;
    clients->data = nullptr;
    clients->capacity = 0;
    clients->grow = 0;
    clients->count = 0;
    c->local.Clear();
    c->socket = -1;
    c->self = c;
    c->listen.Clear();
    c->enabled = c->secure = false;
    Cmd* cmd = Command();
    if (int i = cmd->methods->Find(cmd, "-netconpassword"))
    {
        char* password = c->password;
        cmd = Command();
        Copy_1411BD6D0(password, cmd->methods->Get(cmd, i+1), sizeof(c->password));
        password[255] = 0;
        c->secure = true;
    }
    cmd = Command();
    if (int i = cmd->methods->Find(cmd, "-netconport"))
    {
        cmd = Command();
        const char* value = cmd->methods->Get(cmd, i+1);
        memcpy(&c->listen, g_Default_160676D78, sizeof(Address));
        int port = ReadPort(value);
        if (port > 0)
        {
            c->listen.port = _rotl16(port, 8);
            c->enabled = true;
            Start_1402DA920(&c->self, &c->listen);
        }
    }
    return c;
}
