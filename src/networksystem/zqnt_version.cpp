// Network: handles a persistence version response transaction.
#include "tier0/platform.h"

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
