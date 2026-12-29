// Source Engine engine: SetLaunchOptions implementation.
#include "tier0/platform.h"

namespace
{
struct KeyValues
{
    unsigned symbol : 24;
    unsigned low : 8;
    char* text;
    wchar_t* wide;
    s64 value;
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
        void* slots[7];
        int (*GetSymbol)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_Keys_141F105C0;
extern "C" void Destroy_140473210(KeyValues*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" void SetString_140474FD0(KeyValues*, const char*);

static FORCEINLINE KeyValues* NewKey(const char* name)
{
    KeyValues* key = g_Keys_141F105C0.methods->Alloc(&g_Keys_141F105C0, sizeof(KeyValues));
    if (key)
    {
        key->symbol = 0;
        reinterpret_cast<byte*>(key)[3] = 0;
        key->flags = 0;
        key->child = nullptr;
        key->peer = nullptr;
        key->chain = nullptr;
        key->text = nullptr;
        key->wide = nullptr;
        key->value = 0;
        int symbol = -1;
        int code = g_Keys_141F105C0.methods->GetSymbol(&g_Keys_141F105C0, &symbol, name, true);
        key->symbol = symbol;
        reinterpret_cast<byte*>(key)[3] = byte(code);
        key->high = u16(code >> 8);
    }
    else
        key = nullptr;
    return key;
}

struct Command
{
    int reserved, count;
    byte storage[0x408];
    const char* args[64];
};
static KeyValues* g_LaunchOptions_14B37CA68;
extern "C" const char* Format_140210860(const char*, ...);
}

// @decomp va=0x14023b600 symbol=SetLaunchOptions_14023B600 status=cleaned name=SetLaunchOptions subsys=engine_core
extern "C" DECOMP_NOINLINE void SetLaunchOptions_14023B600(const Command* __restrict cmd)
{
    KeyValues* old = g_LaunchOptions_14B37CA68;
    if (old)
    {
        Destroy_140473210(old);
        g_Keys_141F105C0.methods->Free(&g_Keys_141F105C0, old);
    }
    g_LaunchOptions_14B37CA68 = NewKey("LaunchOptions");
    for (int i = 0; i < cmd->count; ++i)
    {
        const char* arg = i >= 0 && i < cmd->count ? cmd->args[i] : "";
        const char* name = Format_140210860("Arg%d", i);
        KeyValues* key = FindKey_1404744E0(g_LaunchOptions_14B37CA68, name, true);
        if (key)
            SetString_140474FD0(key, arg);
    }
}
