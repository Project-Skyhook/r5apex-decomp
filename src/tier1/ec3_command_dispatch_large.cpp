// Source Engine tier1: ConCommand::Dispatch implementation.
#include "tier0/platform.h"

namespace
{
struct Args;
struct Handler
{
    virtual void Execute(const Args&) = 0;
};

struct Command
{
    byte base[64];
    void (*notify)(const Args&, void*);
    void* context;
    union
    {
        void (*legacy)();
        void (*callback)(const Args&);
        Handler* handler;
    };
    void* completion;
    byte flags;
};
}

// @decomp va=0x14046f850 symbol=ConCommand_Dispatch status=cleaned name=ConCommand::Dispatch subsys=engine_core
extern "C" DECOMP_NOINLINE void ConCommand_Dispatch(Command* cmd, int, const Args& args, bool notify)
{
    if (cmd->flags & 2)
    {
        if (cmd->callback)
            cmd->callback(args);
    }
    else if (cmd->flags & 4)
    {
        if (cmd->handler)
            cmd->handler->Execute(args);
    }
    else if (cmd->legacy)
        cmd->legacy();

    if (notify)
        cmd->notify(args, cmd->context);
}
