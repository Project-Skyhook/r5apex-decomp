#include "tier0/platform.h"

namespace
{
struct OwnerEntity;
struct EntHandleEntry { OwnerEntity* ent; u32 serial; u8 pad0c[0x14]; };
extern "C" EntHandleEntry g_entList_141F33F58[];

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
        EntHandleEntry& e = g_entList_141F33F58[checked ? EntryIndex() : m_Index & 0xffffu];
        if (e.serial != (index >> 16))
            return nullptr;
        return e.ent;
    }
};

struct OwnerEntity
{
    struct Vtbl
    {
        void* pad0[34];
        OwnerEntity* (*GetOwner)(OwnerEntity*);     // +0x110
        void* pad1[5];
        bool (*IsOwned)(OwnerEntity*);                  // +0x140
        void* pad2[129];
        void* (*GetPlayer)(OwnerEntity*);               // +0x550
        void* pad3[22];
        OwnerEntity* (*GetParent)(OwnerEntity*);    // +0x608
    }* vtbl;
    u8 pad08[0x434];
    CBaseHandle hAltOwner;  // +0x43c
    u8 pad440[0xec0];
    CBaseHandle hParentRef; // +0x1300
    u8 pad1304[0x3d4];
    CBaseHandle hTarget;    // +0x16d8
};

}

// @decomp va=0x1407dc110 symbol=FindOwnerPlayer_1407DC110 status=cleaned name=FindOwnerPlayer subsys=animation
extern "C" DECOMP_NOINLINE void* FindOwnerPlayer_1407DC110(OwnerEntity* self)
{
    if (self)
    {
        void* p = self->vtbl->GetPlayer(self);
        if (p)
            return p;
    }
    OwnerEntity* alt = self->hAltOwner.Get();
    if (alt)
    {
        void* p = alt->vtbl->GetPlayer(alt);
        if (p)
            return p;
    }
    OwnerEntity* owner = self->vtbl->GetOwner(self);
    if (owner && owner->vtbl->IsOwned(owner))
    {
        OwnerEntity* target = owner->hTarget.Get(true);
        if (target)
        {
            void* p = target->vtbl->GetPlayer(target);
            if (p)
                return p;
        }
    }
    OwnerEntity* parent = self->vtbl->GetParent(self);
    if (parent)
    {
        OwnerEntity* ref = parent->hParentRef.Get();
        if (ref)
        {
            void* p = ref->vtbl->GetPlayer(ref);
            if (p)
                return p;
        }
    }
    return nullptr;
}
