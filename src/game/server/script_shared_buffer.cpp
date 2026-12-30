#include "vscript/script_shared_buffer.h"
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
extern "C" CUtlBufferLite g_buf_1423935B0;
}

// @decomp va=0x140c67680 size=226 symbol=WriteSharedBuffer_140C67680 status=cleaned name=WriteSharedBuffer subsys=server_and_world
extern "C" DECOMP_NOINLINE bool WriteSharedBuffer_140C67680(const char* path)
{
    return WriteSharedBuffer(g_buf_1423935B0, path);
}

// @decomp va=0x140c82a70 size=194 symbol=SQ_ClearSharedBuffer_140C82A70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearSharedBuffer_140C82A70(VM* vm)
{
    ResetSharedBuffer(g_buf_1423935B0);
    return Finish(vm, 0);
}
