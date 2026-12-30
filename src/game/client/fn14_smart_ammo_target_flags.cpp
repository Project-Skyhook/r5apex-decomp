#include "tier0/platform.h"
#include "tier0/memalloc.h"
#include "tier1/utlvector.h"
#include "mathlib/vector.h"

namespace Fn14_61DF10 {

struct EntSlot {
    u32 m_b0 : 5;
    u32 m_b5 : 4;
    u32 m_b9 : 1;
    u32 m_b10 : 14;
    u32 m_rest : 8;
    u32 m_val04; // +0x04
    u8  pad08[8];
};

struct EntVec {
    void** m_pData;     // +0x00
    s64    m_nAlloc;    // +0x08
    s64    m_nGrow;     // +0x10
    int    m_nSize;     // +0x18
    u8     pad1C[4];
};

struct IBaseEnt {
    void** vtbl;
    bool IsSmartAmmoIgnored() {
        return ((bool (*)(IBaseEnt*))vtbl[0x598 / 8])(this);
    }
};

struct C_ClientEnt {
    u8  pad0[0x20];
    u32 m_u20;        // +0x20
    u8  pad24[0x358];
    u32 m_flags37C;   // +0x37C
    u32 m_prev380;    // +0x380
    u8  pad384[0xA5];
    u8  m_b429;       // +0x429
    u8  pad42A[0x0F];
    u8  m_b439;       // +0x439
    u8  pad43A[0x2F0];
    u16 m_hSlot72A;   // +0x72A
    u8  pad72C[0xC0];
    u32 m_u7EC;       // +0x7EC
};

extern "C" {
    void sub_1405C5430(u32* pBits, u32 val, float fMax, float fZero);
    void sub_1406B65D0(EntVec* pVec, s64 grow);
    void sub_1408DDB70(const char* fmt, ...);

    extern EntVec  g_Global_142337CB0;
    extern EntSlot g_Global_1643F2B60[];
    extern EntVec  g_Global_16570D6F0;
}

static __forceinline int VecFind(EntVec* v, void* elem) {
    for (int i = 0; i < v->m_nSize; ++i) {
        if (v->m_pData[i] == elem)
            return i;
    }
    return -1;
}

static __forceinline void VecFastRemove(EntVec* v, int idx) {
    if (idx != -1) {
        int n = v->m_nSize;
        if (n > 0) {
            if (idx != n - 1)
                v->m_pData[idx] = v->m_pData[n - 1];
            --v->m_nSize;
        }
    }
}

static __forceinline void VecFastRemove2(EntVec* v, int idx) {
    if (idx != -1 && v->m_nSize > 0) {
        void** base = v->m_pData;
        int last = v->m_nSize - 1;
        if (idx != last)
            base[idx] = base[last];
        --v->m_nSize;
    }
}

static __forceinline void VecAddToTail(EntVec* v, void* elem) {
    int n = v->m_nSize;
    s64 grow = (s64)(n + 1) - v->m_nAlloc;
    if (grow > 0)
        sub_1406B65D0(v, grow);
    ++v->m_nSize;
    v->m_pData[n] = elem;
}

} // namespace Fn14_61DF10

using namespace Fn14_61DF10;

// Updates slot flags and registers/unregisters smart ammo target list membership on flag changes.
// @decomp va=0x14061df10 symbol=Func_14061DF10 status=cleaned name=shared_vfunc_61df10 subsys=client_entities
extern "C" DECOMP_NOINLINE void Func_14061DF10(C_ClientEnt* pThis)
{
    u16 h = pThis->m_hSlot72A;
    if (h != 0xFFFD) {
        EntSlot* slot = &g_Global_1643F2B60[h];
        u32 v2 = pThis->m_b429;
        if (slot->m_b0 != v2)
            sub_1405C5430((u32*)slot, v2, 3.4028234663852886e+38f, 0.0f);
        slot->m_b5 = pThis->m_b439;
        slot->m_b10 = pThis->m_u20;
        slot->m_val04 = pThis->m_u7EC;
    }

    u32 cur = pThis->m_flags37C;
    u32 prev = pThis->m_prev380;
    if (cur == prev)
        return;

    u32 diff = cur ^ prev;
    if (diff & 0x10) {
        IBaseEnt* ent = (IBaseEnt*)((u8*)pThis - 0x18);
        if (pThis->m_flags37C & 0x10) {
            if (g_Global_142337CB0.m_nSize >= 0x100) {
                sub_1408DDB70("Too many custom smart ammo targets. The maximum is %d.\n", 0x100);
            } else {
                if (VecFind(&g_Global_142337CB0, ent) == -1)
                    VecAddToTail(&g_Global_142337CB0, ent);
            }
        } else {
            int idx = VecFind(&g_Global_142337CB0, ent);
            VecFastRemove(&g_Global_142337CB0, idx);
        }
    }

    if (diff & 0x400000) {
        IBaseEnt* ent = (IBaseEnt*)((u8*)pThis - 0x18);
        if (pThis->m_flags37C & 0x400000) {
            if (!ent->IsSmartAmmoIgnored())
                VecAddToTail(&g_Global_16570D6F0, ent);
        } else {
            int idx = VecFind(&g_Global_16570D6F0, ent);
            VecFastRemove2(&g_Global_16570D6F0, idx);
        }
    }

    pThis->m_prev380 = pThis->m_flags37C;
}
