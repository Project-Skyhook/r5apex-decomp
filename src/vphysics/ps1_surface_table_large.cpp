// Source Engine vphysics: CVPhysicsParse::vfunc_6 (ParseSurfaceTable) implementation.
#include "tier0/platform.h"
#include <string.h>
#include <stdlib.h>

namespace
{
extern "C" const char* ParseToken_140328120(const char*, char*, int);

struct TokenBuffer
{
    byte reserved[16];
    char key[1024];
};

struct Parser
{
    void** methods;
    const char* current;
    char block[1024];

    FORCEINLINE void Read(char* key, char* value)
    {
        char token[1024];
        const char* next = ParseToken_140328120(current, token, sizeof(token));
        if (ptrdiff_t(strlen(token)) < 1024)
        {
            strncpy(key, token, 1024);
            key[1023] = 0;
            _strlwr(key);
        }
        if (strcmp(key, "}") == 0)
            *value = 0;
        else
        {
            next = ParseToken_140328120(next, token, sizeof(token));
            if (ptrdiff_t(strlen(token)) < 1024)
            {
                strncpy(value, token, 1024);
                value[1023] = 0;
                _strlwr(value);
            }
        }
        current = next;
    }
};

struct Surfaces
{
    struct Methods
    {
        void* reserved[3];
        int (*Index)(Surfaces*, const char*);
    }* methods;
};
extern "C" Surfaces* g_SurfaceProps_14171F278;
extern "C" void NextBlock_140593410(Parser*);
}

// @decomp va=0x140594b30 symbol=ParseSurfaceTable_140594B30 status=cleaned name=CVPhysicsParse::vfunc_6 subsys=physics
extern "C" DECOMP_NOINLINE void ParseSurfaceTable_140594B30(Parser* parser, int* table)
{
    TokenBuffer buffer;
    char value[1024];
    char* key = buffer.key;
    *key = 0;
    while (parser->current)
    {
        parser->Read(key, value);
        if (*key == '}')
        {
            NextBlock_140593410(parser);
            return;
        }
        int surface = g_SurfaceProps_14171F278->methods->Index(g_SurfaceProps_14171F278, key);
        int index = atoi(value);
        if (index < 128)
            table[index] = surface;
    }
}
