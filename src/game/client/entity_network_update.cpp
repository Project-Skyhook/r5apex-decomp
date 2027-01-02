#include "tier0/index_bits.h"
#include <intrin.h>
#include "tier0/pointer_bits.h"
#include <cstddef>
#include "tier0/platform.h"

namespace ClientNetworkUpdate
{
struct EntInfo
{
    void* m_pEntity; // +0x00
    u32 m_nSerial;   // +0x08
    u8 m_pad0C[0x14];
};

struct Ent61A_OuterVtbl
{
    u8 m_pad00[0xC0];
    void (*FuncC0)(void* self);
    u8 m_padC8[0x2F8];
    bool (*Check3C0)(void* self);
};

struct Ent61A_Vtbl
{
    u8 m_pad00[0x28];
    void (*Func28)(void* self, s32 mode);
};

struct Ent61A_Real
{
    Ent61A_Vtbl* vtbl;
    u8 m_pad08[0xF8];
    u32 m_hRef;        // +0x100
    u8 m_pad104[0x278];
    u32 m_f37C;        // +0x37C
    u8 m_pad380[0x50];
    s32 m_n3D0;        // +0x3D0
    u8 m_pad3D4[0x3C];
    s32 m_n410;        // +0x410
    s32 m_n414;        // +0x414
    s32 m_n418;        // +0x418
    u8 m_pad41C[0x20];
    s32 m_n43C;        // +0x43C
    u8 m_pad440[0x2E0];
    s32 m_n720;        // +0x720
    s32 m_n724;        // +0x724
    u8 m_b728;         // +0x728
    u8 m_pad729[0xD7];
    s32 m_n800;        // +0x800
    u8 m_b804;         // +0x804
    u8 m_b805;         // +0x805
    u8 m_pad806[0x3E];
    s32 m_n844;        // +0x844
    s32 m_n848;        // +0x848
    s32 m_n84C;        // +0x84C
    u8 m_pad850[0x4C];
    u8 m_sub89C[0x10]; // +0x89C
};

struct Ent61A_Outer
{
    Ent61A_OuterVtbl* vtbl;
    byte reserved[0x10];
    Ent61A_Real network;
};
static_assert(offsetof(Ent61A_Outer, network) == 0x18, "Network interface offset");

extern "C" EntInfo g_EntInfo_141F33F58[];
extern "C" bool Ent61A_Check_1405BE1D0(void* self, s32 mode, u8* sub);
// @decomp va=0x14061aae0 symbol=shared_vfunc_61aae0_14061AAE0 status=cleaned name=shared_vfunc_61aae0 subsys=client_entities
extern "C" DECOMP_NOINLINE void shared_vfunc_61aae0_14061AAE0(Ent61A_Real* self, s32 mode)
{
    void* entity = PointerOps::ThroughCarry(static_cast<void*>(nullptr));
    Ent61A_Outer* outer = reinterpret_cast<Ent61A_Outer*>(reinterpret_cast<uintptr_t>(self) - offsetof(Ent61A_Outer, network));
    if (Ent61A_Check_1405BE1D0(!outer ? entity : self, mode, self->m_sub89C))
        self->vtbl->Func28(self, mode);
    if (mode == 1 && !outer->vtbl->Check3C0(outer))
        outer->vtbl->FuncC0(outer);
    self->m_n844 = self->m_n410;
    self->m_n848 = self->m_n414;
    self->m_n84C = self->m_n418;
    self->m_n720 = self->m_n43C;
    self->m_n724 = self->m_n3D0;
    self->m_b728 = (self->m_f37C >> 13) & 1;
    s32 id = IndexOps::ThroughCarry(-1);
    u32 h = PointerOps::ThroughCarry(self)->m_hRef;
    if (h != 0xFFFFFFFF)
    {
        EntInfo& info = g_EntInfo_141F33F58[static_cast<u16>(h)];
        if (info.m_nSerial == (h >> 16))
            entity = info.m_pEntity;
        if (entity)
            id = *reinterpret_cast<s32*>(static_cast<u8*>(entity) + 8);
    }
    self->m_n800 = id;
    _ReadWriteBarrier();
    self->m_b804 = PointerOps::ThroughCarry(self)->m_b805;
}

}
