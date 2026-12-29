// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stddef.h>
#include <stdint.h>

// --- Merged from sh_combat_ops_ltcg_10.cpp ---
namespace ag_u0 {
// Physics solver dispatch helper (dead stack arg5 eliminated under LTCG).

namespace PhysSolverW3J {

static volatile u64 g_sink_w3jsl = 0;

static DECOMP_NOINLINE void Solver1_140AAD0F0_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 1;
}
static DECOMP_NOINLINE void Solver2_140AAD720_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 2;
}
static DECOMP_NOINLINE void Solver3_140AADFC0_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 3;
}
static DECOMP_NOINLINE void Solver4_140AAE570_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 /*dead*/, u32 e) {
    g_sink_w3jsl += reinterpret_cast<u64>(self) + a + b + c + e + 4;
}

extern "C" {
extern u8* g_ModePtr_w3jsl;
void __fastcall Solver0_140AAAF20_w3jsl(u8* self, u32 a, u32 b, u32 c, u32 d, u32 e);
}

} // namespace PhysSolverW3J

using namespace PhysSolverW3J;

extern "C" __declspec(dllexport) void Keep_PhysSolver_w3j(u8* s, u32 a, u32 b, u32 c, u32 d, u32 e) {
    Solver1_140AAD0F0_w3jsl(s, a, b, c, d, e);
    Solver2_140AAD720_w3jsl(s, a, b, c, d, e);
    Solver3_140AADFC0_w3jsl(s, a, b, c, d, e);
    Solver4_140AAE570_w3jsl(s, a, b, c, d, e);
}

// @decomp va=0x140aaaea0 size=115 status=cleaned symbol=Phys_DispatchSolver_w3j
extern "C" DECOMP_NOINLINE void Phys_DispatchSolver_w3j(u8* self, u32 a, u32 b, u32 c, u32 d, u32 e) {
    if (*reinterpret_cast<s32*>(g_ModePtr_w3jsl + 0x6c) != 2 &&
        self[0x74] == 0 &&
        *reinterpret_cast<s32*>(self + 0x70) == 0) {
        Solver0_140AAAF20_w3jsl(self, a, b, c, d, e);
        return;
    }
    if (*reinterpret_cast<s32*>(self + 0x70) == 3) {
        if (self[0x11c]) {
            Solver1_140AAD0F0_w3jsl(self, a, b, c, d, e);
        } else {
            Solver2_140AAD720_w3jsl(self, a, b, c, d, e);
        }
    } else {
        if (self[0x11c]) {
            Solver3_140AADFC0_w3jsl(self, a, b, c, d, e);
        } else {
            Solver4_140AAE570_w3jsl(self, a, b, c, d, e);
        }
    }
}
} // namespace ag_u0

// --- Merged from sh_combat_ops_ltcg_11.cpp ---
namespace ag_u1 {
// game/shared: client weapon switch eligibility check.

namespace WcGraceW3L {

struct CBaseEntity {
    u8 pad00[0x1344];
    s32 m_state1344;    // 0x1344
    u8 pad1348[0x319];
    u8 m_flag1661;      // 0x1661
    u8 pad1662[0x4a6];
    u8 m_flag1B08;      // 0x1B08
    u8 pad1b09[0x251];
    u8 m_flag1D5A;      // 0x1D5A
    u8 pad1d5b[0xa85];
    s32 m_mode27E0;     // 0x27E0
};

extern "C" {
extern volatile u32 g_sink_w3lg;
extern volatile bool g_bsink_w3lg;
}

static DECOMP_NOINLINE bool ClientWep_IsInGrace_140A25F50_w3lg(CBaseEntity* self) {
    g_sink_w3lg = self->m_state1344;
    return g_bsink_w3lg;
}

static DECOMP_NOINLINE bool ClientWep_IsBusy_140A50760_w3lg(CBaseEntity* self) {
    return self->m_state1344 == 5 || self->m_state1344 == 6 || ClientWep_IsInGrace_140A25F50_w3lg(self) || self->m_flag1661 != 0;
}

} // namespace WcGraceW3L

using namespace WcGraceW3L;

extern "C" __declspec(dllexport) void _keep_w3lg(CBaseEntity* e) {
    ClientWep_IsInGrace_140A25F50_w3lg(e);
    ClientWep_IsBusy_140A50760_w3lg(e);
}

// @decomp va=0x140a3de40 size=104 status=cleaned symbol=ClientWep_CanSwitchTo_w3l
extern "C" DECOMP_NOINLINE bool ClientWep_CanSwitchTo_w3l(CBaseEntity* self, CBaseEntity* other) {
    if (!other) {
        return false;
    }
    s32 mode = self->m_mode27E0;
    if (static_cast<u32>(mode - 1) > 4) {
        return true;
    }
    if (mode == 3) {
        return true;
    }
    if (static_cast<u32>(mode - 4) <= 1) {
        return true;
    }
    if (self->m_flag1B08 && self->m_state1344 == 0x11) {
        return true;
    }
    if (ClientWep_IsBusy_140A50760_w3lg(self) && self->m_flag1D5A) {
        if (static_cast<u32>(other->m_mode27E0 - 4) <= 1) {
            return true;
        }
    }
    return false;
}
} // namespace ag_u1

