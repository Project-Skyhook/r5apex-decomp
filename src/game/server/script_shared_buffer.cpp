#include "vscript/script_shared_buffer.h"
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
extern "C" CUtlBufferLite g_buf_1423935B0;
}

// @decomp va=0x140c82a70 size=194 symbol=SQ_ClearSharedBuffer_140C82A70 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_ClearSharedBuffer_140C82A70(VM* vm)
{
    CUtlBufferLite& buf = g_buf_1423935B0;
    buf.m_get = 0;
    buf.m_put = 0;
    buf.m_error = 0;
    buf.m_offset = 0;
    buf.m_maxPut = -1;
    buf.Terminate(0);
    return Finish(vm, 0);
}
