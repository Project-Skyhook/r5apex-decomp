#include "tier0/platform.h"
#include <string.h>

extern "C" const char* ParseToken_140328120(const char*, char*, int);
extern "C" char* CopyText_1411BD6D0(char*, const char*, size_t);
extern "C" char* LowerCase_1411C1878(char*);

namespace
{
struct TokenBuffer
{
    byte reserved[16];
    char key[1024];
};

static FORCEINLINE void CopyToken(char* output, const char* token)
{
    if (static_cast<ptrdiff_t>(strlen(token)) < 1024)
    {
        CopyText_1411BD6D0(output, token, 1024);
        output[1023] = 0;
        LowerCase_1411C1878(output);
    }
}

}

// @decomp va=0x1405967c0 symbol=Phys_ParseKeyValuePair status=cleaned name=Phys_ParseKeyValuePair subsys=physics
extern "C" DECOMP_NOINLINE const char* Phys_ParseKeyValuePair(const char* data, char* key, char* value)
{
    TokenBuffer buffer;
    char* token = buffer.key;
    data = ParseToken_140328120(data, token, 1024);
    CopyToken(key, token);
    if (!strcmp(key, "}"))
    {
        *value = 0;
        return data;
    }

    data = ParseToken_140328120(data, token, 1024);
    CopyToken(value, token);
    return data;
}
