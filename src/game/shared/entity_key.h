#pragma once

#include "tier0/platform.h"
#include <cstring>

namespace EntityKey
{
extern "C" const char* Token_14083B530(const char*, char*);
extern "C" void Copy_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE bool GetKey(const char* text, const char* key, char* value, char* token)
{
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text, token);
        if (token[0] == '}')
            break;
        if (!strcmp(token, key))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text, token);
            Copy_1411BD6D0(value, token, 2048);
            value[2047] = 0;
            return true;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text, token);
    }
    return false;
}
}
