#include "game/server/entity_handle_lookup.h"
#include "tier1/utlbuffer_read.h"

using namespace UtlBufferRead;
using namespace ServerHandles;

extern "C" byte g_State_165DAD810[0x28c8];
extern "C" void* CopyMemory_14119E100(void*, const void*, size_t);

// @decomp va=0x140d5a520 size=480 symbol=ReadServerEntitySerials status=cleaned subsys=server_and_world
extern "C" void ReadServerEntitySerials(void*, Buffer* buffer)
{
    char* end;
    for (int i = 0; i < 65536; ++i)
        g_EntInfoList_14241F1A8[i].serial = ReadCount(buffer, end);
    if (CanRead(buffer, sizeof(g_State_165DAD810)))
    {
        CopyMemory_14119E100(g_State_165DAD810, buffer->data + (buffer->get - buffer->offset),
                             sizeof(g_State_165DAD810));
        buffer->get += sizeof(g_State_165DAD810);
    }
}
