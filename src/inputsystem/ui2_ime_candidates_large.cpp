// Source Engine inputsystem: CInputWin32::vfunc_42 (ShowIMECandidates) and CInputWin32::vfunc_43 (UpdateIMECandidates) implementations.
#include "tier0/platform.h"

namespace InputMessage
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
using namespace InputMessage;

static_assert(sizeof(Key) == 0x50, "KeyValues size");

static FORCEINLINE Key* NewKey(const char* name)
{
    return new Key(name);
}


namespace
{
struct Context
{
    byte data[0x5d8];
    int index;
    int reserved;
};
struct Input
{
    byte reserved[0x368];
    Context defaultContext;
    Context* contexts;
    byte pad[0x38];
    void* candidates;
};
struct Allocator
{
    struct Methods
    {
        void* slots[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void PostIMEMessage_14051FC50(Input*, Key*);

static FORCEINLINE void UpdateCandidates(Input* input, const char* name)
{
    void* old = input->candidates;
    if (old)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, old);
        input->candidates = nullptr;
    }
    int index = input->defaultContext.index;
    Context* context = index == -1 ? &input->defaultContext : input->contexts + index;
    if (context)
        PostIMEMessage_14051FC50(input, NewKey(name));
}
}

// @decomp va=0x140520f70 symbol=ShowIMECandidates_140520F70 status=cleaned name=CInputWin32::vfunc_42 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ShowIMECandidates_140520F70(Input* input)
{
    UpdateCandidates(input, "DoShowIMECandidates");
}

// @decomp va=0x1405211b0 symbol=UpdateIMECandidates_1405211B0 status=cleaned name=CInputWin32::vfunc_43 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void UpdateIMECandidates_1405211B0(Input* input)
{
    UpdateCandidates(input, "DoUpdateIMECandidates");
}
