#include "tier0/platform.h"
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client clone families: entity factories, tree lookup, SQ refs
// ---------------------------------------------------------------------------

struct IMemAlloc_CFW8;
struct IMemAllocVtbl_CFW8
{
    u8    pad_00[0x08];
    void* (*Alloc)(IMemAlloc_CFW8* pThis, u64 nSize);
};
struct IMemAlloc_CFW8
{
    IMemAllocVtbl_CFW8* vtbl;
};

extern "C" IMemAlloc_CFW8* CreateGlobalMemAlloc();
static IMemAlloc_CFW8* g_pMemAlloc;

struct CEntFactoryVtblW8
{
    u8 pad_00[0x100];
    void (*InitAsClientEnt)(void* pThis, s32 entnum, s32 serialNum, bool bFlag);
};

struct CEntFactoryObjW8
{
    CEntFactoryVtblW8* vtbl0;   // +0x00
    u64                pad_08;  // +0x08
    void**             vtbl1;   // +0x10
    void**             vtbl2;   // +0x18
    void**             vtbl3;   // +0x20
    void**             vtbl4;   // +0x28
    u8                 pad_30[0x712];
    u16                m_hSlot; // +0x742
    u8                 pad_744[0x2fc];
};

struct TreeFindLinksW8
{
    s32 left;
    s32 right;
};

struct TreeFindInnerW8
{
    u8   pad_00[0x08];
    bool (*LessFunc)(const void* a, const void* b); // +0x08
    u8*  m_pMemory;                                 // +0x10 (stride 0x20, key at +0x10)
    u8   pad_18[0x10];
    s32  m_Root;                                    // +0x28
};

struct TreeFindSubW8
{
    u8               pad_00[0x28];
    TreeFindInnerW8* m_pTree; // +0x28
};

struct TreeFindOwnerW8
{
    u8             pad_00[0x448];
    TreeFindSubW8* m_pSub; // +0x448
};

struct SQVal16W8
{
    u64 m_pObj;
    u32 m_pad8;
    u16 m_wFlags;
    u16 m_wTag;
};

struct SQSharedCFW8
{
    u8    pad_00[0x4050];
    u8    m_FreeList[0x3d8];
    void* _lasterror; // +0x4428
    u8    pad_4430[0x08];
    s32   _hasError;  // +0x4438
};

struct SQVMCFW8
{
    u8            pad_00[0x60];
    SQSharedCFW8* _sharedstate; // +0x60
};

