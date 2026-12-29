// vphysics / qhull: comparison and temporary-set stack helpers.
#include "tier0/platform.h"

namespace QHullW3J {

struct setelem_t {
    union {
        void* p;
        s32 i;
    };
};

struct setT {
    s32 maxsize;
    u32 pad04;
    setelem_t e[1];
};

extern "C" {
void __cdecl QHull_PrintFunc_14058A1C0_w3jqh(const char* fmt, ...);
void __fastcall qh_errexit_140588280_w3jqh(s32 exitcode, void* facet, void* ridge);
s32 __fastcall qh_setsize_1405845C0_w3jqh(setT* set);
void __fastcall qh_setfree_140584010_w3jqh(setT** setp);
void __fastcall qh_setfree_err_140584840_w3jqh(setT* set);
setT* __fastcall qh_settemppop_140584780_w3jqh();

extern setT* g_qh_TEMPset_w3jqh;
extern s32 g_qh_IStracing_w3jqh;
}

} // namespace QHullW3J

using namespace QHullW3J;

// @decomp va=0x1405b93f0 size=16 status=cleaned symbol=Phys_LessField80_w3j
extern "C" DECOMP_NOINLINE bool Phys_LessField80_w3j(u8* a, u8* b) {
    return *reinterpret_cast<s32*>(a + 0x80) < *reinterpret_cast<s32*>(b + 0x80);
}

// @decomp va=0x1405846e0 size=160 status=cleaned symbol=qh_settempfree_w3j
extern "C" DECOMP_NOINLINE void qh_settempfree_w3j(setT** setp) {
    if (!*setp) {
        return;
    }
    setT* top = qh_settemppop_140584780_w3jqh();
    if (top != *setp) {
        qh_setfree_err_140584840_w3jqh(top);
        s32 topsiz = qh_setsize_1405845C0_w3jqh(top);
        s32 depth = qh_setsize_1405845C0_w3jqh(g_qh_TEMPset_w3jqh);
        s32 setsiz = qh_setsize_1405845C0_w3jqh(*setp);
        QHull_PrintFunc_14058A1C0_w3jqh(
            "qhull internal error (qh_settempfree): set %p (size %d) was not last temporary allocated (depth %d, set %p, size %d)\n",
            *setp, setsiz, depth + 1, top, topsiz);
        qh_errexit_140588280_w3jqh(5, nullptr, nullptr);
    }
    qh_setfree_140584010_w3jqh(setp);
}

// @decomp va=0x140584780 size=179 status=cleaned symbol=qh_settemppop_w3j
extern "C" DECOMP_NOINLINE setT* qh_settemppop_w3j() {
    setT* set = g_qh_TEMPset_w3jqh;
    setT* popped;
    if (set && set->e[0].p) {
        s32 maxsize = set->maxsize;
        s32 siz = set->e[maxsize].i;
        if (siz) {
            popped = static_cast<setT*>(set->e[siz - 2].p);
            set->e[siz - 2].p = nullptr;
            --set->e[maxsize].i;
        } else {
            popped = static_cast<setT*>(set->e[maxsize - 1].p);
            set->e[maxsize - 1].p = nullptr;
            set->e[maxsize].i = maxsize;
        }
        if (popped) {
            goto ok;
        }
    } else {
        popped = nullptr;
    }
    QHull_PrintFunc_14058A1C0_w3jqh(
        "qhull internal error (qh_settemppop): pop from empty temporary stack\n");
    qh_errexit_140588280_w3jqh(5, nullptr, nullptr);
ok:
    if (g_qh_IStracing_w3jqh >= 5) {
        s32 siz = qh_setsize_1405845C0_w3jqh(popped);
        s32 depth = qh_setsize_1405845C0_w3jqh(g_qh_TEMPset_w3jqh);
        QHull_PrintFunc_14058A1C0_w3jqh(
            "qh_settemppop: depth %d temp set %p of %d elements\n", depth + 1, popped, siz);
    }
    return popped;
}
