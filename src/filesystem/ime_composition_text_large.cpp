// Source Engine filesystem: SetCompositionText implementation.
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

struct Input
{
    char prefix[0x1a0];
    Composition entries[32];
    char pad[0x31c];
    unsigned commands[32];
    char pad2[0x30];
    unsigned char count;
    char reserved;
    bool blocked;
    char reserved2[2];
    bool changed;
    char reserved3;
    unsigned char selected;
};
}

// @decomp va=0x14039c760 symbol=SetCompositionText_14039C760 status=cleaned name=SetCompositionText subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetCompositionText_14039C760(Input* input, const wchar_t* text, unsigned length)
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
    if (input->count < 32)
        input->commands[input->count++] = 208;
}
