// Animation: parses map token data.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Entity
{
    struct Methods
    {
        void* slots[28];
        void (*Finish)(Entity*);
        void (*KeyValue)(Entity*, const char*, const char*);
    }* methods;
};
struct Data
{
    const char* start;
    void* reserved;
    const char* cursor;
};
extern "C" const char* ParseToken_14083B530(const char*, char*);
extern "C" void CopyString_1411BD6D0(char*, const char*, size_t);

static FORCEINLINE const char* Next(const char* p, char* token)
{
    *token = 0;
    if (!p)
        return nullptr;
    return ParseToken_14083B530(p, token);
}

static FORCEINLINE bool ReadPair(Data* data, char* key, char* value)
{
    char token[2048];
    const char* saved = data->cursor;
    data->cursor = Next(saved, token);
    if (*token == '}')
    {
        data->cursor = saved;
        return false;
    }
    if (!data->cursor)
        return false;
    CopyString_1411BD6D0(key, token, 2048);
    key[2047] = 0;
    size_t len = strlen(key);
    while (len && key[len - 1] == ' ')
    {
        key[len - 1] = 0;
        --len;
    }
    data->cursor = Next(data->cursor, token);
    if (!data->cursor || *token == '}')
        return false;
    CopyString_1411BD6D0(value, token, 2048);
    value[2047] = 0;
    return true;
}
}

// @decomp va=0x1407d57a0 symbol=ParseMapData_1407D57A0 status=cleaned name=ParseMapData subsys=animation
extern "C" DECOMP_NOINLINE void ParseMapData_1407D57A0(Entity* self, Data* data)
{
    char key[2048], value[2048];
    data->cursor = data->start;
    if (ReadPair(data, key, value))
    do
    {
        self->methods->KeyValue(self, key, value);
    } while (ReadPair(data, key, value));
    self->methods->Finish(self);
}
