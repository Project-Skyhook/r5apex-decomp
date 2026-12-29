// Squirrel native script adapters, formatting bindings, object pool, and GC mark helpers.

#include "vscript/script_numeric.h"
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include <cstring>

// --- particles_hud_opt ---
namespace detail_particles_hud_opt
{
// script optional parameter binding wrappers

using namespace ScriptNumeric;

static FORCEINLINE int FinishW11(VM* vm, int count)
{
    auto* shared = vm->shared;
    if (!shared->hasError)
        return count;
    SQ_HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}

static FORCEINLINE int ApplyFloatW11(VM* vm, const Value* __restrict args, void (*apply)(Value*, float))
{
    Value first = args[1];
    const Value& index = args[2];
    float value = index.type == 0x05000004 ? index.number : float(index.integer);
    apply(first.type == 0x01000001 ? nullptr : &first, value);
    return FinishW11(vm, 0);
}

extern "C" void HudApply_140bb35f0(Value*, float);
extern "C" void HudApply_140bb33f0(Value*, float);
extern "C" void HudApply_140bb3920(Value*, const char*);

// @decomp va=0x140bc47b0 symbol=ScriptOptionalFloat_140bc47b0 status=cleaned name=sub_140bc47b0 subsys=particles
extern "C" DECOMP_NOINLINE int ScriptOptionalFloat_140bc47b0(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloatW11(vm, args, HudApply_140bb35f0);
}

// @decomp va=0x140bc4b40 symbol=ScriptOptionalFloat_140bc4b40 status=cleaned name=sub_140bc4b40 subsys=particles
extern "C" DECOMP_NOINLINE int ScriptOptionalFloat_140bc4b40(VM* vm)
{
    const Value* __restrict args = vm->args;
    return ApplyFloatW11(vm, args, HudApply_140bb33f0);
}

// @decomp va=0x140bc4840 symbol=ScriptOptionalString_140bc4840 status=cleaned name=sub_140bc4840 subsys=particles
extern "C" DECOMP_NOINLINE int ScriptOptionalString_140bc4840(VM* vm)
{
    const Value* args = vm->args;
    Value first = args[1];
    Value* target = first.type == 0x01000001 ? nullptr : &first;
    const char* text = static_cast<const volatile Value&>(args[2]).stringObject;
    HudApply_140bb3920(target, text + 0x40);
    return FinishW11(vm, 0);
}
} // namespace detail_particles_hud_opt

