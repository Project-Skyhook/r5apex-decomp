#include "vscript/script_shared_buffer.h"
#include "vscript/script_instance.h"

using namespace ScriptBinding;
namespace
{
extern "C" CUtlBufferLite g_buf_14232A6F0;
}

extern "C" int Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" u8* g_FileSystem_14D40B390;

static FORCEINLINE void ResetSharedBuffer(CUtlBufferLite& buf)
{
    buf.m_get = 0;
    buf.m_put = 0;
    buf.m_error = 0;
    buf.m_offset = 0;
    buf.m_maxPut = -1;
    buf.Terminate(0);
}

// @decomp va=0x1408d4170 symbol=WriteSharedBuffer_1408D4170 status=cleaned name=WriteSharedBuffer subsys=client_entities
extern "C" DECOMP_NOINLINE bool WriteSharedBuffer_1408D4170(const char* path)
{
    char filename[256];
    Format_14047CBE0(filename, sizeof(filename), "%s", path);
    u8* fs = g_FileSystem_14D40B390 + 8;
    using Write = bool (*)(u8*, const char*, const char*, CUtlBufferLite*);
    CUtlBufferLite& buf = g_buf_14232A6F0;
    if (!(*reinterpret_cast<Write**>(fs))[0x78 / 8](fs, filename, nullptr, &buf))
        return false;
    ResetSharedBuffer(buf);
    return true;
}

// @decomp va=0x1408f5620 size=194 symbol=SQ_ClearSharedBuffer_1408F5620 status=cleaned subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_ClearSharedBuffer_1408F5620(VM* vm)
{
    CUtlBufferLite& buf = g_buf_14232A6F0;
    ResetSharedBuffer(buf);
    return Finish(vm, 0);
}
