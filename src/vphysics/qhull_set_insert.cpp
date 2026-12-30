#include <intrin.h>
#include "tier0/platform.h"

namespace QhullSet {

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
extern const char g_EmptyStr_141324120[];
extern void* g_qh_ferr_14d4116d0;
void __fastcall qh_setlarger_1405840d0(setT** setp);
void __cdecl qh_fprintf_err_14058a1c0(const char* fmt, ...);
void __fastcall qh_setprint_140584480(void* fp, const char* str, setT* set);
void __fastcall qh_errexit_140588280(s32 exitcode, void* facet, void* ridge);
}

// @decomp va=0x140583ab0 symbol=qh_setaddnth_140583AB0 status=cleaned name=qh_setaddnth subsys=physics
extern "C" DECOMP_NOINLINE void qh_setaddnth_140583AB0(setT** setp, s32 nth, void* newelem) {
    u64 address;
    _addcarry_u64(0, 0, reinterpret_cast<u64>(setp), &address);
    setp = reinterpret_cast<setT**>(address);

    s32* sizep;
    s32 newsize;
    if (!*setp || !(newsize = *(sizep = &(*setp)->e[(*setp)->maxsize].i))) {
        qh_setlarger_1405840d0(setp);
        sizep = &(*setp)->e[(*setp)->maxsize].i;
        newsize = *sizep;
    }
    s32 oldsize = newsize - 1;
    if (nth < 0 || nth > oldsize) {
        qh_fprintf_err_14058a1c0(
            "qhull internal error (qh_setaddnth): nth %d is out-of-bounds for set:\n", nth);
        qh_setprint_140584480(g_qh_ferr_14d4116d0, "", *setp);
        qh_errexit_140588280(5, nullptr, nullptr);
        newsize = *sizep;
    }
    *sizep = newsize + 1;
    setelem_t* oldp = &(*setp)->e[oldsize];
    setelem_t* newp = oldp + 1;
    s32 count = oldsize - nth + 1;
    while (count--) {
        newp->p = oldp->p;
        oldp--;
        newp--;
    }
    newp->p = newelem;
}

// @decomp va=0x140583ef0 symbol=qh_setdelnth status=cleaned name=sub_140583ef0 subsys=physics
extern "C" DECOMP_NOINLINE void* qh_setdelnth(setT* set, s32 nth)
{
    setelem_t* nthp = &set->e[nth];
    setelem_t* sizep = &set->e[set->maxsize];
    s32 oldsize = sizep->i;
    s32 newsize = oldsize - 1;
    sizep->i = newsize;
    if (!oldsize)
    {
        newsize = set->maxsize;
        sizep->i = newsize;
    }
    if (nth < 0 || nth >= newsize)
    {
        qh_fprintf_err_14058a1c0("qhull internal error (qh_setaddnth): nth %d is out-of-bounds for set:\n", nth);
        qh_setprint_140584480(g_qh_ferr_14d4116d0, g_EmptyStr_141324120, set);
        qh_errexit_140588280(5, nullptr, nullptr);
    }
    auto* last = &set->e[sizep->i - 1];
    void* elem = nthp->p;
    nthp->p = last->p;
    last->p = nullptr;
    return elem;
}

// @decomp va=0x140583f90 size=118 status=cleaned symbol=qh_setdelsorted
extern "C" DECOMP_NOINLINE void* qh_setdelsorted(setT* set, void* oldelem) {
    if (!set)
        return nullptr;

    setelem_t* elemp = &set->e[0];
    while (elemp->p != oldelem && elemp->p != nullptr) {
        elemp++;
    }
    if (elemp->p != nullptr) {
        setelem_t* nextp = elemp + 1;
        do {
            elemp->p = nextp->p;
            elemp++;
            nextp++;
        } while (elemp[-1].p != nullptr);
        s32* sizep = &set->e[set->maxsize].i;
        s32 size = *sizep;
        *sizep = size - 1;
        if (!size) {
            *sizep = set->maxsize;
        }
        return oldelem;
    }
    return nullptr;
}

// @decomp va=0x140583e30 size=101 status=cleaned symbol=qh_setdel
extern "C" DECOMP_NOINLINE void* qh_setdel(setT* set, void* oldelem) {
    if (!set)
        return nullptr;

    setelem_t* elemp = &set->e[0];
    while (elemp->p != oldelem && elemp->p != nullptr) {
        elemp++;
    }
    if (elemp->p != nullptr) {
        auto* sizep = &set->e[set->maxsize].i;
        s32 oldsize = *sizep;
        s32 newsize = oldsize - 1;
        *sizep = newsize;
        if (!oldsize) {
            newsize = set->maxsize;
            *sizep = newsize;
        }
        auto* last = &set->e[newsize - 1];
        elemp->p = last->p;
        last->p = nullptr;
        return oldelem;
    }
    return nullptr;
}
}
