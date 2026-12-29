// Server script string CRC32 hash helper.
#include "vscript/script_numeric.h"

using namespace ScriptNumeric;
extern "C" void CRC32_ProcessBuffer_14046DEE0(u32*, const void*, size_t);

// @decomp va=0x140e63710 symbol=SQ_StringCRC32_140E63710 status=cleaned name=SQ_StringCRC32 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_StringCRC32_140E63710(VM* vm)
{
    u32 crc = 0xffffffff;
    const char* text = vm->args[1].stringObject + 0x40;
    CRC32_ProcessBuffer_14046DEE0(&crc, text, int(std::strlen(text)));
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.tag = 0x05000002;
    result.integer = ~crc;
    return Push(vm, result);
}
