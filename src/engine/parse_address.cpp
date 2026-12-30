#include <intrin.h>
#include "tier0/platform.h"

#include <string.h>

namespace
{
struct Address
{
    int type;
    byte ip[16];
    u16 port;
    byte pad, scope;
};
extern "C" char* CopyString_1411BD6D0(char*, const char*, size_t);
extern "C" bool Parse_140479BF0(Address*, const char*, bool);
extern "C" const byte g_Loopback_1412D6E80[16];
}

// @decomp va=0x140264860 symbol=ParseAddress_140264860 status=cleaned name=ParseAddress subsys=engine_core
extern "C" DECOMP_NOINLINE bool ParseAddress_140264860(const char* name, Address* out)
{
    char text[128];
    CopyString_1411BD6D0(text, name, sizeof(text));
    text[127] = 0;
    Address address;
    memset(address.ip, 0, 16);
    address.port = 0;
    address.scope = 0;
    address.type = 2;
    if (Parse_140479BF0(&address, text, true))
    {
        struct Fallback { u64 pad; byte bytes[16]; u64 tail; } storage;
        byte* empty = storage.bytes;
        memset(empty, 0, 16);
        int type = address.type - 1;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type)))
        {
            if (type == 1)
                memcpy(out->ip, address.ip, 16);
            else
                memcpy(out->ip, empty, 16);
        }
        else
            memcpy(out->ip, g_Loopback_1412D6E80, 16);
        out->port = address.port;
        out->type = 2;
        return true;
    }
    return false;
}