// --- Merged from sh_combat_ops_ltcg_12.cpp ---
namespace ag_u2 {
// Source Engine: Compact weapons_and_combat helpers compiled with interprocedural register preservation.

struct ClientWep_w6cwl { u8 pad0[0x1344]; s32 state; u8 pad1[0x319]; u8 flag_1661; };
struct ServerWep_w6cwl { u8 pad0[0x1234]; s32 state; u8 pad1[0x319]; u8 flag_1551; };
struct PhysWorld_w6cwl { u8 pad0[0x40]; s32 tickLimit; u8 pad1[0x4]; s32 lockDepth; };
struct PhysBody_w6cwl { PhysWorld_w6cwl* world; u8 pad0[0x38]; u32 flags; u8 pad1[0xA8]; float field_ec; };
struct PhysObj_w6cwl { u8 pad[0x8]; PhysBody_w6cwl* body; };
struct Vec3_w6cwl { float x, y, z; };
struct Ent_w6cwl { void (**vtable)(); u8 pad0[0x3e0]; s32 field_3e8; u8 pad1[0x7d4]; u8 sub_bc0; };

extern "C" {
    extern volatile u32 g_sink_w6cwl;
    extern volatile bool g_bsink_w6cwl;
    extern u8* g_psink_w6cwl;
}

static DECOMP_NOINLINE bool ClientWep_Check_a25f50(ClientWep_w6cwl* self) { g_sink_w6cwl = self->state; return g_bsink_w6cwl; }
static DECOMP_NOINLINE bool ServerWep_Check_feab90(ServerWep_w6cwl* self) { g_sink_w6cwl = self->state; return g_bsink_w6cwl; }
static DECOMP_NOINLINE void PhysBody_GetVec_a88530(Vec3_w6cwl* out, PhysBody_w6cwl* body)
{
    out->x = body->field_ec;
    out->y = 0.0f;
    out->z = 0.0f;
}
static DECOMP_NOINLINE void PhysBody_Wake_aa66a0(PhysBody_w6cwl* body) { g_sink_w6cwl = body->flags; }
static DECOMP_NOINLINE void Sub_898f30(void* p)
{
    u64 v = reinterpret_cast<u64>(p);
    g_psink_w6cwl = static_cast<u8*>(p);
    g_sink_w6cwl = static_cast<u32>(v ^ (v >> 32));
}

extern "C" __declspec(dllexport) void _keep_w6cwl()
{
    ClientWep_Check_a25f50(nullptr);
    ServerWep_Check_feab90(nullptr);
    PhysBody_GetVec_a88530(nullptr, nullptr);
    PhysBody_Wake_aa66a0(nullptr);
    Sub_898f30(nullptr);
}

// @decomp va=0x140a50760 symbol=ClientWep_IsBusy_a50760 status=cleaned name=sub_140a50760 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ClientWep_IsBusy_a50760(ClientWep_w6cwl* self)
{
    return self->state == 5 || self->state == 6 || ClientWep_Check_a25f50(self) || self->flag_1661 != 0;
}

// @decomp va=0x141013440 symbol=ServerWep_IsBusy_1013440 status=cleaned name=sub_141013440 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE bool ServerWep_IsBusy_1013440(ServerWep_w6cwl* self)
{
    return self->state == 5 || self->state == 6 || ServerWep_Check_feab90(self) || self->flag_1551 != 0;
}

// @decomp va=0x140a89460 symbol=C_PhysicsObject_vfunc34_a89460 status=cleaned name=C_PhysicsObject::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE Vec3_w6cwl* C_PhysicsObject_vfunc34_a89460(PhysObj_w6cwl* self, Vec3_w6cwl* out)
{
    PhysBody_GetVec_a88530(out, self->body);
    return out;
}

// @decomp va=0x140a89380 symbol=C_PhysicsObject_vfunc24_a89380 status=cleaned name=C_PhysicsObject::vfunc_24 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void C_PhysicsObject_vfunc24_a89380(PhysObj_w6cwl* self)
{
    PhysBody_w6cwl* body = self->body;
    if (!(body->flags & 4u))
    {
        body->world->lockDepth++;
        PhysBody_Wake_aa66a0(body);
        body->world->lockDepth--;
    }
}

// @decomp va=0x1409ca9d0 symbol=Ent_Reset_9ca9d0 status=cleaned name=sub_1409ca9d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Ent_Reset_9ca9d0(Ent_w6cwl* self)
{
    self->field_3e8 = 0;
    Sub_898f30(&self->sub_bc0);
    typedef void (*Fn)(Ent_w6cwl*);
    reinterpret_cast<Fn>(self->vtable[0x328 / 8])(self);
}
} // namespace ag_u2

