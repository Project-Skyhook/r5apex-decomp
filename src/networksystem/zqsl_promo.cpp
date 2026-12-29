#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace
{
struct Value
{
    const char* key;
    unsigned type;
    union { s64 number; const char* text; };
    const Value* next;
};
struct Promos
{
    unsigned protocol, version;
    char package[260], mini[260], layout[3072];
};
struct CVar { byte pad[108]; int value; };
struct UI
{
    struct Methods
    {
        void* pad[156];
        void (*Update)(UI*);
    }* methods;
};

extern "C" Promos g_Promos_14C063680;
extern "C" CVar* g_Enabled_141845228;
extern "C" UI* g_UI_14B37C3C0;
extern "C" int Compare_1411BE9F4(const char*, const char*);
extern "C" char* Strncpy_1411BD6D0(char*, const char*, size_t);
extern "C" void LoadPromo_140316AB0(int, const char*);

static FORCEINLINE const Value* Find(const Value* entry, const char* key)
{
    while (entry)
    {
        if (!Compare_1411BE9F4(entry->key, key))
            break;
        entry = entry->next;
    }
    return entry;
}

static FORCEINLINE bool ReadUnsigned(const Value* values, const char* key, unsigned* out)
{
    const Value* v = Find(values, key);
    if (v && (v->type == 32 || v->type == 64 || v->type == 128))
    {
        *out = static_cast<unsigned>(v->number);
        return true;
    }
    *out = 0;
    return false;
}

template<size_t N>
static FORCEINLINE bool ReadText(const Value* values, const char* key, char (&out)[N])
{
    const Value* v = Find(values, key);
    if (v && v->type == 2)
    {
        Strncpy_1411BD6D0(out, v->text, N);
        out[N - 1] = 0;
        return true;
    }
    memset(out, 0, N);
    return false;
}
}

// @decomp va=0x1403278e0 symbol=UpdatePromos_1403278E0 status=cleaned name=UpdatePromos subsys=network
extern "C" DECOMP_NOINLINE void UpdatePromos_1403278E0(const Value* values)
{
    auto& promos = g_Promos_14C063680;
    unsigned protocol, version;
    bool valid = ReadUnsigned(values, "prot", &protocol);
    if (!protocol)
        return;
    valid = valid && ReadUnsigned(values, "version", &version);
    _ReadWriteBarrier();
    if (!version)
        return;
    if (valid && !ReadText(values, "layout", promos.layout))
        valid = false;
    if (g_Enabled_141845228->value)
    {
        if (ReadText(values, "promoRpak", promos.package) && *promos.package)
            LoadPromo_140316AB0(2, promos.package);
        if (ReadText(values, "miniPromoRpak", promos.mini) && *promos.mini)
            LoadPromo_140316AB0(1, promos.mini);
    }
    if (valid)
    {
        promos.version = version;
        promos.protocol = protocol;
        g_UI_14B37C3C0->methods->Update(g_UI_14B37C3C0);
    }
}
