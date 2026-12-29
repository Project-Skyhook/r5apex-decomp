// Source Engine vscript: GetLiteralIndex and GetSymbolIndex implementations.
#include "tier0/platform.h"

namespace
{
struct RefCounted
{
    virtual void Destroy() = 0;
    virtual void Release() = 0;
    u32 refs;
};

struct Object
{
    u32 type;
    u32 flags;
    union
    {
        RefCounted* ref;
        int integer;
    };


    FORCEINLINE void Set(int value)
    {
        if (type & 0x08000000u)
        {
            RefCounted* old = ref;
            type = 0x05000002;
            flags = 0;
            ref = nullptr;
            integer = value;
            if (--old->refs == 0)
                old->Release();
        }
        else
        {
            type = 0x05000002;
            flags = 0;
            ref = nullptr;
            integer = value;
        }
    }
};

struct ObjectPtr : Object
{
    FORCEINLINE ObjectPtr() { type = 0x01000001; flags = 0; ref = nullptr; }
    FORCEINLINE ~ObjectPtr()
    {
        if ((type & 0x08000000u) && --ref->refs == 0)
            ref->Release();
    }
};
struct State
{
    byte pad[0x43a8];
    void* symbols;
    byte pad2[0xa0];
    void* literals;
    byte pad3[0x34];
    int literalCount;
    int symbolCount;
};
extern "C" bool Lookup_140B373C0(void*, const Object*, Object*);
extern "C" void Insert_140B37490(void*, const Object*, const Object*);
}

// @decomp va=0x141084fe0 symbol=GetLiteralIndex_141084FE0 status=cleaned name=GetLiteralIndex subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int GetLiteralIndex_141084FE0(State* state, const Object* key)
{
    ObjectPtr index;
    if (!Lookup_140B373C0(state->literals, key, &index))
    {
        index.Set(state->literalCount);
        Insert_140B37490(state->literals, key, &index);
        ++state->literalCount;
    }
    return index.integer;
}

// @decomp va=0x1410850b0 symbol=GetSymbolIndex_1410850B0 status=cleaned name=GetSymbolIndex subsys=squirrel_vm
extern "C" DECOMP_NOINLINE int GetSymbolIndex_1410850B0(State* state, const Object* key)
{
    ObjectPtr index;
    if (!Lookup_140B373C0(state->symbols, key, &index))
    {
        index.Set(state->symbolCount);
        Insert_140B37490(state->symbols, key, &index);
        ++state->symbolCount;
    }
    return index.integer;
}
