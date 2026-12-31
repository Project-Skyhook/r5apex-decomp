#include "tier0/platform.h"
#include <intrin.h>
#include "game/server/entity_handle_lookup.h"

#include "game/server/entity_name_match.h"

// @decomp va=0x140ce36b0 symbol=?Matches_140CE36B0@EntityName@@YA_NPEBD0@Z status=cleaned name=EntityName::Matches subsys=server_and_world
using EntityName::Matches_140CE36B0;

namespace
{
static FORCEINLINE u8* Resolve(u32 handle)
{
    if (!ServerHandles::IsAssigned(handle))
        return nullptr;
    const auto& entry = ServerHandles::g_EntInfoList_14241F1A8[u16(handle)];
    return entry.serial == (handle >> 16) ? entry.entity : nullptr;
}

static FORCEINLINE bool StrEq(const char* literal, const char* s)
{
    return s == literal || (s && Matches_140CE36B0(literal, s));
}

}

// @decomp va=0x140eeb910 symbol=CAI_SearchBehavior_vfunc_8 status=cleaned name=CAI_SearchBehavior::vfunc_8 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE bool CAI_SearchBehavior_vfunc_8(u8* self)
{
    u8* actorInput = *reinterpret_cast<u8**>(self + 8);
    u64 actorBits;
    _addcarry_u64(0, reinterpret_cast<u64>(actorInput), 0, &actorBits);
    u8* actor = reinterpret_cast<u8*>(actorBits);
    u8* pathNode = Resolve(*reinterpret_cast<u32*>(actor + 23632));
    if (!pathNode)
        return false;

    self[73] = 1;
    *reinterpret_cast<u32*>(*reinterpret_cast<u8**>(actor + 23592) + 224) = *reinterpret_cast<u32*>(pathNode + 8);
    (*reinterpret_cast<u8**>(*reinterpret_cast<u8**>(self + 8) + 23592))[228] = 1;

    const char* pathType = *reinterpret_cast<const char**>(pathNode + 120);
    if (StrEq("search_path", pathType) || StrEq("path_search_point", pathType))
    {
        u8* searchActor = *reinterpret_cast<u8**>(self + 8);
        searchActor[23191] = 1;
        u8* stateActor = *reinterpret_cast<u8**>(self + 8);
        if (*reinterpret_cast<int*>(stateActor + 23172) == 1)
            *reinterpret_cast<int*>(stateActor + 23172) = 2;
    }
    return true;
}