extern "C"
{
    extern void* g_EntVtbl_5FADA0_0[];
    extern void* g_EntVtbl_5FADA0_1[];
    extern void* g_EntVtbl_5FADA0_2[];
    extern void* g_EntVtbl_5FADA0_3[];
    extern void* g_EntVtbl_5FADA0_4[];

    extern void* g_EntVtbl_6D8DF0_0[];
    extern void* g_EntVtbl_6D8DF0_1[];
    extern void* g_EntVtbl_6D8DF0_2[];
    extern void* g_EntVtbl_6D8DF0_3[];
    extern void* g_EntVtbl_6D8DF0_4[];

    void BaseCtor_5FADA0(void* pEnt);
    void ReleaseHandle_5FADA0(u16 h);
    void BaseCtor_6D8DF0(void* pEnt);
    void ReleaseHandle_6D8DF0(u16 h);

    void TreeWarn_W8(const char* msg);
    void TreeWarnFmt_W8(const char* fmt, const char* arg);
    TreeFindLinksW8* TreeLinks_6EE2E0(void* pLinks, s32 idx);
    void TreeDispatch_6EE2E0(TreeFindOwnerW8* pOwner, s32 idx);
    void TreeDispatch_6EE400(TreeFindOwnerW8* pOwner, s32 idx);

    bool sqcf_get_69fbe0(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_69fbe0(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a0490(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a0490(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a58d0(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a58d0(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a7390(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a7390(void* pIn, SQVal16W8* pOut);
    bool sqcf_get_6a7460(SQVMCFW8* vm, void** ppOut);
    SQVal16W8* sqcf_eval_6a7460(void* pIn, SQVal16W8* pOut);

    void sqcf_pushval(SQVMCFW8* vm, SQVal16W8* pVal);
    void sqcf_release_obj(void* pList, void* pObj);
    void sqcf_free_mem(void* pObj, s32 sz);
    void sqcf_throw(void* pErr, SQVMCFW8* vm);
}

static __forceinline void* FactoryCreateEntW8(
    s32 entnum, s32 serialNum, u64 objSize,
    void (*baseCtor)(void*), void (*relHandle)(u16),
    void** v0, void** v1, void** v2, void** v3, void** v4)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    CEntFactoryObjW8* pEnt = static_cast<CEntFactoryObjW8*>(g_pMemAlloc->vtbl->Alloc(g_pMemAlloc, objSize));
    memset(pEnt, 0, objSize);
    if (pEnt)
    {
        baseCtor(pEnt);
        u16 h = pEnt->m_hSlot;
        pEnt->vtbl1 = v1;
        void*** pRend = &pEnt->vtbl2;
        *pRend = v2;
        pEnt->vtbl0 = reinterpret_cast<CEntFactoryVtblW8*>(v0);
        pEnt->vtbl3 = v3;
        pEnt->vtbl4 = v4;
        if (h != 0xffff && h != 0xfffd)
            relHandle(h);
        pEnt->m_hSlot = 0xfffd;
        pEnt->vtbl0->InitAsClientEnt(pEnt, entnum, serialNum, true);
        return pEnt ? pRend : nullptr;
    }
    return nullptr;
}

static __forceinline void TreeFindAndDispatchW8(
    TreeFindOwnerW8* pOwner, const char* pszName,
    void (*dispatch)(TreeFindOwnerW8*, s32))
{
    if (!pOwner)
    {
        TreeWarn_W8("NULL owner");
        return;
    }
    TreeFindSubW8* pSub = pOwner->m_pSub;
    if (!pSub)
    {
        TreeWarn_W8("NULL sub");
        return;
    }
    if (!pszName)
        return;

    TreeFindInnerW8* pTree = pSub->m_pTree;
    const char* key = pszName;
    s32 idx = pTree->m_Root;
    while (idx != -1)
    {
        const void* elem = pTree->m_pMemory + 0x10 + (static_cast<s64>(idx) << 5);
        if (pTree->LessFunc(&key, elem))
        {
            idx = TreeLinks_6EE2E0(&pTree->LessFunc, idx)->left;
        }
        else if (pTree->LessFunc(elem, &key))
        {
            idx = TreeLinks_6EE2E0(&pTree->LessFunc, idx)->right;
        }
        else
        {
            break;
        }
    }

    if (idx == -1)
    {
        TreeWarnFmt_W8("Missing key %s", pszName);
        return;
    }
    dispatch(pOwner, idx);
}

static __forceinline void PushReturnValCF(SQVMCFW8* vm, SQVal16W8 val)
{
    sqcf_pushval(vm, &val);
    if (val.m_wTag == 0x23)
    {
        u32* pRef = reinterpret_cast<u32*>(val.m_pObj);
        if (pRef && (val.m_wFlags & 2))
        {
            if (*pRef & 0x08000000u)
                sqcf_release_obj(vm->_sharedstate->m_FreeList, pRef);
            if (val.m_wFlags & 1)
                sqcf_free_mem(pRef, 8);
        }
    }
}

static __forceinline s32 SqRefEvalW8(
    SQVMCFW8* vm,
    bool (*getter)(SQVMCFW8*, void**),
    SQVal16W8* (*evalFn)(void*, SQVal16W8*))
{
    void* pObj;
    if (getter(vm, &pObj))
    {
        SQVal16W8 tmp;
        PushReturnValCF(vm, *evalFn(pObj, &tmp));
        if (vm->_sharedstate->_hasError == 0)
            return 1;
        sqcf_throw(vm->_sharedstate->_lasterror, vm);
    }
    return -1;
}

extern "C" {

// @decomp va=0x14069fbe0 symbol=SqRefEval_69FBE0 status=cleaned name=sub_14069fbe0 subsys=client_entities
s32 SqRefEval_69FBE0(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_69fbe0, sqcf_eval_69fbe0); }

// @decomp va=0x1406a0490 symbol=SqRefEval_6A0490 status=cleaned name=sub_1406a0490 subsys=client_entities
s32 SqRefEval_6A0490(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a0490, sqcf_eval_6a0490); }

// @decomp va=0x1406a58d0 symbol=SqRefEval_6A58D0 status=cleaned name=sub_1406a58d0 subsys=client_entities
s32 SqRefEval_6A58D0(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a58d0, sqcf_eval_6a58d0); }

// @decomp va=0x1406a7390 symbol=SqRefEval_6A7390 status=cleaned name=sub_1406a7390 subsys=client_entities
s32 SqRefEval_6A7390(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a7390, sqcf_eval_6a7390); }

// @decomp va=0x1406a7460 symbol=SqRefEval_6A7460 status=cleaned name=sub_1406a7460 subsys=client_entities
s32 SqRefEval_6A7460(SQVMCFW8* vm) { return SqRefEvalW8(vm, sqcf_get_6a7460, sqcf_eval_6a7460); }

} // extern "C"
