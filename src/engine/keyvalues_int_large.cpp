// Source Engine: KeyValues constructors/initializers attaching one or two integer child fields.

#include "tier0/platform.h"

namespace KeyValuePair
{
struct System
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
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
    union { void* value; int integer; };
    byte reserved[8];
    union
    {
        int flags;
        struct { byte type, options; u16 nameHigh; };
    };
    Key* peer;
    Key* child;
    Key* chain;

    FORCEINLINE void Init(const char* name)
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
using namespace KeyValuePair;


extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);

static FORCEINLINE void SetField(Key* key, const char* field, int value)
{
    if (Key* child = FindKey_1404744E0(key, field, true))
    {
        child->integer = value;
        child->type = 2;
    }
}

// @decomp va=0x140472fb0 symbol=InitKeyValueInt_140472FB0 status=cleaned name=InitKeyValueInt_140472FB0 subsys=engine_core
extern "C" DECOMP_NOINLINE Key* InitKeyValueInt_140472FB0(Key* key, const char* name, const char* field, int value)
{
    key->Init(name);
    SetField(key, field, value);
    return key;
}

// @decomp va=0x140473140 symbol=InitKeyValueInt_140473140 status=cleaned name=InitKeyValueInt_140473140 subsys=engine_core
extern "C" DECOMP_NOINLINE Key* InitKeyValueInt_140473140(Key* key, const char* name, const char* field, int value, const char* second, int other)
{
    key->Init(name);
    SetField(key, field, value);
    SetField(key, second, other);
    return key;
}