// --- Merged from sh_combat_ops_ltcg_4.cpp ---
namespace ag_u3 {
// Source Engine game/shared: Squirrel native weapon bindings using sq_getentity and sq_cleanup.

namespace
{
struct SQObject_sq
{
    u32 type;     // +0x00
    u32 pad04;    // +0x04
    union
    {
        s32 iVal; // +0x08
        f32 fVal; // +0x08
        void* pVal;
    };
};

struct SQVM_Sub_sq
{
    u8 pad00[0x4428];
    void* obj4428;
    u8 pad4430[0x08];
    s32 count4438;
};

struct SQVM_sq
{
    u8 pad00[0x58];
    SQObject_sq* stack; // +0x58
    SQVM_Sub_sq* sub;   // +0x60
};

static volatile u64 g_sq_sink;

extern "C" bool sq_getentity_1410586e0(SQVM_sq* vm, void** outEnt);
extern "C" void sq_cleanup_141055b50(void* obj, SQVM_sq* vm);
extern "C" void sq_pushent_1405a90b0(SQVM_sq* vm, void* val);
extern "C" void* Wep_140a41170(void* ent, const char* a1, u8* a2, u8* a3, u8 flag);

static DECOMP_NOINLINE bool Wep_ModOp_140c73a70(SQVM_sq* vm, void* unused_rdx, s32 idx, u8* modData, u8 op)
{
    (void)unused_rdx;
    g_sq_sink = reinterpret_cast<u64>(vm) + static_cast<u64>(idx) + reinterpret_cast<u64>(modData) + op;
    return g_sq_sink != 0;
}

static __forceinline s32 SQ_ExtractInt_sq(const SQObject_sq* obj)
{
    s32 res = -1;
    u32 t = obj->type;
    if ((t & 0x04000000u) != 0)
    {
        if (t == 0x05000004u)
            res = static_cast<s32>(obj->fVal);
        else
            res = obj->iVal;
    }
    return res;
}

static __forceinline s32 SQ_ModOpImpl_sq(SQVM_sq* vm, u8 op)
{
    u8* ent;
    if (!sq_getentity_1410586e0(vm, reinterpret_cast<void**>(&ent)))
        return -1;
    s32 ret = -1;
    s32 idx = SQ_ExtractInt_sq(&vm->stack[1]);
    bool ok = Wep_ModOp_140c73a70(vm, nullptr, idx, ent + 0x17e0, op);
    s32 res = ok ? 1 : 0;
    SQVM_Sub_sq* sub = vm->sub;
    if (sub->count4438 != 0)
        sq_cleanup_141055b50(sub->obj4428, vm);
    else
        ret = res;
    return ret;
}
} // namespace

extern "C" __declspec(dllexport) bool KeepWepModOp_140c73a70(SQVM_sq* vm, void* unused_rdx, s32 idx, u8* modData, u8 op)
{
    return Wep_ModOp_140c73a70(vm, unused_rdx, idx, modData, op);
}

// @decomp va=0x140a628e0 symbol=SQ_Wep_140a628e0 status=cleaned name=sub_140a628e0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_Wep_140a628e0(SQVM_sq* vm)
{
    void* ent;
    if (sq_getentity_1410586e0(vm, &ent))
    {
        u8* s = reinterpret_cast<u8*>(vm->stack);
        const char* a1 = *reinterpret_cast<const char**>(s + 0x18) + 0x40;
        u8 flag = (*reinterpret_cast<s32*>(s + 0x48) != 0) ? 1 : 0;
        void* res = Wep_140a41170(ent, a1, s + 0x24, s + 0x34, flag);
        sq_pushent_1405a90b0(vm, res);
        if (vm->sub->count4438 == 0)
            return 1;
        sq_cleanup_141055b50(vm->sub->obj4428, vm);
    }
    return -1;
}

// @decomp va=0x141021270 symbol=SQ_WepModOp_1 status=cleaned name=sub_141021270 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_1(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 1); }

// @decomp va=0x141021370 symbol=SQ_WepModOp_2 status=cleaned name=sub_141021370 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_2(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 2); }

// @decomp va=0x141021420 symbol=SQ_WepModOp_3 status=cleaned name=sub_141021420 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_3(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 3); }

// @decomp va=0x1410214d0 symbol=SQ_WepModOp_6 status=cleaned name=sub_1410214d0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_6(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 6); }

// @decomp va=0x141021580 symbol=SQ_WepModOp_4 status=cleaned name=sub_141021580 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_4(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 4); }

// @decomp va=0x141021630 symbol=SQ_WepModOp_5 status=cleaned name=sub_141021630 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE s32 SQ_WepModOp_5(SQVM_sq* vm) { return SQ_ModOpImpl_sq(vm, 5); }
} // namespace ag_u3

