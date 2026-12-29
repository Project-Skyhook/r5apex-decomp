// Network client connection setup.
#include "tier0/platform.h"
#include <string.h>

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



