// Client entity vcall batch 1a (Wave 8)
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client NetVar, RUI, entity, and pool helpers
// ---------------------------------------------------------------------------

struct VC1A_EntInfo
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    s32 m_pad0c;
    u8  pad_10[0x10];
};

struct VC1A_NvDesc
{
    u8  pad_00[0x0c];
    s32 m_nType;        // +0x0c
    s32 m_nOffset;      // +0x10
    u8  pad_14[0x24];
};
static_assert(sizeof(VC1A_NvDesc) == 0x38, "VC1A_NvDesc");

struct VC1A_NvVtbl
{
    u8   pad_00[0x748];
    bool (*GetBool)(void*, s32);        // +0x748
    u8   pad_750[0x18];
    u32* (*GetEntH)(void*, u32*, s32);  // +0x768
};

struct VC1A_NvEnt
{
    VC1A_NvVtbl* vtbl;
};

struct VC1A_Slot
{
    u16 m_nId;
    u16 m_nNext;
    u32 m_pad04;
    u8* m_pPtr;
    u64 m_pad10;
};
static_assert(sizeof(VC1A_Slot) == 0x18, "VC1A_Slot");

struct VC1A_Pool
{
    u8         pad_00[0x08];
    VC1A_Slot* m_pMem;   // +0x08
    u8         pad_10[0x12];
    u16        m_nCount; // +0x22
    u16        m_nFree;  // +0x24
};

struct VC1A_AllocVtbl
{
    u8   pad_00[0x28];
    void (*Free)(void*, void*); // +0x28
};

struct VC1A_Alloc
{
    VC1A_AllocVtbl* vtbl;
};

struct VC1A_RuiQuery
{
    void* p0;
    u64   p8;
};

struct VC1A_RuiSlot
{
    void* m_pRui;
    u8    pad_08[0x20];
};
static_assert(sizeof(VC1A_RuiSlot) == 0x28, "VC1A_RuiSlot");

struct VC1A_EntListObj
{
    void* vtbl;
    u8    pad_08[0x200000];
    u8*   m_pActiveHead; // +0x200008
    u8    pad_200010[0x18];
    u8    m_sub[0x80028];
    u64   m_nVal;        // +0x280050
};

struct VC1A_VecElem904
{
    u8  pad_00[0x20];
    u8* m_pEnt;
};
static_assert(sizeof(VC1A_VecElem904) == 0x28, "VC1A_VecElem904");

struct VC1A_Vec904
{
    VC1A_VecElem904* m_pData; // +0x00 (+0x10 in host)
    u8               pad_08[0x10];
    s32              m_nCount; // +0x18 (+0x28 in host)
};

struct VC1A_Host904
{
    u8          pad_00[0x08];
    u8*         m_pOwner; // +0x08
    VC1A_Vec904 m_vec;    // +0x10
};

struct VC1A_PairNode
{
    u8* m_pEnt;
    s32 m_nVal;
};

extern VC1A_EntInfo g_vc1aEntList[];
extern VC1A_NvDesc  g_vc1aNvDescs[];
extern VC1A_NvEnt*  g_pVc1aGlobalNv;
extern VC1A_Alloc*  g_pVc1aAlloc;
extern void*        g_vc1aRuiKeys[];
extern VC1A_RuiSlot g_vc1aRuiSlots[];
extern void* (*g_pfnVc1aFindVar)(VC1A_RuiQuery*, const char*, s32, u8);
extern void*        g_pVc1aEntListVtbl;
extern void*        g_pVc1aModUi;
extern void*        g_pVc1aInputCfg;
extern u8*          g_pVc1aMenuState;
extern u8*          g_pVc1aFileSys;
extern u8*          g_pVc1aMgr;
extern const char   g_szVc1aNotEnt[];
extern const char   g_szVc1aNotBool[];

extern "C" s32   VC1A_FindNetVar(const char* name, bool* outLocal);
extern "C" bool  VC1A_FindNetVarSimple(const char* name, s32* outIdx);
extern "C" void  VC1A_Warning(const char* fmt, ...);
extern "C" bool  VC1A_RuiValid(void* r);
extern "C" void  VC1A_RuiSetStr(void* slot, const char* s);
extern "C" VC1A_Alloc* VC1A_CreateAlloc(void);
extern "C" void  VC1A_UnlinkSlot(VC1A_Pool* p, u16 idx);
extern "C" void  VC1A_Call_93DAB0(void* p);
extern "C" s32   VC1A_Call_229970(s32 a, s32 b);
extern "C" void  VC1A_Call_4A7CF0(void* self, u16 key);
extern "C" void  VC1A_RemoveVecAt(VC1A_Vec904* v, s32 idx);
extern "C" void  VC1A_EntListRemove(VC1A_EntListObj* self, s64 idx);
extern "C" void  __declspec(dllimport) VC1A_FreeEntListSub(void* sub);
extern "C" void  VC1A_Call_869FC0(u8* self);
extern "C" void  VC1A_Call_898F30(u8* sub);
extern "C" void  VC1A_Call_5C8440(u8* self, u16 idx, s32 zero);
extern "C" void* VC1A_Call_A13FF0(u8* pEnt);
extern "C" const char* VC1A_Call_8E3230(void* a, const char* b);

static __forceinline u8* VC1A_Resolve(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    VC1A_EntInfo* e = &g_vc1aEntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}










// @decomp va=0x1407a1ff0 symbol=VC1A_7A1FF0 status=cleaned name=sub_1407a1ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1A_7A1FF0(VC1A_Pool* pPool, u16 idx)
{
    if (!g_pVc1aAlloc)
        g_pVc1aAlloc = VC1A_CreateAlloc();
    g_pVc1aAlloc->vtbl->Free(g_pVc1aAlloc, pPool->m_pMem[idx].m_pPtr);
    if (idx != 0xffffu)
    {
        VC1A_UnlinkSlot(pPool, idx);
        pPool->m_pMem[idx].m_nId = idx;
        pPool->m_pMem[idx].m_nNext = pPool->m_nFree;
        pPool->m_nCount -= 1;
        pPool->m_nFree = idx;
    }
}


// @decomp va=0x140904d00 symbol=VC1A_904D00 status=cleaned name=sub_140904d00 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1A_904D00(VC1A_Host904* self, u8* target)
{
    s32 count = self->m_vec.m_nCount;
    for (s32 i = 0; i < count; ++i)
    {
        if (self->m_vec.m_pData[i].m_pEnt == target)
        {
            if (i != -1)
            {
                if (self->m_pOwner)
                {
                    typedef void (__fastcall* Fn)(u8*);
                    (*(Fn*)(*(u8**)self->m_pOwner + 0x350))(self->m_pOwner);
                }
                self->m_vec.m_pData[i].m_pEnt = nullptr;
                VC1A_RemoveVecAt(&self->m_vec, i);
            }
            return;
        }
    }
}

