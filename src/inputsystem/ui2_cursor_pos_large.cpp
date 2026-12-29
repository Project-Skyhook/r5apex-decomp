// Source Engine inputsystem: CInputWin32::vfunc_78 (SetCursorPosInternal) implementation.
#include "tier0/platform.h"

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
};
struct Context
{
    byte reserved[0x510];
    Panel* mouseFocus;
    byte pad[24];
    Panel* modal;
    int x, y, cursorX, cursorY;
    byte state[17];
    bool dispatching;
    byte pad55a[0x7e];
    int index;
    int reservedEnd;
};
static_assert(sizeof(Context) == 0x5e0, "Context size");
struct Input
{
    byte reserved[0x368];
    Context defaultContext;
    Context* contexts;

    FORCEINLINE Context* Current()
    {
        int index = defaultContext.index;
        return index == -1 ? &defaultContext : contexts + index;
    }
};

struct Key
{
    byte reserved[24];
    int value;
    byte pad[12];
    byte type;
    byte other[39];
};
struct KeySystem
{
    struct Methods
    {
        void* slot;
        Key* (*Allocate)(KeySystem*, int);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* slots[23];
        void (*PostMessage)(VGui*, Panel*, Key*, Panel*, float);
        void (*Dispatch)(VGui*);
    }* methods;
};
extern "C" KeySystem g_KeyValues_141F105C0;
extern "C" VGui g_VGui_1641E5740;

static FORCEINLINE Key* Allocate()
{
    return g_KeyValues_141F105C0.methods->Allocate(&g_KeyValues_141F105C0, sizeof(Key));
}

static FORCEINLINE void Post(Panel* target, Key* key)
{
    g_VGui_1641E5740.methods->PostMessage(&g_VGui_1641E5740, target, key, nullptr, 0.0f);
}

struct Cursor
{
    struct Methods
    {
        void* slots[9];
        void (*Reset)(Cursor*, void*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* slots[69];
        void (*Update)(Surface*, int);
    }* methods;
};
extern "C" Cursor* g_Cursor_14D40B350;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void* g_Capture_14D4108C0;
extern "C" Key* InitPair_140473140(Key*, const char*, const char*, int, const char*, int);
extern "C" Key* FindKey_1404744E0(Key*, const char*, bool);
}

// @decomp va=0x14051e0e0 symbol=SetCursorPosInternal_14051E0E0 status=cleaned name=CInputWin32::vfunc_78 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool SetCursorPosInternal_14051E0E0(Input* input, int x, int y, bool force)
{
    Key* memory = Allocate();
    Key* key = memory ? InitPair_140473140(memory, "SetCursorPosInternal", "xpos", x, "ypos", y) : nullptr;
    if (Key* value = FindKey_1404744E0(key, "forceUpdate", true))
    {
        value->value = force;
        value->type = 2;
    }
    Post(reinterpret_cast<Panel*>(-1), key);
    if (input->Current()->dispatching)
    {
        Context* context = input->Current();
        context->cursorX = x;
        context->cursorY = y;
    }
    if (g_Capture_14D4108C0)
    {
        g_Cursor_14D40B350->methods->Reset(g_Cursor_14D40B350, &g_Capture_14D4108C0);
        g_Surface_14D40B3B0->methods->Update(g_Surface_14D40B3B0, 0);
    }
    return false;
}
