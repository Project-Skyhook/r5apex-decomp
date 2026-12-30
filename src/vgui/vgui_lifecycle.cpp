#include "tier0/memalloc.h"
#include <new>
#include "tier1/convar_registration.h"

using namespace ConsoleRegistration;

namespace
{
struct CommandLine
{
    struct Methods
    {
        void* reserved[4];
        const char* (*ParmValue)(CommandLine*, const char*, const char*);
        void* gap[6];
        int (*FindParm)(CommandLine*, const char*);
    }* methods;
};
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_Ready_167208B0D;
extern "C" int (*InitLock_1412969B8)(void*, unsigned);
extern "C" void ConVar_Register_14046F2A0(int, void*);

static FORCEINLINE CommandLine* GetCommandLine()
{
    return !g_Ready_167208B0D ? nullptr : &g_CommandLine_141F07600;
}

struct CriticalSection
{
    byte data[0x28];
    CriticalSection() { InitLock_1412969B8(this, 4000); }
};

struct Context { int handle; u16 prev, next; };
struct VGui
{
    struct Methods
    {
        void* reserved[27];
        void (*DestroyContext)(VGui*, int);
    }* methods;
    byte pad[0x54];
    byte flags;
    byte pad5D[0x88 - 0x5d];
    Context* contexts;
    byte pad90[16];
    u16 head;
    byte padA2[0xb8 - 0xa2];
    int current;
    byte padBC[0x180 - 0xbc];
    void* lock;
};

struct System
{
    struct Methods
    {
        void* reserved;
        void (*Shutdown)(System*);
        void* pad[16];
        void (*ReleaseAll)(System*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[3];
        void* (*QueryInterface)(Surface*, const char*);
        void* init;
        void (*Shutdown)(Surface*);
        void* pad[4];
        void (*Release)(Surface*, bool);
    }* methods;
};
extern "C" System g_System_141F0AD10;
extern "C" Surface g_Manager_141F0ACB0;
extern "C" Surface* g_Surface_14D410958;
extern "C" void ShutdownPanels_140529790(VGui*);
}

// @decomp va=0x140529b00 symbol=VGui_Initialize status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VGui_Initialize(VGui* self)
{
    self->current = -1;
    CommandLine* command = GetCommandLine();
    int messages = command->methods->FindParm(command, "-vguimessages");
    byte flags = (messages ? 8 : 0);
    self->flags &= ~8;
    self->flags |= flags;
    command = GetCommandLine();
    void* lock;
    if (command->methods->ParmValue(command, "-tools", nullptr))
    {
        void* memory = MemAlloc_Get()->AllocImpl(sizeof(CriticalSection));
        lock = memory ? new (memory) CriticalSection() : nullptr;
    }
    else
        lock = nullptr;
    self->lock = lock;
    if (g_Cvar_14D40B348)
        ConVar_Register_14046F2A0(0, nullptr);
    return 1;
}

// @decomp va=0x140529bf0 symbol=VGui_Shutdown status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VGui_Shutdown(VGui* self)
{
    g_System_141F0AD10.methods->ReleaseAll(&g_System_141F0AD10);
    int index = self->head;
    while (index != 0xffff)
    {
        int next = self->contexts[index].next;
        self->methods->DestroyContext(self, index);
        index = next;
    }
    ShutdownPanels_140529790(self);
    g_System_141F0AD10.methods->Shutdown(&g_System_141F0AD10);
    g_Manager_141F0ACB0.methods->Release(&g_Manager_141F0ACB0, true);
    if (!g_Surface_14D410958->methods->QueryInterface(g_Surface_14D410958, "MatSystemSurface006"))
        g_Surface_14D410958->methods->Shutdown(g_Surface_14D410958);
    UnregisterCommands();
}
