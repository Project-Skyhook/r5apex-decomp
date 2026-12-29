// @decomp-ltcg
#include "tier0/platform.h"
#include <cstring>
#include <intrin.h>

namespace
{
struct Address
{
    int type;
    byte ip[16];
    unsigned short port;
    byte extra, flags;
};
struct Var
{
    struct Methods
    {
        void* pad[14];
        void (*Text)(Var*, const char*);
        void* unused;
        void (*Int)(Var*, int);
    }* methods;
    byte pad[0x50];
    const char* text;
    byte gap[12];
    int value;
};
struct Host
{
    byte pad[32];
    int flags, unknown[3];
    Var* parent;
};
struct Socket { int port, spare, handle, flags, reserved; };

extern "C"
{
extern bool g_Enabled_14B37C52C, g_Offline_14B37BF87;
extern double g_Time_14B37C838;
extern Address g_Default_160676D78;
extern Host g_Host_14173C928;
extern Var *g_Address_141738488, *g_Server_141734E18, *g_Client_141739778;
extern Socket* g_Sockets_160695908;
void Reset_1402672A0();
void Close_140267A50();
int Compare_1411C3A50(const char*, const char*);
void Copy_1411BD6D0(char*, const char*, size_t);
extern int (*HostName_141296F50)(char*, int);
void Resolve_140264860(char*, Address*);
const char* Format_140479A80(Address*, bool);
struct Memory
{
    struct Methods { void* pad[5]; void (*Free)(Memory*, void*); }* methods;
};
extern Memory* g_Memory_14D40B538;
Memory* Init_140462930();
extern Var* g_Choice_14173F168;
extern bool g_Loaded_160697BF0;
struct String { char* data; s64 capacity, grow, size; };
struct Hosts { String* data; s64 capacity, grow; int count; };
struct Choices { byte* data; s64 capacity, grow; int count; };
extern Hosts g_Hosts_160697BF8;
extern Choices g_Choices_160697C18;
void Load_1402673D0(int, Hosts*, Choices*);
void Add_1401E2C00(Hosts*);
void Append_1401E1080(Choices*, int);
void Clear_1401E2E60(Hosts*);
void Set_14047FA30(String*, const char*, size_t);
int Bind_1402649E0(const char*, int*);
void Error_140464C60(const char*, ...);
static FORCEINLINE void Release(void* p)
{
    if (!g_Memory_14D40B538)
        g_Memory_14D40B538 = Init_140462930();
    g_Memory_14D40B538->methods->Free(g_Memory_14D40B538, p);
}
// The last argument allows retrying with an ephemeral port.
static DECOMP_NOINLINE void Open_140267610(int index, int port, int fallback, int, int, bool retry)
{
    Hosts hosts = {};
    Choices choices = {};
    Var* parent = g_Host_14173C928.parent;
    const char* name = g_Host_14173C928.flags & 0x1000 ? "FCVAR_NEVER_AS_STRING" : parent->text ? parent->text : "";
    String host = {};
    Set_14047FA30(&host, name, name ? strlen(name) + 1 : 0);
    Add_1401E2C00(&hosts);
    *hosts.data = {};
    name = host.size ? host.data : "";
    Set_14047FA30(hosts.data, name, name ? strlen(name) + 1 : 0);
    if (host.grow >= 0 && host.data)
        Release(host.data);
    Append_1401E1080(&choices, 1);
    *choices.data = 0;
    if (!g_Loaded_160697BF0)
    {
        g_Loaded_160697BF0 = true;
        Load_1402673D0(0, &g_Hosts_160697BF8, &g_Choices_160697C18);
    }
    for (int i = 0; i < g_Hosts_160697BF8.count; ++i)
    {
        String& source = g_Hosts_160697BF8.data[i];
        int n = hosts.count;
        Add_1401E2C00(&hosts);
        hosts.data[n] = {};
        name = source.size ? source.data : "";
        Set_14047FA30(&hosts.data[n], name, name ? strlen(name) + 1 : 0);
        int j = choices.count;
        Append_1401E1080(&choices, 1);
        choices.data[j] = g_Choices_160697C18.data[i];
    }
    Socket& socket = g_Sockets_160695908[index];
    if (!socket.port)
    {
        int bound = 0;
        for (int i = 0; i < hosts.count; ++i)
        {
            name = hosts.data[i].size ? hosts.data[i].data : "";
            bound = port ? port : fallback;
            byte id = choices.data[i];
            socket.handle = Bind_1402649E0(name, &bound);
            if (!socket.handle && retry)
            {
                bound = -1;
                socket.handle = Bind_1402649E0(name, &bound);
            }
            if (socket.handle)
            {
                g_Choice_14173F168->methods->Int(g_Choice_14173F168, id);
                break;
            }
        }
        if (socket.handle)
            g_Sockets_160695908[index].port = bound;
        else
            Error_140464C60("Failed to allocate a network port");
    }
    if (choices.grow >= 0 && choices.data)
        Release(choices.data);
    Clear_1401E2E60(&hosts);
    if (hosts.grow >= 0 && hosts.data)
        Release(hosts.data);
}
}
}

// @decomp va=0x140267b80 symbol=Refresh_140267B80 status=cleaned name=sub_140267b80 subsys=engine_core
extern "C" DECOMP_NOINLINE void Refresh_140267B80()
{
    Reset_1402672A0();
    g_Time_14B37C838 = 0;
    if (g_Enabled_14B37C52C)
    {
        Close_140267A50();
        Address& address = g_Default_160676D78;
        memset(address.ip, 0, sizeof(address.ip));
        address.port = 0;
        address.type = 0;
        address.flags = 0;
        if (!g_Offline_14B37BF87)
        {
            char name[512];
            Var* parent = g_Host_14173C928.parent;
            int never = g_Host_14173C928.flags & 0x1000;
            const char* value = never ? "FCVAR_NEVER_AS_STRING" : parent->text ? parent->text : "";
            if (Compare_1411C3A50(value, "localhost"))
            {
                value = never ? "FCVAR_NEVER_AS_STRING" : parent->text ? parent->text : "";
                Copy_1411BD6D0(name, value, sizeof(name));
                name[511] = 0;
            }
            else
            {
                HostName_141296F50(name, sizeof(name));
                name[511] = 0;
                Resolve_140264860(name, &address);
            }
            const char* text = Format_140479A80(&address, true);
            g_Address_141738488->methods->Text(g_Address_141738488, text);
        }
        Open_140267610(1, g_Server_141734E18->value, 37015, 0, 0, false);
        g_Server_141734E18->methods->Int(g_Server_141734E18, g_Sockets_160695908[1].port);
        Open_140267610(0, g_Client_141739778->value, 37005, 0, 0, true);
        Open_140267610(3, -1, -1, 0, 0, true);
    }
    else
        Close_140267A50();
}
