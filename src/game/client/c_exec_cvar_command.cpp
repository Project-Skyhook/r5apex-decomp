// @decomp-ltcg
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/thread_epoch.h"
#include "tier1/convar_ref.h"

namespace
{
using namespace ConsoleVariable;

struct Engine
{
    struct Methods
    {
        void* reserved[80];
        void (*Execute)(Engine*, const char*);
    }* methods;
};
extern "C" Engine* g_pEngine_14D415040;

struct CommandVariable
{
    IConVar* object;
    ConVar* variable;

    explicit CommandVariable(IConVar* source)
    {
        object = source ? source : static_cast<IConVar*>(&g_EmptyCvar_141F0A360);
        variable = static_cast<ConVar*>(object);
    }
};
}

// @decomp va=0x14082ace0 size=144 status=cleaned symbol=ExecCvarCmd_14082ACE0 subsys=client_entities
extern "C" DECOMP_NOINLINE void ExecCvarCmd_14082ACE0(ConsoleVariable::IConVar* source)
{
    static CommandVariable command(source);
    g_pEngine_14D415040->methods->Execute(g_pEngine_14D415040, command.variable->text);
}
