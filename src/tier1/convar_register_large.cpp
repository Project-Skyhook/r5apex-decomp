// Source Engine tier1: ConVar_Register implementation.
#include "tier0/platform.h"

namespace
{
struct Cvar
{
    struct Methods
    {
        void* reserved[8];
        int (*AllocateDLLIdentifier)(Cvar*);
        void* gap[31];
        void (*ProcessQueuedMaterialThreadConVarSets)(Cvar*);
    }* methods;
};

struct Command
{
    struct Methods
    {
        void* reserved[3];
        void (*AddFlags)(Command*, int);
        void* gap[9];
        void (*Init)(Command*);
    }* methods;
    Command* next;
};
extern "C" Cvar* g_Cvar_14D40B348;
extern "C" bool g_Registered_14D40BB0A;
extern "C" int g_Flags_14D40BB0C;
extern "C" int g_DllId_14171C19C;
extern "C" byte g_DefaultAccessor_141737788[];
extern "C" Command* g_Commands_14D40E7C0;
extern "C" void* g_Accessor_14D40E7C8;
}

// @decomp va=0x14046f2a0 symbol=ConVar_Register_14046F2A0 status=cleaned name=ConVar_Register subsys=engine_core
extern "C" DECOMP_NOINLINE void ConVar_Register_14046F2A0(int flags, void* accessor)
{
    if (!g_Cvar_14D40B348 || g_Registered_14D40BB0A)
        return;
    g_Flags_14D40BB0C = flags;
    Cvar::Methods* methods = g_Cvar_14D40B348->methods;
    g_Registered_14D40BB0A = true;
    g_DllId_14171C19C = methods->AllocateDLLIdentifier(g_Cvar_14D40B348);
    g_Accessor_14D40E7C8 = accessor ? accessor : g_DefaultAccessor_141737788;
    Command* command = g_Commands_14D40E7C0;
    while (command)
    {
        Command* next = command->next;
        command->methods->AddFlags(command, g_Flags_14D40BB0C);
        command->methods->Init(command);
        command = next;
    }
    g_Cvar_14D40B348->methods->ProcessQueuedMaterialThreadConVarSets(g_Cvar_14D40B348);
    g_Commands_14D40E7C0 = nullptr;
}
