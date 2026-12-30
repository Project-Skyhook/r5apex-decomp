#include "tier0/platform.h"
#include <string.h>

namespace
{
struct System
{
    struct Methods
    {
        void* pad[23];
        const char* (*GetCommandLine)(System*);
    }* methods;
};

struct CommandArgument
{
    byte reserved[16];
    char token[512];
};
}

extern "C" const char* FindString_14119E548(const char*, const char*);
extern "C" const char* ParseToken_140328120(const char*, char*, int);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);

// @decomp va=0x140512990 symbol=CSystem_GetCommandLineParamValue status=cleaned
extern "C" DECOMP_NOINLINE bool CSystem_GetCommandLineParamValue(
    System* self, const char* name, char* output, size_t capacity)
{
    CommandArgument argument;
    const char* start = FindString_14119E548(self->methods->GetCommandLine(self), name);
    if (!start)
        return false;
    ParseToken_140328120(start + strlen(name), argument.token, sizeof(argument.token));
    Strncpy_1411BD6D0(output, argument.token, capacity - 1);
    output[capacity - 1] = 0;
    return true;
}