// --- sq_adapters_a ---
namespace detail_sq_adapters_a
{
// Squirrel native script adapter functions


struct SQRefObj_W11A
{
    void** vtable;
    u32    m_nRefCount;
    u32    _pad0c;
};

struct SQObj_W11A
{
    u32 m_nType;
    u32 m_nPad04;
    union
    {
        s32           m_nInt;
        f32           m_flVal;
        u64           m_uVal;
        SQRefObj_W11A* m_pRef;
        u8*           m_pStr;
    };
};

struct SQSharedState_W11A
{
    u8    pad00[0x4428];
    void* m_pErrorHandler;
    u8    pad4430[8];
    s32   m_bHasError;
};

struct SQVM_W11A
{
    u8                  pad00[0x58];
    SQObj_W11A*         m_pArgs;
    SQSharedState_W11A* m_pShared;
    u8                  pad68[0x10];
    u32                 m_nTop;
    u32                 pad7c;
    u8                  pad80[0x08];
    SQObj_W11A*         m_pStack;
};

static FORCEINLINE void AssignObj_W11A(SQObj_W11A& dst, const SQObj_W11A& src)
{
    if (src.m_nType & 0x08000000u)
        ++src.m_pRef->m_nRefCount;
    if (dst.m_nType & 0x08000000u)
    {
        SQRefObj_W11A* pOld = dst.m_pRef;
        dst = src;
        if (--pOld->m_nRefCount == 0)
            reinterpret_cast<void (*)(SQRefObj_W11A*)>(pOld->vtable[1])(pOld);
    }
    else
    {
        dst = src;
    }
}

static FORCEINLINE int PushObj_W11A(SQVM_W11A* vm, const SQObj_W11A& obj)
{
    u32 top = vm->m_nTop;
    vm->m_nTop = top + 1;
    AssignObj_W11A(vm->m_pStack[top], obj);
    auto* shared = vm->m_pShared;
    if (!shared->m_bHasError)
        return 1;
    extern void SQ_HandleError_141055B50(void*, SQVM_W11A*);
    SQ_HandleError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

extern "C" void SQ_HandleError_141055B50(void*, SQVM_W11A*);

static FORCEINLINE int Finish_W11A(SQVM_W11A* vm, int count)
{
    auto* shared = vm->m_pShared;
    if (!shared->m_bHasError)
        return count;
    SQ_HandleError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

struct IMatSystem_W11A
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual int  LookupA(u8 b, const char* pName, int len, void* pCtx); // +0x40
    virtual int  LookupB(const char* pName);                             // +0x48
};

struct EntArray_W11A
{
    u8    pad00[0x3c040];
    void* m_pEnts[1];
};

extern "C"
{
    extern IMatSystem_W11A* g_pMatSys_14d4ec378;
}

// @decomp va=0x140bc9620 symbol=Script_LookupMatB_140bc9620 status=cleaned name=sub_140bc9620 subsys=particles
extern "C" DECOMP_NOINLINE int Script_LookupMatB_140bc9620(SQVM_W11A* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->m_pArgs[1].m_pStr + 0x40);
    int val;
    if (!name || !*name || (val = g_pMatSys_14d4ec378->LookupB(name)) == 0xFFFF)
        val = 0;
    SQObj_W11A obj;
    obj.m_nType = 0x05000002;
    obj.m_nPad04 = 0;
    obj.m_uVal = 0;
    obj.m_nInt = val;
    return PushObj_W11A(vm, obj);
}

// @decomp va=0x140bc96e0 symbol=Script_LookupMatA_140bc96e0 status=cleaned name=sub_140bc96e0 subsys=particles
extern "C" DECOMP_NOINLINE int Script_LookupMatA_140bc96e0(SQVM_W11A* vm)
{
    const char* name = reinterpret_cast<const char*>(vm->m_pArgs[1].m_pStr + 0x40);
    SQObj_W11A obj;
    obj.m_nType = 0x05000002;
    obj.m_nPad04 = 0;
    obj.m_uVal = 0;
    obj.m_nInt = g_pMatSys_14d4ec378->LookupA(1, name, -1, nullptr);
    return PushObj_W11A(vm, obj);
}
} // namespace detail_sq_adapters_a

// --- sq_adapters_b ---
namespace detail_sq_adapters_b
{
// Squirrel native script adapter functions (batch B)


struct SQObj_W11B
{
    u32 m_nType;
    u32 m_nPad04;
    union
    {
        s32 m_nInt;
        f32 m_flVal;
        u64 m_uVal;
        u8* m_pStr;
    };
};

struct SQSharedState_W11B
{
    u8    pad00[0x4428];
    void* m_pErrorHandler;
    u8    pad4430[8];
    s32   m_bHasError;
};

struct SQVM_W11B
{
    u8                  pad00[0x58];
    SQObj_W11B*         m_pArgs;
    SQSharedState_W11B* m_pShared;
};

struct ISubsys_W11B
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void SetBool_80(bool b); // +0x80
};

struct ISubsysStr_W11B
{
    void** vtable;
    const char* Lookup_320(int idx, const char* key, bool flag)
    {
        using Fn = const char* (*)(void*, int, const char*, bool);
        return reinterpret_cast<Fn>(vtable[0x320 / 8])(this, idx, key, flag);
    }
};

extern "C"
{
    extern ISubsys_W11B*    g_pSubsys_14234a768;
    extern ISubsysStr_W11B* g_pSubsysStr_14d4ec388;
    void SQ_HandleError_141055B50(void*, SQVM_W11B*);
    void sq_pushstring_141061a50(SQVM_W11B* vm, const char* str, int len);
    void ApplyOptStr_140bb3660(SQObj_W11B* target, const void* vec);
}

static FORCEINLINE int Finish_W11B(SQVM_W11B* vm, int count)
{
    auto* shared = vm->m_pShared;
    if (!shared->m_bHasError)
        return count;
    SQ_HandleError_141055B50(shared->m_pErrorHandler, vm);
    return -1;
}

// @decomp va=0x140bc8600 symbol=Script_LookupPushStr_140bc8600 status=cleaned name=sub_140bc8600 subsys=particles
extern "C" DECOMP_NOINLINE int Script_LookupPushStr_140bc8600(SQVM_W11B* vm)
{
    const SQObj_W11B* __restrict args = vm->m_pArgs;
    const char* key = reinterpret_cast<const char*>(args[2].m_pStr + 0x40);
    s32 rawFlag = args[3].m_nInt;
    int idx = (args[1].m_nType == 0x05000002u) ? args[1].m_nInt : (int)args[1].m_flVal;
    const char* res = g_pSubsysStr_14d4ec388->Lookup_320(idx, key, rawFlag != 0);
    sq_pushstring_141061a50(vm, res ? res : "", -1);
    return Finish_W11B(vm, 1);
}
} // namespace detail_sq_adapters_b

