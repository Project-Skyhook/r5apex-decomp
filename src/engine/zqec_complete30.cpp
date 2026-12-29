// Collects ConVar names matching the command argument prefix for console autocomplete.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct ConVar
{
    struct Methods
    {
        void* pad;
        bool (*isCommand)(ConVar*);
        bool (*hasFlag)(ConVar*, int);
        void* reserved[3];
        const char* (*name)(ConVar*);
    }* methods;
};
struct Iterator
{
    struct Methods
    {
        void (*first)(Iterator*);
        void (*next)(Iterator*);
        bool (*valid)(Iterator*);
        ConVar* (*get)(Iterator*);
        void (*destroy)(Iterator*, int);
    }* methods;
};
struct ScopedIterator
{
    Iterator* it;
    ScopedIterator(Iterator* p) : it(p) {}
    ~ScopedIterator() { it->methods->destroy(it, 1); }
    Iterator* operator->() const { return it; }
    operator Iterator*() const { return it; }
};
struct CvarSystem
{
    struct Methods
    {
        void* pad[41];
        Iterator* (*createIterator)(CvarSystem*);
    }* methods;
};
}

extern "C" CvarSystem* g_cvars_14D40B348;
extern "C" int CopyUTF8String_1401F9C10(char*, const char*, size_t);

static FORCEINLINE size_t MatchPrefix(const char* name, const char* prefix)
{
    size_t length = 0;
    while (prefix[length])
    {
        u8 a = name[length];
        u8 b = prefix[length];
        if (a != b && ((a ^ b) != 0x20 || (a | 0x20) > 'z'))
            return 0;
        ++length;
    }
    return length;
}

// @decomp va=0x140213e00 symbol=CompleteConVar_140213E00 status=cleaned name=Cmd_CompleteConVar subsys=engine_core
extern "C" int CompleteConVar_140213E00(const char* input, char out[128][128])
{
    const char* prefix = input;
    while (*prefix && *prefix != ' ')
        ++prefix;
    while (*prefix == ' ')
        ++prefix;
    if (!*prefix)
        return 0;
    size_t offset = prefix - input;
    ScopedIterator it(g_cvars_14D40B348->methods->createIterator(g_cvars_14D40B348));
    int count = 0;
    for (it->methods->first(it); it->methods->valid(it); it->methods->next(it))
    {
        ConVar* var = it->methods->get(it);
        if (var->methods->isCommand(var))
            continue;
        const char* name = var->methods->name(var);
        if (!MatchPrefix(name, prefix))
            continue;
        memcpy(out[count], input, offset);
        CopyUTF8String_1401F9C10(out[count] + offset, name, 128 - offset);
        if (++count == 128)
            break;
    }
    return count;
}
