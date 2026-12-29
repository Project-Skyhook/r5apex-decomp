// @decomp-ltcg
// @decomp-flags /fp:precise
#include "tier0/platform.h"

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

// @decomp va=0x1407db520 symbol=PackEntityHandle_1407DB520 status=cleaned name=PackEntityHandle subsys=animation
extern "C" DECOMP_NOINLINE u32 PackEntityHandle_1407DB520(const u8* ent)
{
    CPackedHandle h = { ent ? *reinterpret_cast<const u32*>(ent + 8) : 0xFFFFFFFFu };
    return h.GetEntryIndex() | ((h.GetSerialNumber() & 0x3FF) << 14);
}