// --- part1_sqarray ---
namespace detail_part1_sqarray
{
// Squirrel formatted print binding helper used by particle scripts.


struct SQSharedPrintState
{
    u8 _pad00[0x4388];
    void (__cdecl *m_pPrintFn)(struct SQVMPrintCtx* pVM, const char* pFmt, ...); // +0x4388
};

struct SQVMPrintCtx
{
    u8 _pad00[0x60];
    SQSharedPrintState* m_pSS; // +0x60
};

extern "C" s32 sqstd_format(void* pVM, s32 nArg, s32 nFlags, s32* pOutLen, const char** pOutStr);

// Formats Squirrel arguments with sqstd_format and forwards the resulting string to the VM print callback.
// @decomp va=0x140b1e4c0 symbol=SQBase_FormatPrint_140b1e4c0 status=cleaned name=SQBase_FormatPrint subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBase_FormatPrint_140b1e4c0(SQVMPrintCtx* pVM, s32 nLen)
{
    const char* pStr = nullptr;
    s32 nArg = nLen;
    nLen = 0;
    if (sqstd_format(pVM, nArg, 1, &nLen, &pStr) < 0)
        return -1;
    auto pPrint = pVM->m_pSS->m_pPrintFn;
    if (pPrint)
        pPrint(pVM, "%s", pStr);
    return 0;
}
} // namespace detail_part1_sqarray

// --- part2_sq_mark ---
namespace detail_part2_sq_mark
{
// Squirrel GC Mark methods


namespace SqMark_W13
{
struct SQCollectable;

struct SQChain
{
    u8 pad00[0x4288];
    SQCollectable* head;
};

struct SQCollectable
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Mark(SQCollectable** chain) = 0;

    u32 uiRef;            // +0x08
    u32 pad0c;
    u8 pad10[0x18];
    SQCollectable* next;  // +0x28
    SQCollectable* prev;  // +0x30
    SQChain* owner;       // +0x38
};

struct SQObject
{
    u32 type;
    u32 pad04;
    SQCollectable* ptr;
};
static_assert(sizeof(SQObject) == 16, "SQObject size");

extern "C" void MarkObject_140B333B0(SQObject* obj, SQCollectable** chain);

static FORCEINLINE void RemoveFromChain(SQCollectable** root, SQCollectable* self)
{
    if (self->prev)
        self->prev->next = self->next;
    else
        *root = self->next;

    if (self->next)
        self->next->prev = self->prev;

    self->next = nullptr;
    self->prev = nullptr;
}

static FORCEINLINE void MoveToChain(SQCollectable* self, SQCollectable** chain)
{
    RemoveFromChain(&self->owner->head, self);
    self->next = *chain;
    if (*chain)
        (*chain)->prev = self;
    *chain = self;
}

struct SQUserData : SQCollectable
{
    SQCollectable* delegate; // +0x40
};

struct SQArray : SQCollectable
{
    u8 pad40[0x08];
    SQObject* values;        // +0x48
    s32 size;                // +0x50
};

struct SQTableNode
{
    SQObject val;            // +0x00
    SQObject key;            // +0x10
    SQTableNode* next;       // +0x20
};
static_assert(sizeof(SQTableNode) == 0x28, "SQTableNode size");

struct SQTable : SQCollectable
{
    SQCollectable* delegate; // +0x40
    SQTableNode* nodes;      // +0x48
    s32 numOfNodes;          // +0x50
};

} // namespace SqMark_W13

using namespace SqMark_W13;

// @decomp va=0x140b2e530 symbol=SQUserData_Mark_140B2E530 status=cleaned name=SQUserData::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void SQUserData_Mark_140B2E530(SQUserData* self, SQCollectable** chain)
{
    if ((self->uiRef & 0x80000000) == 0)
    {
        self->uiRef |= 0x80000000;
        if (self->delegate)
            self->delegate->Mark(chain);
        MoveToChain(self, chain);
    }
}

