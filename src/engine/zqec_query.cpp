// Engine client: queries client interface state.
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Context
{
    struct Methods
    {
        void *pad;
        void (*Release)(Context *);
        void *pad2[26];
        void (*SetLightingState)(Context *, void *);
        void (*ResetLightingState)(Context *);
        void *pad3[105];
        void (*Apply)(Context *, void *, void *);
        int (*Query)(Context *);
    } *methods;
};

struct System
{
    struct Methods
    {
        void *pad[126];
        Context *(*GetContext)(System *);
    } *methods;
};
}

extern "C" System *g_MaterialSystem_14D40B378;

// @decomp va=0x140201c80 symbol=ClientQuery_140201C80 status=cleaned name=CEngineClient::Query subsys=engine_core
extern "C" NOINLINE int ClientQuery_140201C80(void *)
{
    Context *ctx = g_MaterialSystem_14D40B378->methods->GetContext(g_MaterialSystem_14D40B378);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    int result = ctx->methods->Query(ctx);
    ctx = reinterpret_cast<Context *>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(ctx))));
    ctx->methods->Release(ctx);
    return result;
}
