// @decomp-ltcg
// Server NPC Spectre spawn helper and client-only warning guard matched under LTCG.

#include <stddef.h>
#include <stdint.h>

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
