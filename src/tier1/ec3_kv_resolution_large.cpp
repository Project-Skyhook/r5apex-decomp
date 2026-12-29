// Source Engine tier1: KeyValues__ProcessResolutionKeys implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Key
{
    unsigned symbol : 24;
    unsigned low : 8;
    byte pad[38];
    u16 high;
    Key* peer;
    Key* child;
};

struct Symbols
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual const char* Name(int);
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int Intern(int&, const char*, bool);
};
extern "C" byte g_Symbols_141F105C0[];
extern "C" char* FindString_14047C870(const char*, const char*);
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
extern "C" void DeleteKey_140475A30(Key*);

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x)
                return 0;
        }
        else
        {
            if (!y)
                return x - y;
            if (x >= 'A' && x <= 'Z')
                x += 32;
            if (y >= 'A' && y <= 'Z')
                y += 32;
            if (x != y)
                return x - y;
        }
    }
}

static DECOMP_NOINLINE void Remove_140474890(Key* parent, Key* key)
{
    if (!key)
        return;
    if (parent->child == key)
        parent->child = key->peer;
    else
    {
        Key* prev = parent->child;
        while (prev->peer && prev->peer != key)
            prev = prev->peer;
        if (prev->peer)
            prev->peer = key->peer;
    }
    key->peer = nullptr;
}
}

// @decomp va=0x140477e90 symbol=ApplyResolutionSuffix status=cleaned name=KeyValues__ProcessResolutionKeys subsys=engine_core
extern "C" DECOMP_NOINLINE bool ApplyResolutionSuffix(Key* parent, const char* suffix)
{
    if (!suffix)
        return false;
    if (!parent || !parent->child)
        return false;
    for (Key* key = parent->child; key; key = key->peer)
    {
        ApplyResolutionSuffix(key, suffix);
        if (!FindString_14047C870(reinterpret_cast<Symbols*>(g_Symbols_141F105C0)->Name(key->low | (key->high << 8)), suffix))
            continue;
        char name[128];
        strncpy(name, reinterpret_cast<Symbols*>(g_Symbols_141F105C0)->Name(key->low | (key->high << 8)), sizeof(name));
        name[127] = 0;
        char* ending = FindString_14047C870(name, suffix);
        if (!ending || Compare_140466D30(ending, suffix))
            continue;
        *ending = 0;
        if (Key* old = FindKey_1404744E0(parent, name, false))
        {
            Remove_140474890(parent, old);
            DeleteKey_140475A30(old);
        }
        int symbol = -1;
        int exact = reinterpret_cast<Symbols*>(g_Symbols_141F105C0)->Intern(symbol, name, true);
        key->symbol = symbol;
        key->low = exact;
        key->high = u16(exact >> 8);
    }
    return true;
}
