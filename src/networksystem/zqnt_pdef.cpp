// Network: receives and stores a persistence definition transaction.
#include "tier0/platform.h"
#include <string.h>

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
