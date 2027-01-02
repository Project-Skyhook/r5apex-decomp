#include "game/server/entity_name_match.h"
#include "game/server/entity_handle_lookup.h"
#include "tier0/pointer_bits.h"

namespace
{
struct LandmarkEnt
{
    u8          pad_00[0x78];
    const char* classname;
    u8          pad_80[0x5e];
    s16         mdlHandle;
    u8          pad_e0[0x230];
    u32         hParent_310;
};

static FORCEINLINE u8* ResolveEnt(const u32& h)
{
    unsigned copiedHandle;
    _addcarry_u32(0, h, 0, &copiedHandle);
    if (h == 0xffffffffu)
        return nullptr;
    const auto& e = ServerHandles::g_EntInfoList_14241F1A8[static_cast<u16>(copiedHandle)];
    if (e.serial != (h >> 16))
        return nullptr;
    return e.entity;
}

}

// @decomp va=0x140b6ce20 symbol=Ent_IsLandmarkOrPath_140B6CE20 status=cleaned name=sub_140b6ce20 subsys=server_and_world
extern "C" DECOMP_NOINLINE bool Ent_IsLandmarkOrPath_140B6CE20(LandmarkEnt* self)
{
    if (ResolveEnt(self->hParent_310))
        return false;

    if (self->mdlHandle == 0)
        return true;

    const char* cls = self->classname;
    if (cls == "info_target" || (cls && EntityName::Matches_140CE36B0("info_target", cls)))
        return true;
    if (cls == "info_landmark" || (cls && EntityName::Matches_140CE36B0("info_landmark", cls)))
        return true;
    if (cls == "path_corner" || (cls && EntityName::Matches_140CE36B0("path_corner", cls)))
        return true;
    return false;
}
