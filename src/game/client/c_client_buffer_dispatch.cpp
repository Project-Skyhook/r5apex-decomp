#include "tier0/platform.h"
#include <intrin.h>

namespace
{
extern "C" u8 g_Buffers_167EE3E00[];
extern "C" u32 g_BufferTable_167EE1E2C[];
extern "C" u32 Allocate_14045CDF0();
extern "C" void Submit_14045AAF0(u8 b, s32 d, void* s, s32 zero, u32 id, void* buf);
extern "C" void Dispatch_14045D0B0(u8 b, s32 d, void* s, s32 zero, u64 mode, u8 flag, u32 tbl);
}

// @decomp va=0x140730010 symbol=DispatchBuffer_140730010 status=cleaned name=DispatchBuffer subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchBuffer_140730010(void* self, u32 mode, u8 flag, s32 val)
{
    if (mode == 1)
    {
        u32 id = Allocate_14045CDF0();
        Submit_14045AAF0(flag, val, self, 0, id, g_Buffers_167EE3E00 + static_cast<size_t>(id) * 0x40);
    }
    else
    {
        Dispatch_14045D0B0(flag, val, self, 0, mode, 0, g_BufferTable_167EE1E2C[static_cast<size_t>(flag) * 0x20]);
    }
}