// --- Merged from sh_combat_ops_ltcg_5.cpp ---
namespace ag_u4 {
// Source Engine game/shared: compact weapon, placement helper, and wallrun curve virtual wrappers.

namespace
{
struct GlobalFlag_wt
{
    u8 pad00[0x6c];
    s32 flag6c;
};

static volatile u64 g_wt_sink;

extern "C" GlobalFlag_wt* g_pWallrunGlobal_14233c068;
extern "C" void Weapon_Base40_140cc5200(void* self);
extern "C" void Placement_Base23_140cfa810(void* self);
extern "C" void Placement_Sub_140b72690(void* sub, u64 zero);
extern "C" void Wallrun_Base34_140ce57b0(void* self);

static DECOMP_NOINLINE void Weapon_Post40_141020da0(void* unused_self, void** ppSelf)
{
    (void)unused_self;
    g_wt_sink = reinterpret_cast<u64>(ppSelf);
}

static DECOMP_NOINLINE void Placement_Post_140f81100(void* unused_self, void* same)
{
    (void)unused_self;
    g_wt_sink = reinterpret_cast<u64>(same);
}

static DECOMP_NOINLINE void Wallrun_Post_140f96520(void* self, s32 u1, s32 u2, s32 u3, f32 z0)
{
    (void)u1;
    (void)u2;
    (void)u3;
    g_wt_sink = reinterpret_cast<u64>(self) + *reinterpret_cast<u32*>(&z0);
}

static DECOMP_NOINLINE void Wep_Call7_140a4f230(
    void* a0, u8 a1, u8 a2, u8 a3, u8 unused_a4,
    u8 a5, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10, u8 a11)
{
    (void)unused_a4;
    g_wt_sink = reinterpret_cast<u64>(a0) + a1 + a2 + a3 + a5 + a6 + a7 + a8 + a9 + a10 + a11;
}
} // namespace

extern "C" __declspec(dllexport) void KeepWeaponPost40_141020da0(void* u, void** p)
{
    Weapon_Post40_141020da0(u, p);
}

extern "C" __declspec(dllexport) void KeepPlacementPost_140f81100(void* u, void* s)
{
    Placement_Post_140f81100(u, s);
}

extern "C" __declspec(dllexport) void KeepWallrunPost_140f96520(void* s, s32 u1, s32 u2, s32 u3, f32 z)
{
    Wallrun_Post_140f96520(s, u1, u2, u3, z);
}

extern "C" __declspec(dllexport) void KeepWepCall7_140a4f230(
    void* a0, u8 a1, u8 a2, u8 a3, u8 unused_a4,
    u8 a5, u8 a6, u8 a7, u8 a8, u8 a9, u8 a10, u8 a11)
{
    Wep_Call7_140a4f230(a0, a1, a2, a3, unused_a4, a5, a6, a7, a8, a9, a10, a11);
}

// @decomp va=0x141000170 symbol=CWeaponX_vfunc40 status=cleaned name=CWeaponX::vfunc_40 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWeaponX_vfunc40(void* self)
{
    Weapon_Base40_140cc5200(self);
    void* tmp = self;
    Weapon_Post40_141020da0(self, &tmp);
}

// @decomp va=0x140f81320 symbol=CInfoPlacementHelper_vfunc23 status=cleaned name=CInfoPlacementHelper::vfunc_23 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CInfoPlacementHelper_vfunc23(u8* self)
{
    Placement_Base23_140cfa810(self);
    Placement_Sub_140b72690(self + 0x328, 0);
    Placement_Post_140f81100(self, self);
}

// @decomp va=0x140f964e0 symbol=CWallrunCurve_vfunc34 status=cleaned name=CWallrunCurve::vfunc_34 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void CWallrunCurve_vfunc34(u8* self)
{
    Wallrun_Base34_140ce57b0(self);
    if ((self[0x5e0] & 4) != 0 || g_pWallrunGlobal_14233c068->flag6c != 0)
    {
        Wallrun_Post_140f96520(self, 0, 0, 0, 0.0f);
    }
}

// @decomp va=0x140a4f6a0 symbol=Wep_Call7_140a4f6a0 status=cleaned name=sub_140a4f6a0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Wep_Call7_140a4f6a0(void* self, u8 a1, u8 a2, u8 a3)
{
    Wep_Call7_140a4f230(self, a1, a2, a3, 0, 0, 1, 0, 0, 0, 0, 0);
}
} // namespace ag_u4

