#include "tier0/platform.h"

namespace
{
struct EntHandleEntry
{
    u8* m_pEnt;
    u32 m_nSerial;
    u8 reserved[20];
};

extern "C" EntHandleEntry g_EntList_141F33F58[];

static FORCEINLINE u8* ResolveEntHandle(const u32& handle)
{
    if (handle == 0xFFFFFFFF)
        return nullptr;
    EntHandleEntry* entry = &g_EntList_141F33F58[handle & 0xFFFF];
    if (entry->m_nSerial == (handle >> 16))
        return entry->m_pEnt;
    return nullptr;
}
struct Ent6E3
{
    u8 pad[0x43c];
    u32 m_hOwner;
    u8 pad2[0x5f4];
    u32 m_nFlags;
};
struct Ent6E3OwnerVtbl { void* reserved[0x2c0 / 8]; s32 (*GetTeamNum)(void*); };
extern "C" void NotifyVM_1406838D0(u8*);
struct Methods { void* reserved[0x4b8 / 8]; bool (*IsPlayer)(u8*); };
}

// @decomp va=0x140628eb0 symbol=SetVMFlagAndNotify_140628EB0 status=cleaned name=SetVMFlagAndNotify subsys=client_entities
extern "C" DECOMP_NOINLINE void SetVMFlagAndNotify_140628EB0(u8* self, u8 val)
{
    self[0x1b20] = val;
    u8* owner = ResolveEntHandle(*reinterpret_cast<u32*>(self + 0x16d8));
    if (owner && (*reinterpret_cast<Methods**>(owner))->IsPlayer(owner) && owner[0x3a92])
        NotifyVM_1406838D0(owner);
}

// @decomp va=0x1406e3050 symbol=Ent6E3_CheckTeam_1406E3050 status=cleaned name=CheckOwnerTeam subsys=client_entities
extern "C" DECOMP_NOINLINE bool Ent6E3_CheckTeam_1406E3050(Ent6E3* self, s32 team)
{
    bool b = (self->m_nFlags >> 1) & 1;
    if (b && team > 0)
    {
        u8* owner = ResolveEntHandle(self->m_hOwner);
        if (owner && team != reinterpret_cast<Ent6E3OwnerVtbl**>(owner)[0]->GetTeamNum(owner))
            return false;
    }
    return true;
}

namespace
{
struct Owner870
{
    u8 pad00[0xa2e];
    u8 flagA2E;
    u8 padA2F[0x2a4c - 0xa2f];
    s32 state2A4C;
    u8 pad2A50[0x3138 - 0x2a50];
    u32 handle3138;
};

extern "C" u8 GetOwnerState_1407D1380(Owner870*);
}

// @decomp va=0x140870920 symbol=IsOwnerStateActive_140870920 status=cleaned name=IsOwnerStateActive_140870920 subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsOwnerStateActive_140870920(Owner870* self)
{
    if (self->state2A4C != 3)
        return false;
    if (GetOwnerState_1407D1380(self) != 3)
        return false;
    // State 3 requires a live owner.
    if (reinterpret_cast<Owner870*>(ResolveEntHandle(self->handle3138))->flagA2E == 0 && self->flagA2E == 0)
        return false;
    return true;
}
