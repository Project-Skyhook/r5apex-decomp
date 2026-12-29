// Source Engine vphysics: NextBlock implementation.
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
}

// @decomp va=0x140593410 symbol=NextBlock_140593410 status=cleaned name=NextBlock subsys=physics
extern "C" DECOMP_NOINLINE void NextBlock_140593410(Parser* parser)
{
    TokenBuffer buffer;
    char value[1024];
    char* key = buffer.key;
    while (parser->current)
    {
        parser->Read(key, value);
        if (!strcmp(value, "{"))
        {
            strcpy(parser->block, key);
            return;
        }
    }
}