// --- Merged from sh_combat_ops_ltcg_6.cpp ---
namespace ag_u5 {
// Server NPC Spectre spawn helper and client-only warning guard matched under LTCG.


typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct ServerGlobals_w3d_sp {
    u8 pad00[0x10];
    s32 tickcount;
};

struct CNPC_Spectre_w3d {
    void** vtbl;
    u8 pad08[0x60];
    const char* m_pName;
    u8 pad70[0x5b88];
    u32 m_flags5BF8;
    u8 pad5bfc[0x2c];
    u8* m_pSub5C28;
    u8 pad5c30[0x28];
    s32 m_tick5C58;

    void PreSpawn() {
        using Fn = void (__fastcall*)(CNPC_Spectre_w3d*);
        reinterpret_cast<Fn>(vtbl[0xc0 / 8])(this);
    }
};

extern "C" {
    ServerGlobals_w3d_sp* g_pGlobals_sv_w3d_sp;
    void NPC_SetName_w3d_sp(void* self, const char* name);
    void Combatant_V23_w3d_sp(void* self);

    u8 g_clientSys_co_w3d;
    void Warn_co_w3d(const char* msg);
    void EmitCore_co_w3d(void* sys, const u32* pHandle, u32 a, u32 b);
}

static DECOMP_NOINLINE void Emit_co_w3d(void* sys, const u32* pHandle, u32 a, u32 b, u32 /*c*/) {
    EmitCore_co_w3d(sys, pHandle, a, b);
}

extern "C" __declspec(dllexport) void Keep_Emit_co_w3d(void* sys, const u32* pHandle, u32 a, u32 b, u32 c) {
    Emit_co_w3d(sys, pHandle, a, b, c);
}

// @decomp va=0x14102d380 size=105 status=cleaned symbol=CNPC_Spectre_vfunc23_w3d
extern "C" DECOMP_NOINLINE void CNPC_Spectre_vfunc23_w3d(CNPC_Spectre_w3d* self) {
    self->PreSpawn();
    NPC_SetName_w3d_sp(self, self->m_pName ? self->m_pName : "");
    self->m_flags5BF8 |= 0x480u;
    Combatant_V23_w3d_sp(self);
    *reinterpret_cast<u32*>(self->m_pSub5C28 + 0x158) |= 2u;
    self->m_flags5BF8 |= 0x60u;
    self->m_tick5C58 = g_pGlobals_sv_w3d_sp->tickcount;
}

// @decomp va=0x140a6e650 size=91 status=cleaned symbol=WC_CheckClientOnly_w3d
extern "C" DECOMP_NOINLINE void WC_CheckClientOnly_w3d(u8* ent) {
    if (!ent) {
        Warn_co_w3d("IsClientOnly called on a null entity.\n");
    } else if (ent[0x520]) {
        return;
    }
    if ((ent[0x948] & 8) || ent[0x968]) {
        u32 h = *reinterpret_cast<u32*>(ent + 8);
        Emit_co_w3d(&g_clientSys_co_w3d, &h, 0, 0, 0);
    }
}
} // namespace ag_u5

