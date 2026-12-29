// Source Engine engine: CCvarQuery::AreConVarsLinkable implementation.
#include "tier0/platform.h"

namespace
{
struct ConCommandBase
{
    virtual void Release() = 0;
    virtual bool IsCommand() const = 0;
    virtual bool IsFlagSet(int) const = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual const char* GetName() const = 0;
};
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
}

// @decomp va=0x140211a30 symbol=AreConVarsLinkable_140211A30 status=cleaned name=CCvarQuery::AreConVarsLinkable subsys=engine_core
extern "C" DECOMP_NOINLINE bool AreConVarsLinkable_140211A30(void*, const ConCommandBase* child, const ConCommandBase* parent)
{
    char error[512];
    bool childReplicated = child->IsFlagSet(0x2000);
    bool parentReplicated = parent->IsFlagSet(0x2000);
    if (childReplicated && parentReplicated)
    {
        if (child->IsFlagSet(32) || parent->IsFlagSet(32))
        {
            Format_14047CBE0(error, sizeof(error), "FCVAR_REPLICATED can't also be FCVAR_PROTECTED (%s)\n", child->GetName());
            return false;
        }
        if (child->IsCommand() || parent->IsCommand())
        {
            Format_14047CBE0(error, sizeof(error), "FCVAR_REPLICATED not valid on ConCommands (%s)\n", child->GetName());
            return false;
        }
        if (child->IsFlagSet(8) && !parent->IsFlagSet(4))
        {
            Format_14047CBE0(error, sizeof(error), "For FCVAR_REPLICATED, ConVar must be defined in client and game .dlls (%s)\n", child->GetName());
            return false;
        }
        return true;
    }
    if (childReplicated || parentReplicated)
    {
        Format_14047CBE0(error, sizeof(error), "Both ConVars must be marked FCVAR_REPLICATED for linkage to work (%s)\n", child->GetName());
        return false;
    }
    else if (parent->IsFlagSet(4))
    {
        Format_14047CBE0(error, sizeof(error), "Parent cvar in server.dll not allowed (%s)\n", child->GetName());
        return false;
    }
    return true;
}

