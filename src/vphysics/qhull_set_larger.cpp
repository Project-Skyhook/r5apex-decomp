#include "tier0/platform.h"
#include <string.h>

namespace
{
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
    setT* qh_setnew_1405841B0(s32 size);
    void qh_setfree_140584010(setT** setp);
    extern s32 g_qh_setlarger_cnt_14d411700;
    extern s32 g_qh_setlarger_tot_14d411704;
    extern setT* g_qh_TEMPset_14d4116c8;
}
}

// @decomp va=0x1405840d0 size=219 subsys=physics name=qh_setlarger status=cleaned symbol=qh_setlarger
extern "C" DECOMP_NOINLINE void qh_setlarger(setT** setp) {
    setT* set = *setp;
    if (set) {
        s32 maxsize = set->maxsize;
        s32 actual = set->e[maxsize].i;
        s32 size = actual ? actual - 1 : maxsize;
        g_qh_setlarger_cnt_14d411700++;
        g_qh_setlarger_tot_14d411704 += size + 1;
        setT* newset = qh_setnew_1405841B0(size * 2);
        s32 copycount = size + 1;
        memcpy(&newset->e[0], &set->e[0], static_cast<size_t>(copycount) * sizeof(setelem_t));
        newset->e[newset->maxsize].i = copycount;
        if (g_qh_TEMPset_14d4116c8) {
            setelem_t* tp = &g_qh_TEMPset_14d4116c8->e[0];
            void* p;
            while ((p = tp->p) != nullptr) {
                tp++;
                if (p == set) {
                    (tp - 1)->p = newset;
                }
            }
        }
        qh_setfree_140584010(setp);
        *setp = newset;
    } else {
        setT* newset = qh_setnew_1405841B0(3);
        *static_cast<setT* volatile*>(setp) = newset;
    }
}