// --- Merged from sh_combat_ops_ltcg_7.cpp ---
namespace ag_u6 {
// Client physics object velocity helper under LTCG.


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct Vec3_w3e_fl {
    float x, y, z;
};

struct ClientEntEntry_w3e_fl {
    void* ent;
    u32 serial;
    u8 pad0c[0x14];
};

struct PhysGlobal_w3e_fl {
    u8 pad00[0x10];
    void* staticPhys;
};

struct PhysCoreObj_w3e_fl {
    u8 pad00[0x48];
    s32 lockCount;
};

struct Kick_w3e_fl {
    float pitch;
    float yaw;
    float pitchRange;
    float yawRange;
};

struct KickPattern_w3e_fl {
    u8 pad00[0x24];
    Kick_w3e_fl kicks[1];
};

struct RandomStream_w3e_fl {
    struct Methods {
        void (*Seed)(RandomStream_w3e_fl*, s32);
        void* unused;
        float (*RandomFloat)(RandomStream_w3e_fl*, float, float);
        s32 (*RandomInt)(RandomStream_w3e_fl*, s32, s32);
    }* methods;
};

extern "C" {
    extern ClientEntEntry_w3e_fl g_ClientEntList_w3e_fl[];
    extern PhysGlobal_w3e_fl* g_pPhysGlobal_w3e_fl;
    extern RandomStream_w3e_fl* g_pRandom_w3e_fl;

    void __fastcall Phys_UnlinkCli_w3e_fl(void* obj);
}

static volatile u64 g_wakeSink_w3e_fl;

static DECOMP_NOINLINE void Phys_WakeCli_w3e_fl(void* obj) {
    g_wakeSink_w3e_fl += reinterpret_cast<u64>(obj);
}

extern "C" __declspec(dllexport) void Keep_w3e_fl(void* a) {
    Phys_WakeCli_w3e_fl(a);
}

static __forceinline void* ResolveCli_w3e_fl(u32 h) {
    if (h == 0xFFFFFFFFu) {
        return nullptr;
    }
    if (g_ClientEntList_w3e_fl[static_cast<u16>(h)].serial != (h >> 16)) {
        return nullptr;
    }
    return g_ClientEntList_w3e_fl[static_cast<u16>(h)].ent;
}

// @decomp va=0x140a88fe0 size=326 status=cleaned symbol=PhysObj_AddVelocityCli_w3e
extern "C" DECOMP_NOINLINE void PhysObj_AddVelocityCli_w3e(u8* self, const Vec3_w3e_fl* vel, const Vec3_w3e_fl* angVel) {
    Vec3_w3e_fl tmp;
    const Vec3_w3e_fl* pAng = nullptr;
    if (angVel) {
        pAng = &tmp;
        void** vtbl = *reinterpret_cast<void***>(self);
        reinterpret_cast<void(*)(u8*, Vec3_w3e_fl*, const Vec3_w3e_fl*)>(vtbl[0x178 / 8])(self, &tmp, angVel);
    }
    u8* obj = *reinterpret_cast<u8**>(self + 0x08);
    PhysCoreObj_w3e_fl* phys = *reinterpret_cast<PhysCoreObj_w3e_fl**>(obj);
    if (phys != g_pPhysGlobal_w3e_fl->staticPhys) {
        u8* owner = *reinterpret_cast<u8**>(*reinterpret_cast<u8**>(obj + 0x270) + 0x18);
        if (ResolveCli_w3e_fl(*reinterpret_cast<u32*>(owner + 0x118)) != nullptr) {
            return;
        }
        Phys_UnlinkCli_w3e_fl(obj);
    } else if (!(obj[0x40] & 4)) {
        ++phys->lockCount;
        Phys_WakeCli_w3e_fl(obj);
        --(*reinterpret_cast<PhysCoreObj_w3e_fl**>(obj))->lockCount;
    }
    if (vel) {
        *reinterpret_cast<float*>(obj + 0x1b0) += vel->x;
        *reinterpret_cast<float*>(obj + 0x1b4) += vel->y;
        *reinterpret_cast<float*>(obj + 0x1b8) += vel->z;
    }
    if (pAng) {
        *reinterpret_cast<float*>(obj + 0x1c0) += pAng->x * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c4) += pAng->y * 0.017453292f;
        *reinterpret_cast<float*>(obj + 0x1c8) += pAng->z * 0.017453292f;
    }
}

