#include "tier0/platform.h"

namespace
{
struct Response { byte pad[8]; int code; byte reserved[20]; const char* body; };
struct Request { byte pad[8]; Response* response; };
struct Option { byte pad[0x6c]; int value; };
extern "C" Option* g_SkipStatus_141743B88;
extern "C" const char* Find_14119E548(const char*, const char*);
extern "C" int Compare_1411BC620(const char*, const char*, size_t);
static FORCEINLINE bool Space(char c)
{
    return c == '\t' || c == '\r' || c == '\n' || c == ' ';
}
}

// @decomp va=0x140273020 symbol=Http_HasResponse status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE bool Http_HasResponse(const Request* request)
{
    const Response* response = request->response;
    if (response->code != 200 || !response->body || !*response->body)
        return false;
    if (!g_SkipStatus_141743B88->value)
    {
        const char* status = Find_14119E548(response->body, "\"status\"");
        if (status)
        {
            const char* p = status + 8;
            while (Space(*p))
                ++p;
            if (*p == ':')
            {
                ++p;
                while (Space(*p))
                    ++p;
                Compare_1411BC620(p, "\"ok\"", 4);
            }
        }
    }
    return true;
}
