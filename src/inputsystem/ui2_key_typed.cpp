// Source Engine inputsystem: CInputWin32::vfunc_85 (DispatchKeyTyped) implementation.
#include "tier0/platform.h"

namespace
{
struct Context
{
    byte state[0x15a];
    byte typed[108];
    byte fields[0x36a];
};
static_assert(sizeof(Context) == 0x530, "Input context prefix size");

struct Input
{
    byte fields[0x368];
    Context defaultContext;
    byte state[0xa8];
    int activeContext;
    struct ContextEntry
    {
        Context state;
        byte reserved[0xb0];
    }* contexts;
};

struct KeyValues;
struct KeyValuesSystem
{
    struct Methods
    {
        void* reserved;
        KeyValues* (*Allocate)(KeyValuesSystem*, size_t);
    }* methods;
};
extern "C" KeyValuesSystem g_KeyValues_141F105C0;
extern "C" KeyValues* InitKeyValueInt_140472FB0(KeyValues*, const char*, const char*, int);
extern "C" void PostIMEMessage_14051FC50(Input*, KeyValues*);
}

// @decomp va=0x14051f9b0 symbol=DispatchKeyTyped_14051F9B0 status=cleaned name=CInputWin32::vfunc_85 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void DispatchKeyTyped_14051F9B0(Input* input, u16 code)
{
    int index = input->activeContext;
    Context* state = index == -1 ? &input->defaultContext : &input->contexts[index].state;
    if (code <= sizeof(state->typed) - 1)
        state->typed[code] = 1;

    KeyValues* message = g_KeyValues_141F105C0.methods->Allocate(&g_KeyValues_141F105C0, 0x50);
    if (message)
        message = InitKeyValueInt_140472FB0(message, "KeyTyped", "unichar", code);
    PostIMEMessage_14051FC50(input, message);
}
