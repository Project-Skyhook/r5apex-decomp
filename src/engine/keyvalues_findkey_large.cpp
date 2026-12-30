// Source Engine: KeyValues::FindKey child lookup by symbol with optional node creation.

#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"

namespace KeyValueTree
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Slot2();
    virtual int Symbol(const char*, bool);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual int GetSymbol(int*, const char*, bool);
};
extern "C" byte g_KeyValues_141F105C0[];

struct Key
{
    unsigned symbol : 24;
    unsigned nameLow : 8;
    void* string;
    void* wideString;
    void* value;
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    static FORCEINLINE Key* Next(Key* key) { return key ? key->peer : nullptr; }
    Key* child;
    Key* chain;
    void* data;

    static void* operator new(size_t size) noexcept
    {
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->Alloc(int(size));
    }

    FORCEINLINE Key(const char* name)
    {
        symbol = 0;
        nameLow = 0;
        flags = 0;
        child = nullptr;
        peer = nullptr;
        chain = nullptr;
        string = nullptr;
        wideString = nullptr;
        value = nullptr;
        int id = -1;
        int exact = reinterpret_cast<System*>(g_KeyValues_141F105C0)->GetSymbol(&id, name, true);
        symbol = id;
        nameLow = exact;
        nameHigh = exact >> 8;
    }
};
}
using namespace KeyValueTree;

static_assert(sizeof(Key) == 0x50, "KeyValues size");

static FORCEINLINE Key* NewKey(const char* name)
{
    return new Key(name);
}

extern "C" const char* FindChar_14119E744(const char*, int);
extern "C" void* Copy_14119E100(void*, const void*, size_t);

// @decomp va=0x1404744e0 symbol=FindKey_1404744E0 status=cleaned name=KeyValues::FindKey subsys=engine_core
extern "C" DECOMP_NOINLINE Key* FindKey_1404744E0(Key* key, const char* name, bool create)
{
    if (!key)
        return nullptr;
    if (!name || !*name)
        return key;

    char part[256];
    const char* slash = FindChar_14119E744(name, '/');
    const char* field = name;
    if (slash)
    {
        // The caller supplies path components shorter than the local buffer.
        size_t length = slash - name;
        Copy_14119E100(part, name, length);
        part[length] = 0;
        field = part;
    }

    int symbol = reinterpret_cast<System*>(g_KeyValues_141F105C0)->Symbol(field, create);
    if (symbol == -1)
        return nullptr;
    Key* last = nullptr;
    Key* node = key->child;
    for (; node; node = node->peer)
    {
        last = node;
        if (node->symbol == symbol)
            break;
    }
    if (!node && key->chain)
        node = FindKey_1404744E0(key->chain, name, false);
    if (!node)
    {
        if (create)
        {
            node = NewKey(field);
            if (last)
                last->peer = node;
            else
                key->child = node;
            node->peer = nullptr;
            key->type = 0;
        }
        else
            return nullptr;
    }

    if (slash)
        return FindKey_1404744E0(node, slash + 1, create);
    return node;
}
