// @decomp-ltcg
#include "vscript/script_numeric.h"

namespace
{
using namespace ScriptNumeric;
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

struct HandleEntity
{
    void** methods;
    u32 handle;
};
}

// @decomp va=0x1407db520 symbol=PackEntityHandle_1407DB520 status=cleaned name=PackEntityHandle subsys=animation
extern "C" DECOMP_NOINLINE u32 PackEntityHandle_1407DB520(const u8* ent)
{
    CPackedHandle h = { ent ? *reinterpret_cast<const u32*>(ent + 8) : 0xFFFFFFFFu };
    return h.GetEntryIndex() | ((h.GetSerialNumber() & 0x3FF) << 14);
}

// @decomp va=0x140d184b0 symbol=CBaseEntity_GetEncodedEHandle status=cleaned name=CBaseEntity::GetEncodedEHandle subsys=server_and_world
extern "C" DECOMP_NOINLINE int CBaseEntity_GetEncodedEHandle(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    HandleEntity* entity = static_cast<HandleEntity*>(receiver);
    CPackedHandle h{entity ? entity->handle : ~0u};
    Value result;
    result.tag = 0x05000002;
    std::memset(&result.object, 0, sizeof(result.object));
    int index = h.GetEntryIndex();
    result.integer = index | ((h.GetSerialNumber() & 0x3ff) << 14);
    return Push(vm, result);
}
