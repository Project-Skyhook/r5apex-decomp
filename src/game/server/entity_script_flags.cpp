#include "vscript/script_instance.h"

namespace ServerEntityFlags
{
using namespace ScriptBinding;

struct Entity
{
    u8 pad00[0x58];
    s16 index;
};

struct FlagTable
{
    u8 pad00[0x40];
    short flags[65536];

    FORCEINLINE short* AtOffset(ptrdiff_t offset)
    {
        return reinterpret_cast<short*>(reinterpret_cast<u8*>(flags) + offset);
    }
};

struct Manager
{
    u8 pad00[0x78];
    FlagTable* table;
};
extern "C" Manager* g_FlagManager_14D4EC368;

// @decomp va=0x140e69910 symbol=Script_SetEntityFlag800 status=cleaned subsys=server_and_world
extern "C" int Script_SetEntityFlag800(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    ptrdiff_t index = static_cast<Entity*>(receiver)->index;
    ptrdiff_t offset = index * static_cast<ptrdiff_t>(sizeof(short));
    bool enabled = vm->args[1].integer != 0;
    if (enabled)
        _InterlockedOr16(g_FlagManager_14D4EC368->table->AtOffset(offset), 0x800);
    else
        _InterlockedAnd16(g_FlagManager_14D4EC368->table->AtOffset(offset), ~0x800);
    return Finish(vm, 0);
}
}
