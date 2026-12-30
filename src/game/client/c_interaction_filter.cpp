// @decomp-ltcg
#include "game/client/entity_root_parent.h"
#include "game/shared/entity_handle.h"

namespace InteractionFilter
{
struct IEnt
{
    void** vtbl;
    u8* GetOwner() { return ((u8* (*)(IEnt*))vtbl[0x3B0 / 8])(this); }
    bool IsNPC() { return ((bool (*)(IEnt*))vtbl[0x4C0 / 8])(this); }
    bool IsPlayer() { return ((bool (*)(IEnt*))vtbl[0x4D8 / 8])(this); }
    bool IsFunc() { return ((bool (*)(IEnt*))vtbl[0x4F8 / 8])(this); }
    u8* ToPlayer() { return ((u8* (*)(IEnt*))vtbl[0x550 / 8])(this); }
    void* IsAlive() { return ((void* (*)(IEnt*))vtbl[0x590 / 8])(this); }
    bool IsProp() { return ((bool (*)(IEnt*))vtbl[0x598 / 8])(this); }
    bool IsSpecial() { return ((bool (*)(IEnt*))vtbl[0x6B8 / 8])(this); }
    bool IsIgnored() { return ((bool (*)(IEnt*))vtbl[0x6C0 / 8])(this); }
};

extern "C"
{
    bool ArePlayersRelated_14061E390(u8* a, u8* b);
    bool IsInteractionBlocked_1407D1F50(u8* player);
    bool CanPlayerInteract_140868150(u8* player, u8* target);
}

static FORCEINLINE u8* LookupHandle(u32 h)
{
    if (h == ~0u)
        return nullptr;
    EntSlot& slot = g_entList_141f33f58[u16(h)];
    return slot.serial == h >> 16 ? slot.ent : nullptr;
}

static FORCEINLINE u8* ResolveInteractionParent(u32 h)
{
    if (!EntityHandles::IsAssigned(h))
        return nullptr;
    EntSlot& slot = g_entList_141f33f58[u16(h)];
    return slot.serial == h >> 16 ? slot.ent : nullptr;
}

static FORCEINLINE bool HasFlag8(u32 flags)
{
    return ((flags >> 3) & 1) != 0;
}

static DECOMP_NOINLINE u8* GetRootMoveParent_1407D8850(u8* entity)
{
    return FindRootParent(entity);
}

} // namespace InteractionFilter

using namespace InteractionFilter;

// Checks whether an attacker entity can target another entity.
// @decomp va=0x140824810 symbol=CanInteract_140824810 status=cleaned name=CanInteract subsys=client_entities
extern "C" DECOMP_NOINLINE bool CanInteract_140824810(u8* self, u8* target)
{
    if (target[0x58] & 1)
        return false;

    IEnt* selfEnt = reinterpret_cast<IEnt*>(self);
    IEnt* tgtEnt = reinterpret_cast<IEnt*>(target);
    if (selfEnt->IsNPC() && tgtEnt->IsPlayer())
        return false;
    if (tgtEnt->IsFunc() && HasFlag8(*reinterpret_cast<u32*>(target + 0x480)))
        return false;
    if (tgtEnt->IsNPC() && selfEnt->IsPlayer())
    {
        u8* owner = tgtEnt->GetOwner();
        if (owner && owner[0xD79])
            return false;
    }

    u8* selfPlayer = selfEnt->ToPlayer();
    if (selfPlayer)
    {
        if (!CanPlayerInteract_140868150(selfPlayer, target))
            return false;
        u8* ref = LookupHandle(*reinterpret_cast<const u32*>(selfPlayer + 0x3594));
        if (ref && ref == target)
            return false;
    }

    u8* tgtPlayer = tgtEnt->ToPlayer();
    if (tgtPlayer && selfPlayer && *reinterpret_cast<const u32*>(selfPlayer + 0x4098))
        return false;

    if (selfEnt->IsPlayer() && tgtPlayer && tgtEnt->IsPlayer())
    {
        if (ArePlayersRelated_14061E390(self, target))
            return false;
    }

    if (!(*reinterpret_cast<const u64*>(target + 0x9E8) & *reinterpret_cast<const u64*>(self + 0x9E8)))
        return false;

    if (selfEnt->IsSpecial())
    {
        bool bIsUnit = tgtEnt->IsNPC() || tgtEnt->IsPlayer();
        if (bIsUnit || tgtEnt->IsProp())
        {
            if (!(target[0x750] & 1) || bIsUnit)
                return false;
        }
    }

    if (tgtPlayer && selfPlayer)
    {
        if (IsInteractionBlocked_1407D1F50(tgtPlayer) || IsInteractionBlocked_1407D1F50(selfPlayer))
            return false;
    }

    u8* selfRoot = GetRootMoveParent_1407D8850(self);
    if (GetRootMoveParent_1407D8850(target) == selfRoot)
        return false;
    if (!tgtEnt->IsAlive())
        return true;
    u8* parent = ResolveInteractionParent(*reinterpret_cast<const u32*>(target + 0x43c));
    return (!parent || GetRootMoveParent_1407D8850(parent) != GetRootMoveParent_1407D8850(self));
}
