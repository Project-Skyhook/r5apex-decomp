#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: VScriptUITerm.
// ---------------------------------------------------------------------------

namespace ClientUiShutdown
{
struct Allocator;
struct Methods
{
    void* reserved[5];
    void (*free)(Allocator*, void*);
};
struct Allocator { Methods* methods; };
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

struct Storage
{
    void* memory;
    u64 capacity;
    s64 growSize;

    ~Storage()
    {
        if (growSize >= 0)
        {
            if (memory)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_Allocator_14D40B538->methods->free(g_Allocator_14D40B538, memory);
                memory = nullptr;
            }
            capacity = 0;
        }
    }
};
struct Table;
struct Callbacks;
struct UiVM;
extern "C" void ClearTable_14105AEB0(Table*);
extern "C" void ClearCallbacks_14105AFC0(Callbacks*);
extern "C" void Shutdown_141055290(UiVM*);

struct Table
{
    u64 count;
    Storage storage;
    byte data[0x18];
    ~Table() { ClearTable_14105AEB0(this); }
};
struct Callbacks
{
    u64 count;
    Storage storage;
    ~Callbacks() { ClearCallbacks_14105AFC0(this); }
};
struct UiVM
{
    byte data[0x38];
    int context;
    int reserved;
    Table table;
    Callbacks callbacks;
    byte pad[0x348-0x98];
    ~UiVM() { Shutdown_141055290(this); }
};
static_assert(sizeof(UiVM) == 0x348, "UiVM size");

extern "C" UiVM* g_UiVM_14D4151F0;
extern "C" bool g_Initialized_14D415267;
extern "C" void CallScript_1410559F0(UiVM*, const char*);
extern "C" void Unregister_1408DDEF0(UiVM*, void*, int);
extern "C" void Disconnect_140783720(UiVM*);
extern "C" void ClearUi_14098E560(void*);
extern "C" byte g_Callbacks_14171FF30[];
extern "C" int g_State_14D4D96B8[];
extern "C" void* g_Ui_14D423B18;

// @decomp va=0x1407a0b90 symbol=VScriptUITerm_1407A0B90 status=cleaned name=VScriptUITerm subsys=client_entities
extern "C" DECOMP_NOINLINE void VScriptUITerm_1407A0B90(bool notify)
{
    if (!g_UiVM_14D4151F0)
        return;
    if (notify)
        CallScript_1410559F0(g_UiVM_14D4151F0, "UICodeCallback_UIShutdown");
    Unregister_1408DDEF0(g_UiVM_14D4151F0, g_Callbacks_14171FF30, 50);
    Disconnect_140783720(g_UiVM_14D4151F0);
    g_State_14D4D96B8[g_UiVM_14D4151F0->context] = 0;
    ClearUi_14098E560(g_Ui_14D423B18);
    delete g_UiVM_14D4151F0;
    g_UiVM_14D4151F0 = nullptr;
    g_Initialized_14D415267 = false;
}
}
