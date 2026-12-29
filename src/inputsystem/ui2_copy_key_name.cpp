// Source Engine inputsystem: CInputWin32::vfunc_3 (CopyKeyName) implementation.
#include "tier0/platform.h"

namespace
{
struct ButtonCode
{
    u16 key;
    char name[1];
};

struct Keyboard
{
    void* reserved[2];
    ButtonCode* keys[1];
};
}

// @decomp va=0x14051dfd0 symbol=CopyKeyName_14051DFD0 status=cleaned name=CInputWin32::vfunc_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CopyKeyName_14051DFD0(Keyboard* keyboard, int index, char* output, int capacity)
{
    if (!output)
        return;
    const intp limit = capacity;
    if (limit <= 0)
        return;
    intp i = 0;
    do
    {
        const char ch = keyboard->keys[index]->name[i];
        output[i] = ch;
        if (!ch)
            break;
        ++i;
    } while (i < limit);
}


