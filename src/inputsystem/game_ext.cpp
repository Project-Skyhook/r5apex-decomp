// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from ui2_copy_key_name.cpp ---
namespace src_u0 {
// Source Engine inputsystem: CInputWin32::vfunc_3 (CopyKeyName) implementation.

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
} // namespace src_u0

// --- Merged from ui2_cursor_pos_large.cpp ---
namespace src_u1 {
// Source Engine inputsystem: CInputWin32::vfunc_78 (SetCursorPosInternal) implementation.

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
} // namespace src_u1

// --- Merged from ui2_ime_candidates_large.cpp ---
namespace src_u2 {
// Source Engine inputsystem: CInputWin32::vfunc_42 (ShowIMECandidates) and CInputWin32::vfunc_43 (UpdateIMECandidates) implementations.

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
} // namespace src_u2

// --- Merged from ui2_ime_hide_large.cpp ---
namespace src_u3 {
// Source Engine inputsystem: CInputWin32::vfunc_44 (HideIMECandidates) implementation.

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

static FORCEINLINE void HideCandidates(Input* input, const char* name)
{
    int index = input->defaultContext.index;
    Context* context = index == -1 ? &input->defaultContext : input->contexts + index;
    if (context)
        PostIMEMessage_14051FC50(input, NewKey(name));
    void* old = input->candidates;
    if (old)
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = CreateAllocator_140462930();
        g_Allocator_14D40B538->methods->Free(g_Allocator_14D40B538, old);
        input->candidates = nullptr;
    }
}
}


// @decomp va=0x140521090 symbol=HideIMECandidates_140521090 status=cleaned name=CInputWin32::vfunc_44 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void HideIMECandidates_140521090(Input* input)
{
    HideCandidates(input, "DoHideIMECandidates");
}
} // namespace src_u3

// --- Merged from ui2_key_typed.cpp ---
namespace src_u4 {
// Source Engine inputsystem: CInputWin32::vfunc_85 (DispatchKeyTyped) implementation.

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
} // namespace src_u4

// --- Merged from ui2_modal_subtree.cpp ---
namespace src_u5 {
// Source Engine inputsystem: IsPanelInModalSubtree implementation.

namespace
{
struct Panel
{
    struct Methods
    {
        void* reserved[48];
        bool (*HasParent)(Panel*, Panel*);
    }* methods;
};

struct ModalState
{
    byte fields[0x530];
    Panel* modalPanel;
    byte state[0x22];
    bool restrictToSubtree;
    byte padding[5];
    Panel* modalSubtree;

};


struct Input
{
    byte reserved[0x368];
    ModalState defaultContext;
    byte state[0x70];
    int currentContext;
    struct Context
    {
        ModalState modal;
        byte tail[0x78];
    }* contexts;

    FORCEINLINE ModalState* Current()
    {
        return currentContext == -1 ? &defaultContext : &contexts[currentContext].modal;
    }
};
}

// @decomp va=0x14051d8a0 symbol=IsPanelInModalSubtree_14051D8A0 status=cleaned name=IsPanelInModalSubtree subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool IsPanelInModalSubtree_14051D8A0(Input* input, Panel* panel)
{
    if (!panel)
        return true;
    ModalState* context = input->Current();
    if (context->modalSubtree)
    {
        const bool hasParent = panel->methods->HasParent(panel, context->modalSubtree);
        const bool restrictToSubtree = context->restrictToSubtree;
        if (hasParent)
            return restrictToSubtree;
        return !restrictToSubtree;
    }
    return true;
}
} // namespace src_u5
