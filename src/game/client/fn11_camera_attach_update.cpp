#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace Fn11_870600 {

struct EntInfo {
    void* m_pEntity; // +0x00
    u32   m_serial;  // +0x08
    u8    pad0C[0x14];
};

struct IRenderable {
    int LookupAttachment(const char* name) {
        return (*(int (**)(IRenderable*, const char*))(*(uintptr_t*)this + 0xD0))(this, name);
    }
    void GetAttachment(int idx, Vector* outPos, Vector* outAng) {
        (*(void (**)(IRenderable*, int, Vector*, Vector*))(*(uintptr_t*)this + 0xD8))(this, idx, outPos, outAng);
    }
};

struct C_Ent {
    void* m_vtbl;          // +0x00
    u8 pad08[0x08];
    IRenderable m_rend;    // +0x10
    u8 pad18[0xD0];
    void* m_pObjE8;        // +0xE8
    u8 padF0[0x1254];
    int m_nAttach1344;     // +0x1344

    void VFunc360(float a, void* b, float c) {
        (*(void (**)(C_Ent*, float, void*, float))(*(uintptr_t*)this + 0x360))(this, a, b, c);
    }
    bool IsSpecial138() {
        return (*(bool (**)(C_Ent*))(*(uintptr_t*)this + 0x138))(this);
    }
};

struct GlobalVars {
    u8 pad0[0x10];
    u32 m_tick;       // +0x10
    u8 pad14[0x08];
    float m_curtime;  // +0x1C
};

struct IEngine {
    float GetTime() {
        return (*(float (**)(IEngine*))(*(uintptr_t*)this + 0x9E0))(this);
    }
};

struct CamObj {
    u8 pad0[0x98E];
    u8 m_bFlag98E;        // +0x98E
    u8 pad98F[0x17DD];
    u32 m_src[6];         // +0x216C
    u8 pad2184[0x714];
    u32 m_hTarget;        // +0x2898
    u8 pad289C[0x14];
    int m_attachIds[6];   // +0x28B0
    int m_numAttach;      // +0x28C8
    u8 pad28CC[0x14];
    u32 m_state;          // +0x28E0
    u32 m_lastState;      // +0x28E4
    u8 pad28E8[0x04];
    Vector m_camPos;      // +0x28EC
    Vector m_camAng;      // +0x28F8
    u32 m_savedTick;      // +0x2904
    u32 m_saved[6];       // +0x2908
    u8 pad2920[0x0C];
    int m_attachIdx;      // +0x292C
};

extern "C" void sub_140683EA0(CamObj* self);
extern "C" Vector* sub_1409C93F0(C_Ent* ent, Vector* out);

extern "C" GlobalVars* g_Global_14171F448;
extern "C" EntInfo     g_Global_141F33F58[];
extern "C" IEngine*    g_Global_14D415040;

static inline bool IsHandleValid(u32 h) {
    if (h == ~0u) return false;
    EntInfo* info = &g_Global_141F33F58[(u16)h];
    return info->m_serial == (h >> 16) && info->m_pEntity != 0;
}

static inline C_Ent* GetHandleEnt(u32 h) {
    u32 idx = (h != ~0u) ? (u16)h : 0xFFFFu;
    EntInfo* info = &g_Global_141F33F58[idx];
    return (info->m_serial == (h >> 16)) ? (C_Ent*)info->m_pEntity : 0;
}

} // namespace Fn11_870600

using namespace Fn11_870600;

// Updates cached camera attachment position/angles from the tracked entity.
// @decomp va=0x140870600 symbol=Func_140870600 status=cleaned name=CameraAttach_Update subsys=client_entities
extern "C" DECOMP_NOINLINE void Func_140870600(CamObj* self, bool bSkipIfUnchanged)
{
    if (self->m_lastState != self->m_state) {
        self->m_savedTick = g_Global_14171F448->m_tick;
        for (int i = 0; i < 6; ++i)
            self->m_saved[i] = self->m_src[i];
        sub_140683EA0(self);
        self->m_lastState = self->m_state;
        self->m_bFlag98E = 1;
    } else if (bSkipIfUnchanged) {
        return;
    }

    if (!IsHandleValid(self->m_hTarget))
        return;

    C_Ent* pEnt = GetHandleEnt(self->m_hTarget);
    float flTime = g_Global_14D415040->GetTime();
    pEnt->VFunc360(flTime, pEnt->m_pObjE8, g_Global_14171F448->m_curtime);

    C_Ent* pOwner = 0;
    int attach;
    if (pEnt->IsSpecial138()) {
        attach = pEnt->m_nAttach1344;
        pOwner = pEnt;
    } else if (self->m_numAttach > 0) {
        attach = self->m_attachIds[self->m_attachIdx];
    } else {
        attach = pEnt->m_rend.LookupAttachment("CAMERA");
        if (attach <= 0)
            attach = pEnt->m_rend.LookupAttachment("HEADFOCUS");
    }

    if (attach > 0) {
        pEnt->m_rend.GetAttachment(attach, &self->m_camPos, &self->m_camAng);
        Vector* pPos = &self->m_camPos;
        if (pOwner) {
            Vector tmp;
            Vector* off = sub_1409C93F0(pOwner, &tmp);
            pPos->x -= off->x;
            pPos->y -= off->y;
            pPos->z -= off->z;
        }
    }
}
