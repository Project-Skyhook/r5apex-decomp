#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct IPv6 { byte data[16]; };
struct Endpoint
{
    int type;
    IPv6 ip;
    u16 port;
    byte pad;
    bool flag;
};
struct Address
{
    u16 family, port;
    unsigned flow;
    IPv6 ip;
};
struct AddressInfo
{
    int flags, family, type, protocol;
    size_t length;
    char *name;
    Address *address;
    AddressInfo *next;
};
extern "C" {
int Format_14047CBE0(char*, int, const char*, ...);
char* CopyText_1411BD6D0(char*, const char*, size_t);
char* First_14119E744(char*, int);
char* Last_14119EA10(char*, int);
int Parse_1411ADD80(const char*);
__declspec(dllimport) int inet_pton(int, const char*, void*);
__declspec(dllimport) int getaddrinfo(const char*, const char*, const AddressInfo*, AddressInfo**);
__declspec(dllimport) void freeaddrinfo(AddressInfo*);
}
}

// @decomp va=0x140479bf0 symbol=ParseEndpoint_140479BF0 status=cleaned name=ParseEndpoint_140479BF0 subsys=engine_core
extern "C" DECOMP_NOINLINE bool ParseEndpoint_140479BF0(Endpoint* out, const char* text, bool resolve)
{
    memset(&out->ip, 0, sizeof(out->ip));
    out->port = 0;
    out->flag = false;
    out->type = 2;
    if (!text) return false;
    unsigned port = 0;
    char buffer[128];
    CopyText_1411BD6D0(buffer, text, sizeof(buffer));
    buffer[127] = 0;
    char* host = buffer;
    char* suffix = buffer;
    if (*host == '[')
    {
        ++host;
        suffix = First_14119E744(host, ']');
        if (suffix) *suffix++ = 0;
    }
    if (suffix)
    {
        char* colon = Last_14119EA10(suffix, ':');
        if (colon && First_14119E744(suffix, ':') == colon)
        {
            *colon = 0;
            port = Parse_1411ADD80(colon + 1);
        }
    }
    out->port = _rotl16(u16(port), 8);
    bool success = false;
    char* p = host;
    if (First_14119E744(host, ':'))
    {
        for (; *p; ++p)
            if (!((*p >= '0' && *p <= ':') || (*p >= 'A' && *p <= 'F') || (*p >= 'a' && *p <= 'f') || *p == '.'))
                break;
        if (!*p)
        {
            if (inet_pton(23, host, &out->ip) <= 0)
                goto lookup;
            goto found;
        }
    }
    {
        char* p = host;
        for (; *p; ++p)
            if (!((*p >= '0' && *p <= '9') || *p == '.'))
                break;
        if (!*p)
        {
            char mapped[128];
            Format_14047CBE0(mapped, 128, "::FFFF:%s", host);
            if (inet_pton(23, mapped, &out->ip) > 0)
                goto found;
        }
    }
lookup:
    if (resolve)
    {
        {
            AddressInfo* result = nullptr;
            AddressInfo hints = {};
            hints.family = 23;
            hints.flags = 0x900;
            if (getaddrinfo(host, nullptr, &hints, &result))
            {
                freeaddrinfo(result);
                return false;
            }
            out->ip = result->address->ip;
            freeaddrinfo(result);
        }
    found:
        success = true;
    }
    return success;
}

