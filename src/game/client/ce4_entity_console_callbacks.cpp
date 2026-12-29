#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CallEntityConsoleCallback.
// ---------------------------------------------------------------------------

namespace
{
struct ScriptEntity;

struct Command
{
    byte reserved0[4];
    int argc;
    byte reserved[0x408];
    const char* argv[64];
};

struct ScriptArgument
{
    union
    {
        void* instance;
        const char* string;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

struct EntitySlot
{
    ScriptEntity* entity;
    unsigned serial;
    byte reserved[20];
};

union EntityHandle
{
    int value;
    struct
    {
        unsigned short index;
        unsigned short serial;
    } parts;
};

extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_EntityConsoleCallbackA_141722568;
extern "C" void* g_EntityConsoleCallbackB_141722708;
extern "C" volatile EntityHandle g_LocalPlayer_141732B04;
extern "C" EntitySlot g_ClientEntitySlots_141F33F58[];
extern "C" void* GetScriptInstance_1407D9330(ScriptEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);

static FORCEINLINE ScriptEntity* ResolvePlayer(int handle)
{
    if (handle != -1)
    {
        const EntitySlot& entry = g_ClientEntitySlots_141F33F58[static_cast<unsigned short>(handle)];
        if (entry.serial == g_LocalPlayer_141732B04.parts.serial)
            return entry.entity;
    }
    return nullptr;
}

static FORCEINLINE void CallEntityConsoleCallback(const Command* command, void*& binding)
{
    if (command->argc < 2)
        return;
    void* callback = binding;
    if (!callback)
        return;

    const int handle = g_LocalPlayer_141732B04.value;
    const char* argument = command->argv[1];
    ScriptArgument args[2];
    void* instance = GetScriptInstance_1407D9330(ResolvePlayer(handle));
    args[0].flags = 0;
    args[0].type = 0x23;
    args[1].flags = 0;
    args[1].type = 0x22;
    args[0].instance = instance;
    args[1].string = argument;
    CallScript_141055BF0(g_ClientVM_14D4D9700, callback, args, 2, nullptr, nullptr);
}
}

// @decomp va=0x140782aa0 symbol=CallEntityConsoleCallback_140782AA0 status=cleaned name=CallEntityConsoleCallback subsys=client_entities
extern "C" DECOMP_NOINLINE void CallEntityConsoleCallback_140782AA0(const Command* command)
{
    CallEntityConsoleCallback(command, g_EntityConsoleCallbackA_141722568);
}

// @decomp va=0x140782b60 symbol=CallEntityConsoleCallback_140782B60 status=cleaned name=CallEntityConsoleCallback subsys=client_entities
extern "C" DECOMP_NOINLINE void CallEntityConsoleCallback_140782B60(const Command* command)
{
    CallEntityConsoleCallback(command, g_EntityConsoleCallbackB_141722708);
}