// @decomp va=0x140b2de80 symbol=SQArray_Mark_140B2DE80 status=cleaned name=SQArray::Mark subsys=particles
extern "C" DECOMP_NOINLINE void SQArray_Mark_140B2DE80(SQArray* self, SQCollectable** chain)
{
    if ((self->uiRef & 0x80000000) == 0)
    {
        self->uiRef |= 0x80000000;
        s32 n = self->size;
        for (s32 i = 0; i < n; ++i)
            MarkObject_140B333B0(&self->values[static_cast<u32>(i)], chain);
        MoveToChain(self, chain);
    }
}

// @decomp va=0x140b2df50 symbol=SQTable_Mark_140B2DF50 status=cleaned name=SQTable::Mark subsys=particles
extern "C" DECOMP_NOINLINE void SQTable_Mark_140B2DF50(SQTable* self, SQCollectable** chain)
{
    if ((self->uiRef & 0x80000000) == 0)
    {
        self->uiRef |= 0x80000000;
        if (self->delegate)
            self->delegate->Mark(chain);
        s32 n = self->numOfNodes;
        for (s32 i = 0; i < n; ++i)
        {
            MarkObject_140B333B0(&self->nodes[i].key, chain);
            MarkObject_140B333B0(&self->nodes[i].val, chain);
        }
        MoveToChain(self, chain);
    }
}
} // namespace detail_part2_sq_mark

// --- part1_carries ---
namespace detail_part1_carries
{
// Squirrel formatted warning command binding used by particle scripts.


extern "C" s32 sqstd_format(void* pVM, s32 nArg, s32 nFlags, s32* pOutLen, const char** pOutStr);

// Formats Squirrel warning arguments via sqstd_format and returns 0 on success or -1 on error.
// @decomp va=0x140b1e530 symbol=SQVM_WarningCmd_140b1e530 status=cleaned name=SQVM_WarningCmd subsys=particles
extern "C" DECOMP_NOINLINE s32 SQVM_WarningCmd_140b1e530(void* pVM, s32 nLen)
{
    const char* pStr = nullptr;
    s32 nArg = nLen;
    nLen = 0;
    return sqstd_format(pVM, nArg, 1, &nLen, &pStr) >= 0 ? 0 : -1;
}
} // namespace detail_part1_carries

