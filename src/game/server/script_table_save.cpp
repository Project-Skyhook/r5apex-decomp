#include "script_table_save.h"

using namespace ScriptPreEntity;

// @decomp va=0x140e527a0 size=252 symbol=SaveBuffer_Write_140E527A0 status=cleaned name=WriteScriptTable subsys=server_and_world
extern "C" DECOMP_NOINLINE void SaveBuffer_Write_140E527A0(SaveLength length, void* writer, void* stream, Buffer* buffer)
{
    WriteTable(length, writer, stream, buffer);
}
