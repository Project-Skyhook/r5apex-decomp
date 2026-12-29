// Source Engine: Recursively merges source KeyValues entries into a destination node.
#include "tier0/platform.h"

namespace KeyMerge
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


    static FORCEINLINE const char* Name(Key* key)
    {
        if (key)
            return reinterpret_cast<System*>(g_KeyValues_141F105C0)->String((key->nameHigh << 8) | key->nameLow);
        return "";
    }
};
}
using namespace KeyMerge;
extern "C" Key* MakeCopy_140475760(Key*);
extern "C" int __cdecl strcmp(const char*, const char*);

// @decomp va=0x140475c60 symbol=RecursiveMerge_140475C60 status=cleaned name=RecursiveMerge subsys=engine_core
extern "C" DECOMP_NOINLINE void RecursiveMerge_140475C60(Key* key, Key* base)
{
    for (Key* source = base->child; source; source = source->peer)
    {
        bool found = false;
        Key* child = key->child;
        for (; child; child = child->peer)
        {
            if (!strcmp(Key::Name(source), Key::Name(child)))
            {
                RecursiveMerge_140475C60(child, source);
                found = true;
                break;
            }
        }
        if (!found)
        {
            Key* copy = MakeCopy_140475760(source);
            if (!key->child)
                key->child = copy;
            else
            {
                Key* last = key->child;
                while (Key::Next(last))
                    last = Key::Next(last);
                last->peer = copy;
            }
        }
    }
}
