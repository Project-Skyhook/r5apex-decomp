// Engine client: resolves the selected name into a KeyValues entry.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    union { s64 value; int number; };
    size_t reserved;
    union
    {
        unsigned flags;
        struct
        {
            byte type, options;
            u16 high;
        };
    };
    KeyValues* peer;
    KeyValues* child;
    KeyValues* chain;
    size_t extra;
};
static_assert(sizeof(KeyValues) == 80, "KeyValues layout");
struct KeySystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Alloc)(KeySystem*, size_t);
        void (*Free)(KeySystem*, KeyValues*);
        void* slot3;
        const char* (*Name)(KeySystem*, int);
        void* slots[5];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);


extern "C" KeyValues *g_Playlists_166EEDFB8;
extern "C" KeyValues *SelectKey_140279730(KeyValues *, bool, bool);
}

// @decomp va=0x1401fe7f0 symbol=GetSelectedName_1401FE7F0 status=cleaned name=GetSelectedName subsys=engine_core
extern "C" NOINLINE const char *GetSelectedName_1401FE7F0(void *, const char *name, bool a, bool b)
{
    if (!name || !*name)
        return nullptr;
    auto *key = FindKey_1404744E0(g_Playlists_166EEDFB8, name, false);
    if (!key)
        return nullptr;
    key = SelectKey_140279730(key, a, b);
    if (!key)
        return nullptr;
    return g_Keys_141F105C0.methods->Name(&g_Keys_141F105C0, (key->high << 8) | key->low);
}
