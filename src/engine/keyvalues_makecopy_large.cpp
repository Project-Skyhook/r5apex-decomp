// Source Engine: KeyValues::MakeCopy deep-clone helper for strings, scalars, and child subtrees.

#include <emmintrin.h>
#include <string.h>
#include <wchar.h>
#include "tier0/platform.h"

namespace KeyValueCopy
{
struct System
{
    virtual void Slot0();
    virtual void* Alloc(int);
    virtual void Slot2();
    virtual int Symbol(const char*, bool);
    virtual const char* String(int);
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
    char* string;
    wchar_t* wideString;
    union { void* value; int number; float scalar; byte color[4]; };
    byte reserved[8];
    union
    {
        int flags;
        struct { signed char type; byte options; u16 nameHigh; };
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
using namespace KeyValueCopy;

static_assert(sizeof(Key) == 0x50, "KeyValues size");


static FORCEINLINE const char* Name(Key* key)
{
    if (key)
        return reinterpret_cast<System*>(g_KeyValues_141F105C0)->String((key->nameHigh << 8) | key->nameLow);
    return "";
}

extern "C" void CopyChildren_140475700(Key*, Key*);
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}
extern "C" void* Copy_14119E100(void*, const void*, size_t);


struct KeyStorage {};
FORCEINLINE void* operator new[](size_t bytes, KeyStorage)
{
    return Memory()->Alloc(bytes);
}


// @decomp va=0x140475760 symbol=MakeCopy_140475760 status=cleaned name=MakeCopy_140475760 subsys=engine_core
extern "C" DECOMP_NOINLINE Key* MakeCopy_140475760(Key* key)
{
    Key* copy = new Key(Name(key));
    copy->type = key->type;
    switch (key->type)
    {
    case 1:
        if (key->string)
        {
            size_t n = strlen(key->string);
            copy->string = new (KeyStorage{}) char[n + 1];
            Copy_14119E100(copy->string, key->string, n + 1);
        }
        break;
    case 5:
        if (key->wideString)
        {
            size_t n = wcslen(key->wideString);
            copy->wideString = new (KeyStorage{}) wchar_t[n + 1];
            Copy_14119E100(copy->wideString, key->wideString, (n + 1) * sizeof(wchar_t));
        }
        break;
    case 2:
        copy->number = key->number;
        break;
    case 3:
        copy->scalar = key->scalar;
        break;
    case 4:
        copy->value = key->value;
        break;
    case 6:
        for (int i = 0; i < 4; ++i)
            copy->color[i] = key->color[i];
        break;
    case 7:
        copy->string = new (KeyStorage{}) char[8];
        _mm_store_sd(reinterpret_cast<double*>(copy->string), _mm_load_sd(reinterpret_cast<const double*>(key->string)));
        break;
    }
    CopyChildren_140475700(key, copy);
    return copy;
}
