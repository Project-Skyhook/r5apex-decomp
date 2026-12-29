// Source Engine filesystem: SetPreeditText implementation.
#include "tier0/platform.h"
#include <wchar.h>

namespace
{
struct Composition
{
    union
    {
        wchar_t text[66];
        struct
        {
            wchar_t characters[64];
            unsigned length;
        };
    };
    char pad[16];
};

struct Unknown
{
    virtual int QueryInterface(const void*, void**) = 0;
    virtual unsigned AddRef() = 0;
    virtual unsigned Release() = 0;
};

struct ContextOwner : Unknown
{
    virtual void StartComposition() = 0;
    virtual void EnumCompositions() = 0;
    virtual void FindComposition() = 0;
    virtual void TakeOwnership() = 0;
    virtual void TerminateComposition(void*) = 0;
};

struct Input
{
    char prefix[0x58];
    Unknown* context;
    void* manager;
    void* composition;
    char padding[8];
    Composition entries[2];
    char pad[0x159c];
    unsigned commands[32];
    char pad2[0x30];
    unsigned char count;
    char reserved;
    bool blocked;
    char reserved2;
    bool changed;
    char reserved3[2];
    unsigned char selected;
};
}

extern "C" {
extern const char ContextOwnerId_1412ECCA0[];
void SetCompositionText_14039C760(Input*, const wchar_t*, unsigned);
void RequestImeEdit_14039CAC0(Input*);
}

// @decomp va=0x14039c640 symbol=SetPreeditText_14039C640 status=cleaned name=SetPreeditText subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetPreeditText_14039C640(Input* input, const wchar_t* text, unsigned length)
{
    if (input->blocked)
        return;

    Composition& entry = input->entries[input->selected];
    if (length)
    {
        wcsncpy(entry.text, text, 63);
        if (length >= 63)
            entry.text[64] = 0;
        else
            entry.text[length] = 0;
    }
    entry.length = length;
    input->changed = true;
    if (input->entries[input->selected].length == 63 && input->composition)
    {
        ContextOwner* owner;
        if (input->context->QueryInterface(ContextOwnerId_1412ECCA0, reinterpret_cast<void**>(&owner)) >= 0)
        {
            owner->TerminateComposition(input->composition);
            owner->Release();
        }
        SetCompositionText_14039C760(input, input->entries[input->selected].text, input->entries[input->selected].length);
        RequestImeEdit_14039CAC0(input);
    }
    if (input->count < 32)
        input->commands[input->count++] = 207;
}
