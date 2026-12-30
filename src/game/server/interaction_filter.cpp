// @decomp-ltcg
#include "entity_root_parent.h"

struct CBaseEntityEx;

namespace ServerInteractionFilter
{
struct IEnt
{
    void** vtbl;
    u8* GetOwner() { return ((u8* (*)(IEnt*))vtbl[0x480 / 8])(this); }
    bool IsNPC() { return ((bool (*)(IEnt*))vtbl[0x2F0 / 8])(this); }
    bool IsPlayer() { return ((bool (*)(IEnt*))vtbl[0x300 / 8])(this); }
    bool IsFunc() { return ((bool (*)(IEnt*))vtbl[0x328 / 8])(this); }
    bool IsPlayerEntity() { return ((bool (*)(IEnt*))vtbl[0x2E8 / 8])(this); }
    void* IsAlive() { return ((void* (*)(IEnt*))vtbl[0x298 / 8])(this); }
    bool IsProp() { return ((bool (*)(IEnt*))vtbl[0x230 / 8])(this); }
    bool IsSpecial() { return ((bool (*)(IEnt*))vtbl[0x6E8 / 8])(this); }
};

extern "C"
{
    bool IsFriendlyTeam_Impl(u32 teamA, u32 teamB);
    bool CBaseEntity_IsInTimeWindow(const CBaseEntityEx* player);
    bool CanPlayerInteract_140BF28C0(u8* player, u8* target);
}

static FORCEINLINE u8* LookupHandle(u32 h)
{
    if (h == ~0u)
        return nullptr;
    ServerHandles::Entry& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(h)];
    return slot.serial == h >> 16 ? slot.entity : nullptr;
}

static FORCEINLINE u8* ResolveInteractionParent(u32 h)
{
    if (!EntityHandles::IsAssigned(h))
        return nullptr;
    ServerHandles::Entry& slot = ServerHandles::g_EntInfoList_14241F1A8[u16(h)];
    return slot.serial == h >> 16 ? slot.entity : nullptr;
}

static FORCEINLINE bool HasFlag8(u32 flags)
{
    return ((flags >> 3) & 1) != 0;
}

static DECOMP_NOINLINE u8* FindRootParent_140B5E5F0(u8* entity)
{
    return FindRootParent(entity);
}

} // namespace ServerInteractionFilter

using namespace ServerInteractionFilter;

// Checks whether an attacker entity can target another entity.
// @decomp va=0x140babc00 symbol=CanInteract_140BABC00 status=cleaned name=CanInteract subsys=server_entities
extern "C" DECOMP_NOINLINE bool CanInteract_140BABC00(u8* self, u8* target)
{
    if (target[0x230] & 1)
        return false;

    IEnt* selfEnt = reinterpret_cast<IEnt*>(self);
    IEnt* tgtEnt = reinterpret_cast<IEnt*>(target);
    if (selfEnt->IsNPC() && tgtEnt->IsPlayer())
        return false;
    if (tgtEnt->IsFunc() && HasFlag8(*reinterpret_cast<u32*>(target + 0x350)))
        return false;
    if (tgtEnt->IsNPC() && selfEnt->IsPlayer())
    {
        u8* owner = tgtEnt->GetOwner();
        if (owner && owner[0xB52])
            return false;
    }

    u8* selfPlayer;
    if (selfEnt->IsPlayerEntity())
    {
        selfPlayer = self;
        if (!CanPlayerInteract_140BF28C0(selfPlayer, target))
            return false;
        u8* ref = LookupHandle(*reinterpret_cast<const u32*>(selfPlayer + 0x6C38));
        if (ref && ref == target)
            return false;
    }
    else
        selfPlayer = nullptr;

    u8* tgtPlayer = nullptr;
    if (tgtEnt->IsPlayerEntity())
    {
        tgtPlayer = target;
        if (selfPlayer && *reinterpret_cast<const u32*>(selfPlayer + 0x7B60))
            return false;
    }

    if (selfEnt->IsPlayer() && tgtPlayer && tgtEnt->IsPlayer())
    {
        if (IsFriendlyTeam_Impl(*reinterpret_cast<u32*>(self + 0x594), *reinterpret_cast<u32*>(target + 0x594)))
            return false;
    }

    if (!(*reinterpret_cast<const u64*>(target + 0xAE8) & *reinterpret_cast<const u64*>(self + 0xAE8)))
        return false;

    if (selfEnt->IsSpecial())
    {
        bool bIsUnit = tgtEnt->IsNPC() || tgtEnt->IsPlayer();
        if (bIsUnit || tgtEnt->IsProp())
        {
            if (!(target[0x4A0] & 1) || bIsUnit)
                return false;
        }
    }

    if (tgtPlayer && selfPlayer)
    {
        if (CBaseEntity_IsInTimeWindow(reinterpret_cast<CBaseEntityEx*>(tgtPlayer)) || CBaseEntity_IsInTimeWindow(reinterpret_cast<CBaseEntityEx*>(selfPlayer)))
            return false;
    }

    u8* selfRoot = FindRootParent_140B5E5F0(self);
    if (FindRootParent_140B5E5F0(target) == selfRoot)
        return false;
    if (!tgtEnt->IsAlive())
        return true;
    u8* parent = ResolveInteractionParent(*reinterpret_cast<const u32*>(target + 0x3A0));
    return (!parent || FindRootParent_140B5E5F0(parent) != FindRootParent_140B5E5F0(self));
}