// --- part1_sq_pool ---
namespace detail_part1_sq_pool
{
// Squirrel object assignment, string-to-number conversion, and root table helper.


struct SQRefObj
{
    virtual void v0() = 0;
    virtual void Release() = 0; // +0x08
    u32 m_nRefCount;            // +0x08
};

struct SQObjVal
{
    union { u64 m_Tag; u32 m_Type; };
    union
    {
        s64 m_Raw;
        s32 m_Integer;
        f32 m_Float;
        SQRefObj* m_pRef;
    };
};

static FORCEINLINE void SQDecRef(SQRefObj* pObj)
{
    _addcarry_u32(0, pObj->m_nRefCount, 0xffffffffu, &pObj->m_nRefCount);
    if (!pObj->m_nRefCount)
        pObj->Release();
}

static FORCEINLINE void SQAssignSlot(SQObjVal* pDst, const SQObjVal& src)
{
    if (pDst->m_Type & 0x08000000)
    {
        SQRefObj* pOld = pDst->m_pRef;
        *pDst = src;
        SQDecRef(pOld);
    }
    else
    {
        *pDst = src;
    }
}

struct SQVMBase
{
    u8 _pad00[0x54];
    s32 m_nStackBase;        // +0x54
    SQObjVal* m_pArgs;       // +0x58
    u8* m_pSS;               // +0x60
    u8 _pad68[0x10];
    u32 m_nTop;              // +0x78
    u8 _pad7c[0x0c];
    SQObjVal* m_pStack;      // +0x88
};

extern "C" {
extern s32 sub_1410651e0(SQVMBase* pVM, const char* pMsg);
extern const char* sub_14119e548(const char* pStr, const char* pSet);
extern double sub_1411b2848(const char* pStr, char** pEnd);
extern s32 sub_1411ade3c(const char* pStr, char** pEnd, s32 nBase);
}

// Assigns an integer value to a Squirrel object slot, releasing the previous ref-counted object if any.
// @decomp va=0x140b1d230 symbol=SQObjectPtr_AssignInt_140b1d230 status=cleaned name=SQObjectPtr::AssignInt subsys=particles
extern "C" DECOMP_NOINLINE SQObjVal* SQObjectPtr_AssignInt_140b1d230(SQObjVal* pObj, s32 nVal)
{
    SQRefObj* pEmpty;
    memset(&pEmpty, 0, sizeof(pEmpty));
    u32 nPrev;
    _addcarry_u32(0, pObj->m_Type & 0x08000000, 0, &nPrev);
    pObj->m_Tag = 0x05000002;
    if (nPrev)
    {
        SQRefObj* pOld = pObj->m_pRef;
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
        SQDecRef(pOld);
    }
    else
    {
        pObj->m_pRef = pEmpty;
        pObj->m_Integer = nVal;
    }
    return pObj;
}

// Assigns a float value to a Squirrel object slot, releasing the previous ref-counted object if any.
// @decomp va=0x140b1d280 symbol=SQObjectPtr_AssignFloat_140b1d280 status=cleaned name=SQObjectPtr::AssignFloat subsys=particles
extern "C" DECOMP_NOINLINE SQObjVal* SQObjectPtr_AssignFloat_140b1d280(SQObjVal* pObj, f32 flVal)
{
    SQRefObj* pEmpty;
    memset(&pEmpty, 0, sizeof(pEmpty));
    u32 nPrev;
    _addcarry_u32(0, pObj->m_Type & 0x08000000, 0, &nPrev);
    pObj->m_Tag = 0x05000004;
    if (nPrev)
    {
        SQRefObj* pOld = pObj->m_pRef;
        pObj->m_pRef = pEmpty;
        pObj->m_Float = flVal;
        SQDecRef(pOld);
    }
    else
    {
        pObj->m_pRef = pEmpty;
        pObj->m_Float = flVal;
    }
    return pObj;
}

// Parses a string into either a Squirrel float (if it contains '.', 'e', or 'E') or base-10 integer.
// @decomp va=0x140b1db80 symbol=SQString_ToNumber_140b1db80 status=cleaned name=SQString::ToNumber subsys=particles
extern "C" DECOMP_NOINLINE bool SQString_ToNumber_140b1db80(const char* pStr, SQObjVal* pOut)
{
    char* pEnd;
    if (sub_14119e548(pStr, "."))
    {
        f32 flVal = static_cast<f32>(sub_1411b2848(pStr, &pEnd));
        if (pStr == pEnd)
            return false;
        SQObjectPtr_AssignFloat_140b1d280(pOut, flVal);
        return true;
    }
    s32 nVal = sub_1411ade3c(pStr, &pEnd, 10);
    if (pStr == pEnd)
        return false;
    SQObjectPtr_AssignInt_140b1d230(pOut, nVal);
    return true;
}

// Sets the Squirrel VM root table from the stack top (type-checking for table) and pushes the first argument.
// @decomp va=0x140b1de20 symbol=SQBase_SetRootTable_140b1de20 status=cleaned name=SQBase_SetRootTable subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBase_SetRootTable_140b1de20(SQVMBase* pVM)
{
    SQObjVal* pArgs = pVM->m_pArgs;
    SQObjVal topVal = pVM->m_pStack[pVM->m_nTop - 1];
    if (topVal.m_Type == 0x0a000020)
    {
        u8* pSS = pVM->m_pSS;
        topVal.m_pRef->m_nRefCount++;
        SQAssignSlot(reinterpret_cast<SQObjVal*>(pSS + 0x40e8), topVal);

        u32 nNewTop = pVM->m_nTop - 1;
        pVM->m_nTop = nNewTop;
        SQObjVal* pPop = &pVM->m_pStack[nNewTop];
        SQRefObj* pEmpty;
        memset(&pEmpty, 0, sizeof(pEmpty));
        u32 nPrev;
        _addcarry_u32(0, pPop->m_Type & 0x08000000, 0, &nPrev);
        pPop->m_Tag = 0x01000001;
        if (nPrev)
        {
            SQRefObj* pOld = pPop->m_pRef;
            pPop->m_pRef = pEmpty;
            SQDecRef(pOld);
        }
        else
        {
            pPop->m_pRef = pEmpty;
        }
    }
    else
    {
        if (sub_1410651e0(pVM, "invalid type, expected table") < 0)
            return -1;
    }

    u32 nTop = pVM->m_nTop++;
    SQObjVal* pSlot = &pVM->m_pStack[nTop];
    if (pArgs[1].m_Type & 0x08000000)
        pArgs[1].m_pRef->m_nRefCount++;
    SQAssignSlot(pSlot, pArgs[1]);
    return 1;
}
} // namespace detail_part1_sq_pool

