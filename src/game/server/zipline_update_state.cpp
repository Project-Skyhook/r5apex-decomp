// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
// @decomp va=0x140f7c530 symbol=Zipline_UpdateState_140F7C530 size=508 subsys=particles
// Advances zipline attachment state on the owning entity and outputs the target handle when ready.

#include "tier0/platform.h"
#include <cstddef>

namespace ZiplineState_140F7C530
{

struct CGlobalVars
{
    u8 pad00[0x10];
    f32 curtime;            // +0x10
};

struct NetworkStateChanged { void** vtable; };

struct OwnerEntity
{
    u8 pad00[0xfe4];
    f32 m_flStateTimer;     // +0xfe4
    u8 padFe8[0x4aa8];
    NetworkStateChanged m_net; // +0x5a90
    u8 pad5a98[0x238];
    u8 m_b5cd0;             // +0x5cd0
    u8 pad5cd1[0x03];
    f32 m_flStartTime;      // +0x5cd4
    u8 m_b5cd8;             // +0x5cd8
    u8 m_b5cd9;             // +0x5cd9
    u8 pad5cda[0x02];
    s32 m_nTargetId;        // +0x5cdc
    u8 pad5ce0[0x08];
    u8 m_b5ce8;             // +0x5ce8
};
static_assert(offsetof(OwnerEntity, m_flStateTimer) == 0xfe4, "m_flStateTimer");
static_assert(offsetof(OwnerEntity, m_net) == 0x5a90, "m_net");
static_assert(offsetof(OwnerEntity, m_b5cd0) == 0x5cd0, "m_b5cd0");
static_assert(offsetof(OwnerEntity, m_b5cd8) == 0x5cd8, "m_b5cd8");
static_assert(offsetof(OwnerEntity, m_b5cd9) == 0x5cd9, "m_b5cd9");
static_assert(offsetof(OwnerEntity, m_nTargetId) == 0x5cdc, "m_nTargetId");
static_assert(offsetof(OwnerEntity, m_b5ce8) == 0x5ce8, "m_b5ce8");

struct ZiplineObj
{
    u8 pad00[0x68];
    s32 m_nBaseId;          // +0x68
    u8 pad6c[0x154];
    OwnerEntity* m_pOwner;  // +0x1c0
};

extern "C" CGlobalVars* g_pGlobals_14D4EC368;
extern "C" void Entity_InvalidatePhys_140B5DFD0(OwnerEntity* ent, s32 flags);
extern "C" void Entity_UpdatePhys_140CCCCA0(OwnerEntity* ent);
extern "C" bool Zipline_CheckActive_140F7BF00(ZiplineObj* self);
extern "C" bool Zipline_CheckTarget_140F7BE30(ZiplineObj* self, s32 id1, s32 id2, f32 startTime);

static FORCEINLINE void NotifyChanged(OwnerEntity* ent, void* field)
{
    using FnNotify = void (*)(NetworkStateChanged*, void*);
    reinterpret_cast<FnNotify>(ent->m_net.vtable[0])(&ent->m_net, field);
}

static FORCEINLINE void ClearTimer(OwnerEntity* ent)
{
    if (ent->m_flStateTimer != 0.0f)
    {
        ent->m_flStateTimer = 0.0f;
        Entity_InvalidatePhys_140B5DFD0(ent, 8);
        Entity_UpdatePhys_140CCCCA0(ent);
    }
}

} // namespace ZiplineState_140F7C530

extern "C" DECOMP_NOINLINE bool Zipline_UpdateState_140F7C530(
    ZiplineState_140F7C530::ZiplineObj* self,
    s32* outId)
{
    using namespace ZiplineState_140F7C530;

    OwnerEntity* owner = self->m_pOwner;
    if (!owner->m_b5cd0)
        return false;

    if (owner->m_b5cd8)
    {
        u8* f = &owner->m_b5cd8;
        NetworkStateChanged* net = reinterpret_cast<NetworkStateChanged*>(f - (0x5cd8 - 0x5a90));
        reinterpret_cast<void (*)(NetworkStateChanged*, void*)>(net->vtable[0])(net, f);
        *f = 0;
        ClearTimer(self->m_pOwner);
    }
    else if (Zipline_CheckTarget_140F7BE30(self, owner->m_nTargetId, owner->m_nTargetId, owner->m_flStartTime))
    {
        OwnerEntity* o1 = self->m_pOwner;
        if (o1->m_b5cd0)
        {
            u8* f = &o1->m_b5cd0;
            NetworkStateChanged* net = reinterpret_cast<NetworkStateChanged*>(f - (0x5cd0 - 0x5a90));
            reinterpret_cast<void (*)(NetworkStateChanged*, void*)>(net->vtable[0])(net, f);
            *f = 0;
        }
        OwnerEntity* o2 = self->m_pOwner;
        if (o2->m_b5ce8 != 1)
        {
            u8* f = &o2->m_b5ce8;
            NetworkStateChanged* net = reinterpret_cast<NetworkStateChanged*>(f - (0x5ce8 - 0x5a90));
            reinterpret_cast<void (*)(NetworkStateChanged*, void*)>(net->vtable[0])(net, f);
            *f = 1;
        }
        return false;
    }

    if ((g_pGlobals_14D4EC368->curtime - self->m_pOwner->m_flStartTime) > 0.2f
        && Zipline_CheckActive_140F7BF00(self))
    {
        OwnerEntity* o1 = self->m_pOwner;
        if (o1->m_b5cd0)
        {
            NotifyChanged(o1, &o1->m_b5cd0);
            o1->m_b5cd0 = 0;
        }
        OwnerEntity* o2 = self->m_pOwner;
        if (o2->m_b5cd9)
        {
            NotifyChanged(o2, &o2->m_b5cd9);
            o2->m_b5cd9 = 0;
        }
        ClearTimer(self->m_pOwner);
        return false;
    }

    s32 id = self->m_pOwner->m_nTargetId;
    if (id == 0x2d3)
        id = self->m_nBaseId + 0x2d3;

    *outId = id;
    return true;
}
