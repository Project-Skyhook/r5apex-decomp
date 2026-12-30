// Source Engine: KeyValues constructors/initializers attaching wide-string or uint64 child fields.

#include "tier0/platform.h"

namespace KeyValueInit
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
    void* value;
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
using namespace KeyValueInit;

extern "C" void SetWString_1404750F0(Key*, const char*, const wchar_t*);

// @decomp va=0x140472e70 symbol=InitKeyValueWString_140472E70 status=cleaned name=InitKeyValueWString_140472E70 subsys=engine_core
extern "C" DECOMP_NOINLINE Key* InitKeyValueWString_140472E70(Key* key, const char* name, const char* field, const wchar_t* value)
{
    key->Init(name);
    SetWString_1404750F0(key, field, value);
    return key;
}

extern "C" void SetUint64_140475240(Key*, const char*, u64);

// @decomp va=0x140472f10 symbol=InitKeyValueUint64_140472F10 status=cleaned name=InitKeyValueUint64_140472F10 subsys=engine_core
extern "C" DECOMP_NOINLINE Key* InitKeyValueUint64_140472F10(Key* key, const char* name, const char* field, u64 value)
{
    key->Init(name);
    SetUint64_140475240(key, field, value);
    return key;
}

// @decomp va=0x140472d40 symbol=KeyValues_InitName status=cleaned subsys=engine_core
extern "C" DECOMP_NOINLINE Key* KeyValues_InitName(Key* key, const char* name)
{
    key->Init(name);
    return key;
}