// @decomp va=0x140a49c20 size=265 status=cleaned symbol=SampleKick_Client_w3e
extern "C" DECOMP_NOINLINE void SampleKick_Client_w3e(const KickPattern_w3e_fl* pattern, float scale, s32 index, s32 seed, float* yaw, float* pitch) {
    const Kick_w3e_fl kick = pattern->kicks[index];
    g_pRandom_w3e_fl->methods->Seed(g_pRandom_w3e_fl, seed);
    const float yawSign = g_pRandom_w3e_fl->methods->RandomInt(g_pRandom_w3e_fl, 0, 1) == 0 ? -1.f : 1.f;
    *yaw = (g_pRandom_w3e_fl->methods->RandomFloat(g_pRandom_w3e_fl, 0.f, kick.yawRange * 0.5f) * yawSign + kick.yaw) * scale;
    const float pitchSign = g_pRandom_w3e_fl->methods->RandomInt(g_pRandom_w3e_fl, 0, 1) == 0 ? -1.f : 1.f;
    *pitch = (g_pRandom_w3e_fl->methods->RandomFloat(g_pRandom_w3e_fl, 0.f, kick.pitchRange * 0.5f) * pitchSign + kick.pitch) * scale;
}
} // namespace ag_u6

// --- Merged from sh_combat_ops_ltcg_8.cpp ---
namespace ag_u7 {
// Shared weapons and combat Squirrel effect wrapper with LTCG dead-arg elimination.


typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef int s32;

#define DECOMP_NOINLINE __declspec(noinline)

struct SQValObj_w3f_sql {
    u32 type;
    u32 flags;
    union {
        s32 nInt;
        float fFloat;
        const char* str;
        void* pPtr;
    };
};

struct SQVM_w3f_sql {
    u8 pad00[0x58];
    SQValObj_w3f_sql* args;
};

static volatile u64 g_sink_w3f_sql;

static DECOMP_NOINLINE void PlayVecEffect_w3f_sql(void* self, const void* a, const void* b, float c, float d, s32 /*unused*/, bool flag) {
    g_sink_w3f_sql += reinterpret_cast<u64>(self) + reinterpret_cast<u64>(a) + reinterpret_cast<u64>(b) + static_cast<u32>(c + d) + static_cast<u32>(flag);
}

extern "C" __declspec(dllexport) void Keep_w3f_sql() {
    PlayVecEffect_w3f_sql(nullptr, nullptr, nullptr, 0.0f, 0.0f, 0, false);
}

// @decomp va=0x140a52670 size=172 status=cleaned symbol=SQ_CallPlayVecEffect_w3f
extern "C" DECOMP_NOINLINE s32 SQ_CallPlayVecEffect_w3f(void* self, SQVM_w3f_sql* vm) {
    SQValObj_w3f_sql* args = vm->args;
    const void* a = (args[1].type == 0x40000u) ? (reinterpret_cast<const u8*>(args) + 0x14) : nullptr;
    const void* b = (args[2].type == 0x40000u) ? (reinterpret_cast<const u8*>(args) + 0x24) : nullptr;
    float c;
    if (args[3].type & 0x4000000u) {
        c = (args[3].type == 0x5000002u) ? static_cast<float>(args[3].nInt) : args[3].fFloat;
    }
    float d;
    if (args[4].type & 0x4000000u) {
        d = (args[4].type == 0x5000002u) ? static_cast<float>(args[4].nInt) : args[4].fFloat;
    }
    s32 flag;
    if (args[5].type == 0x1000008u) {
        flag = args[5].nInt;
    }
    PlayVecEffect_w3f_sql(self, a, b, c, d, 0, flag != 1);
    return 0;
}
} // namespace ag_u7
