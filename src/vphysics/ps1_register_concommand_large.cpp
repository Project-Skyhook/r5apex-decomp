// Source Engine vphysics: CCvar::RegisterConCommand implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Callback
{
    void* function;
    void* context;
};
struct Callbacks
{
    Callback* data;
    u64 capacity, grow;
    int count;
};
struct Command
{
    struct Methods
    {
        void* reserved;
        bool (*IsCommand)(Command*);
        bool (*IsFlagSet)(Command*, unsigned);
        void* slots[3];
        const char* (*Name)(Command*);
        void* more[3];
        bool (*IsRegistered)(Command*);
    }* methods;
    Command* next;
    bool registered;
    const char* name;
    const char* help;
    const char* usage;
    u64 pad;
    unsigned flags;
    byte reserved[12];
    Command* parent;
    const char* defaultValue;
    byte pad2[40];
    Callbacks callbacks;
};

struct Query
{
    struct Methods
    {
        void* slots[8];
        bool (*CanLink)(Query*, Command*, Command*);
    }* methods;
};
struct Registry
{
    byte pad[80];
    Command* first;
    byte table[8];
};

extern "C" Query* g_Query_14D411708;
extern "C" Command* Find_140597A00(void*, const char*);
extern "C" void Add_14059A350(void*, Command*);
extern "C" void Append_1403455A0(Callbacks*, Callback*);

static FORCEINLINE void Merge(Command* cmd, Command* existing)
{
    if (cmd->defaultValue && existing->defaultValue && cmd->methods->IsFlagSet(cmd, 0x2000))
        existing->methods->IsFlagSet(existing, 0x2000);
    cmd->parent = existing->parent;
    existing->flags |= cmd->flags & 0x2b00000;
    existing->flags |= cmd->flags & 0x4000000;
    if (cmd->callbacks.count)
    {
        for (int i = 0; i < cmd->callbacks.count; ++i)
            Append_1403455A0(&existing->callbacks, &cmd->callbacks.data[i]);
        cmd->callbacks.count = 0;
    }
    if (cmd->help && strlen(cmd->help) && (!existing->help || !strlen(existing->help)))
        existing->help = cmd->help;
    if (cmd->usage && strlen(cmd->usage) && (!existing->usage || !strlen(existing->usage)))
        existing->usage = cmd->usage;
}
}

// @decomp va=0x140597fe0 symbol=RegisterConCommand_140597FE0 status=cleaned name=CCvar::RegisterConCommand subsys=physics
extern "C" DECOMP_NOINLINE void RegisterConCommand_140597FE0(Registry* registry, Command* cmd)
{
    if (cmd->methods->IsRegistered(cmd))
        return;
    cmd->registered = true;
    auto name = cmd->methods->Name(cmd);
    if (!name || !*name)
    {
        cmd->next = nullptr;
        return;
    }
    Command* existing = Find_140597A00(registry->table, cmd->methods->Name(cmd));
    if (existing)
    {
        if (!cmd->methods->IsCommand(cmd) && !existing->methods->IsCommand(existing) &&
            g_Query_14D411708->methods->CanLink(g_Query_14D411708, cmd, existing))
            Merge(cmd, existing);
        cmd->next = nullptr;
        return;
    }
    cmd->next = registry->first;
    registry->first = cmd;
    Add_14059A350(registry->table, cmd);
}
