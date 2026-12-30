#include "game/server/entity_handle_lookup.h"

namespace
{
struct OwnerEntity;
struct CBaseHandle
{
    u32 m_Index;
    FORCEINLINE unsigned EntryIndex() const
    {
        return m_Index == 0xffffffffu ? 0xffffu : m_Index & 0xffffu;
    }

    FORCEINLINE OwnerEntity* Get(bool checked = false) const
    {
        const u32 index = m_Index;
        if (index == 0xffffffffu)
            return nullptr;
        const auto& e = ServerHandles::g_EntInfoList_14241F1A8[checked ? EntryIndex() : m_Index & 0xffffu];
        if (e.serial != (index >> 16))
            return nullptr;
        return reinterpret_cast<OwnerEntity*>(e.entity);
    }
};

struct OwnerEntity
{
    struct Vtbl
    {
        void* pad0[0x188 / 8];
        OwnerEntity* (*GetOwner)(OwnerEntity*);
        void* pad1[6];
        bool (*IsOwned)(OwnerEntity*);
        void* pad2[17];
        OwnerEntity* (*GetParent)(OwnerEntity*);
        void* pad3[18];
        bool (*IsPlayer)(OwnerEntity*);
    }* vtbl;
    byte pad08[0x3a0 - 8];
    CBaseHandle hAltOwner;
    byte pad3a4[0x11f0 - 0x3a4];
    CBaseHandle hParentRef;
    byte pad11f4[0x15b0 - 0x11f4];
    CBaseHandle hTarget;
};

}

// @decomp va=0x140b61c80 symbol=FindOwnerPlayer_140B61C80 status=cleaned subsys=animation
extern "C" DECOMP_NOINLINE OwnerEntity* FindOwnerPlayer_140B61C80(OwnerEntity* self)
{
    if (self && self->vtbl->IsPlayer(self))
        return self;
    OwnerEntity* alt = self->hAltOwner.Get();
    if (alt && alt->vtbl->IsPlayer(alt))
        return alt;
    OwnerEntity* owner = self->vtbl->GetOwner(self);
    if (owner && owner->vtbl->IsOwned(owner))
    {
        OwnerEntity* target = owner->hTarget.Get(true);
        if (target && target->vtbl->IsPlayer(target))
            return target;
    }
    OwnerEntity* parent = self->vtbl->GetParent(self);
    if (parent)
    {
        OwnerEntity* ref = parent->hParentRef.Get();
        if (ref && ref->vtbl->IsPlayer(ref))
            return ref;
    }
    return nullptr;
}
