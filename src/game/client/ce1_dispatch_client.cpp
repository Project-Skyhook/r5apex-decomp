#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CHLClient::vfunc_142 (DispatchClientMessage).
// ---------------------------------------------------------------------------

namespace
{
struct Context;
struct Message;

struct EngineClient
{
    struct Methods
    {
        void* reserved[158];
        bool (*SkipDispatch)(EngineClient*);
    }* methods;
};

struct ConVar
{
    byte reserved[0x6c];
    int value;
};

extern "C" EngineClient* g_Engine_14D415040;
extern "C" ConVar* g_DispatchTracing_1422C9508;
extern "C" bool ProcessMessage_1406F4AA0(Context*, Message*, unsigned);
extern "C" void TraceMessage_1406F4460(Message*, int, Context*);
}

// @decomp va=0x1405c31e0 symbol=DispatchClientMessage_1405C31E0 status=cleaned name=CHLClient::vfunc_142 subsys=client_entities
extern "C" DECOMP_NOINLINE bool DispatchClientMessage_1405C31E0(void*, Context* context, Message* message, unsigned type)
{
    if (g_Engine_14D415040->methods->SkipDispatch(g_Engine_14D415040))
        return true;

    const int trace = g_DispatchTracing_1422C9508->value;
    type = ProcessMessage_1406F4AA0(context, message, type);
    if (trace)
        TraceMessage_1406F4460(message, 0, context);
    return type != 0;
}

