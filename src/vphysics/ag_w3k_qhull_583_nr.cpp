// vphysics / qhull: qh_setcompact (with noreturn qh_errexit).
#include "tier0/platform.h"

namespace Qhull583NrW3K {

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
extern void* g_qh_ferr_14d4116d0_w3k583n;
void __cdecl qh_fprintf_err_14058a1c0_w3k583n(const char* fmt, ...);
void __fastcall qh_setprint_140584480_w3k583n(void* fp, const char* str, setT* set);
__declspec(noreturn) void __fastcall qh_errexit_140588280_w3k583n(s32 exitcode, void* facet, void* ridge);
}

} // namespace Qhull583NrW3K

using namespace Qhull583NrW3K;

// @decomp va=0x140583d10 size=175 status=cleaned symbol=qh_setcompact_w3k
extern "C" DECOMP_NOINLINE void qh_setcompact_w3k(setT* set) {
    if (!set) {
        return;
    }
    setelem_t* start = &set->e[0];
    setelem_t* elemp = start;
    setelem_t* destp = start;
    s32 maxsize = set->maxsize;
    s32 raw = set->e[maxsize].i;
    setelem_t* endp = start + (raw ? raw - 1 : maxsize);
    while (true) {
        void* p = elemp->p;
        setelem_t* next = destp + 1;
        elemp++;
        destp->p = p;
        if (!p && elemp > endp) {
            break;
        }
        destp = p ? next : destp;
    }
    s32 newsize = static_cast<s32>(destp - start);
    if (newsize < 0 || newsize > set->maxsize) {
        qh_fprintf_err_14058a1c0_w3k583n(
            "qhull internal error (qh_settruncate): size %d out of bounds for set:\n", newsize);
        qh_setprint_140584480_w3k583n(g_qh_ferr_14d4116d0_w3k583n, "", set);
        qh_errexit_140588280_w3k583n(5, nullptr, nullptr);
    }
    set->e[set->maxsize].i = newsize + 1;
    set->e[newsize].p = nullptr;
}
