// @decomp-flags /Os
#include "tier0/platform.h"
#include <intrin.h>
extern "C" u8* g_pActiveWriteBuf_14D4ECAF0;
extern "C" void FatalError_140464C60(const char* fmt, ...);
extern "C" void WriteBits_14046D090(u8* buf, u32 val, s32 numBits);
struct CPackedHandle
{
    u32 m_Index;

    int GetEntryIndex() const
    {
        return (m_Index == 0xFFFFFFFFu) ? 0xFFFF : static_cast<int>(m_Index & 0xFFFFu);
    }

    int GetSerialNumber() const
    {
        return static_cast<int>(m_Index >> 16);
    }
};

// @decomp va=0x140d5fcf0 symbol=Net_WriteEHandle_140D5FCF0 status=cleaned name=sub_140d5fcf0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void Net_WriteEHandle_140D5FCF0(u8* ent)
{
    u8* buf = g_pActiveWriteBuf_14D4ECAF0;
    if (!buf)
    {
        FatalError_140464C60("WriteEHandle called with no active message\n");
        buf = g_pActiveWriteBuf_14D4ECAF0;
    }
    u32 packed;
    if (ent)
    {
        CPackedHandle h = {*reinterpret_cast<u32*>(ent + 8)};
        packed = h.GetEntryIndex() | ((h.GetSerialNumber() & 0x3ff) << 14);
    }
    else
    {
        packed = 0xffffffu;
    }
    WriteBits_14046D090(buf, packed, 0x20);
}
