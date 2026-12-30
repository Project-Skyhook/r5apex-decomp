#include "vscript/script_shared_buffer.h"
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
extern "C" CUtlBufferLite g_buf_14232A6F0;
}

// @decomp va=0x1408d4170 size=226 symbol=WriteSharedBuffer_1408D4170 status=cleaned name=WriteSharedBuffer subsys=client_entities
extern "C" DECOMP_NOINLINE bool WriteSharedBuffer_1408D4170(const char* path)
{
    return WriteSharedBuffer(g_buf_14232A6F0, path);
}

// @decomp va=0x1408f5620 size=194 symbol=SQ_ClearSharedBuffer_1408F5620 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClearSharedBuffer_1408F5620(VM* vm)
{
    ResetSharedBuffer(g_buf_14232A6F0);
    return Finish(vm, 0);
}
