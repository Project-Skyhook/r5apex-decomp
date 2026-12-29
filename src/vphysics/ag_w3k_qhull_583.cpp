// vphysics / qhull: qset.c element removal helper.
#include "tier0/platform.h"

namespace Qhull583W3K {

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

} // namespace Qhull583W3K

using namespace Qhull583W3K;

// @decomp va=0x140583ea0 size=76 status=cleaned symbol=qh_setdellast_w3k
extern "C" DECOMP_NOINLINE void* qh_setdellast_w3k(setT* set) {
    if (!set || !set->e[0].p) {
        return nullptr;
    }
    s32 maxsize = set->maxsize;
    s32 setsize = set->e[maxsize].i;
    void* lastelem;
    if (setsize) {
        lastelem = set->e[setsize - 2].p;
        set->e[setsize - 2].p = nullptr;
        set->e[maxsize].i--;
    } else {
        lastelem = set->e[maxsize - 1].p;
        set->e[maxsize - 1].p = nullptr;
        set->e[maxsize].i = maxsize;
    }
    return lastelem;
}
