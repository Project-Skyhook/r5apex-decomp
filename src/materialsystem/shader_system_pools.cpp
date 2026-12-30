#include "render_task_queue.h"

using namespace RenderTaskQueue;

namespace
{
extern "C" void RenderPools_1404066E0();
struct ShaderSystem { byte reserved[16]; bool noShaderApi; };
struct CommandLine
{
    struct Methods
    {
        void* reserved[11];
        int (*FindParm)(CommandLine*, const char*);
    } *methods;
};
extern "C" CommandLine g_CommandLine_141F07600;
extern "C" bool g_Ready_167208B0D;

static FORCEINLINE bool HasParm(const char* name)
{
    CommandLine* cmd = !g_Ready_167208B0D ? nullptr : &g_CommandLine_141F07600;
    return cmd->methods->FindParm(cmd, name) != 0;
}
}

// @decomp va=0x1403df870 symbol=ShaderSystem_SetupPools status=cleaned subsys=rendering
extern "C" DECOMP_NOINLINE void ShaderSystem_SetupPools(ShaderSystem* self)
{
    self->noShaderApi = false;

    if (HasParm("-noshaderapi") || HasParm("-makereslists"))
        self->noShaderApi = true;

    Queue(RenderPools_1404066E0);
    Flush_1403DF090();
}
