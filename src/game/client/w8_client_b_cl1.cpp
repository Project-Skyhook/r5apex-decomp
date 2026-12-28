#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <string.h>

// ---------------------------------------------------------------------------
// Source Engine client entity helpers, linked lists, and table lookups
// ---------------------------------------------------------------------------

struct CL1_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern CL1_EntInfo g_CL1EntList[];

struct CL1_VecPtr
{
    void** m_pMemory;
    s64    m_nAlloc;
    s64    m_nGrow;
    int    m_Size;
};

struct CL1_LinkNode
{
    u8  pad_00[0x08];
    u16 m_Prev;
    u16 m_Next;
    u8  pad_0c[0x04];
};
static_assert(sizeof(CL1_LinkNode) == 0x10, "CL1_LinkNode");

struct CL1_GlobalList
{
    CL1_LinkNode* m_pMem;
    u8            pad_08[0x10];
    u16           m_Head;
    u16           m_Tail;
    u16           m_Count;
    u16           m_pad1e;
    u16           m_NumAllocated;
};

extern CL1_GlobalList g_CL1GlobalList;
extern CL1_VecPtr     g_CL1Vec_9AE;
extern CL1_VecPtr     g_CL1Vec_888;
extern CL1_VecPtr     g_CL1Vec_AF7;
extern float*         g_pCL1Globals;
extern u8*            g_CL1LinkPool_AF8;
extern u16            g_wCL1LinkHead_AF8;
extern u8*            g_pCL1NodeHead_782;
extern u8             g_CL1TypeMatch_786[];

extern void* g_pCL1Vtbl_9AE_0, *g_pCL1Vtbl_9AE_10, *g_pCL1Vtbl_9AE_18, *g_pCL1Vtbl_9AE_20, *g_pCL1Vtbl_9AE_28, *g_pCL1Vtbl_9AE_A00;
extern void* g_pCL1Vtbl_888_0, *g_pCL1Vtbl_888_10, *g_pCL1Vtbl_888_18, *g_pCL1Vtbl_888_20, *g_pCL1Vtbl_888_28;
extern "C" void CL1_DestroyBase_616890(u8* self);
extern "C" void CL1_Warning(const char* fmt, ...);
extern "C" void CL1_HashRelease_A(void* p);
extern "C" void CL1_HashRelease_B(void* p);
extern const char g_szCL1WarnA[], g_szCL1WarnB[], g_szCL1WarnC[];
extern const char g_szCL1Ret0[], g_szCL1Ret1[], g_szCL1Ret2[], g_szCL1Ret3[], g_szCL1Ret4[], g_szCL1Ret5[], g_szCL1Ret6[];

struct CL1_Hash32
{
    u64 m_key;
    u64 m_pad08;
    u8* m_pVal;
    u64 m_pad18;
};
extern CL1_Hash32 g_CL1Hash_867[];
extern int        g_nCL1Off_867;
extern void*      g_CL1Arr_867[];

struct CL1_Str42C { char name[0x42c]; };
struct CL1_Str124 { char name[0x124]; };
struct CL1_Str24  { char name[0x24]; };
struct CL1_StrPtr28 { const char* name; u8 pad[0x20]; };
struct CL1_StrPair { const char* key; void* val; };

extern int          g_nCL1Cnt_42C;
extern CL1_Str42C   g_CL1Arr_42C[];
extern int          g_nCL1Cnt_124;
extern CL1_Str124   g_CL1Arr_124[];
extern int          g_nCL1Cnt_24;
extern CL1_Str24    g_CL1Arr_24[];
extern int          g_nCL1Cnt_28;
extern CL1_StrPtr28 g_CL1Arr_28[];
extern CL1_StrPair  g_CL1Pairs_786[6];

extern float g_CL1DefVec[3];
extern u16   g_CL1SymArr[];

struct CL1_E57Node
{
    u8*          m_pKey;
    CL1_E57Node* m_pNext;
    CL1_E57Node* m_pLink;
    u64          m_pad18;
};
extern CL1_E57Node  g_CL1E57Table[];
extern CL1_E57Node* g_pCL1E57Last;

static __forceinline u8* CL1_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CL1_EntInfo* info = &g_CL1EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}

#define CL1_StrCmp strcmp

struct CL1_E58Desc;
struct CL1_E58Node { CL1_E58Desc* desc; CL1_E58Node* next; u64 pad10; u8 active; u8 flag; };
struct CL1_E58Field { u8 pad_00[0x14]; u16 offset; };

static __forceinline bool CL1_IsIdInSet(u16 id)
{
    if (id <= 0xd3)
    {
        if (id == 0xd3 || id == 0x7d)
            return true;
        if (id <= 0x8f)
            return false;
        if (id <= 0x91 || id == 0x92 || id == 0xcf)
            return true;
        return false;
    }
    if (id == 0x187)
        return true;
    if (id <= 0x196)
        return false;
    if (id <= 0x198 || id == 0x19c || id == 0x1a2)
        return true;
    return false;
}




struct CL1_E58Desc { u16 id; u16 kind; u32 val; };
struct CL1_Idx16 { u16 idx; };
struct CL1_PoolList { CL1_LinkNode* m_pMem; u8 pad[0x14]; u16 m_Head; u16 m_Tail; u16 m_Free; u16 m_NumAllocated; u16 m_Count; };
struct CL1_IntPair { int first; int second; };

// @decomp va=0x14089ae40 symbol=CL1_89AE40 status=cleaned name=sub_14089ae40 subsys=client_entities
static __forceinline int CL1_FindPtr(CL1_VecPtr* vec, void* elem)
{
    for (int i = 0; i < vec->m_Size; ++i)
    {
        if (vec->m_pMemory[i] == elem)
            return i;
    }
    return -1;
}

static __forceinline void CL1_FindAndFastRemove(CL1_VecPtr* vec, void* elem)
{
    int idx = CL1_FindPtr(vec, elem);
    if (idx != -1 && vec->m_Size > 0)
    {
        if (idx != vec->m_Size - 1)
            vec->m_pMemory[idx] = vec->m_pMemory[vec->m_Size - 1];
        --vec->m_Size;
    }
}

extern "C" DECOMP_NOINLINE void CL1_89AE40(u8* self)
{
    u8 bReg = self[0x520];
    *(void**)(self + 0x00) = &g_pCL1Vtbl_9AE_0;
    *(void**)(self + 0x10) = &g_pCL1Vtbl_9AE_10;
    *(void**)(self + 0x18) = &g_pCL1Vtbl_9AE_18;
    *(void**)(self + 0x20) = &g_pCL1Vtbl_9AE_20;
    *(void**)(self + 0x28) = &g_pCL1Vtbl_9AE_28;
    *(void**)(self + 0xa00) = &g_pCL1Vtbl_9AE_A00;
    if (bReg)
        CL1_FindAndFastRemove(&g_CL1Vec_9AE, self);
    CL1_DestroyBase_616890(self);
}



// @decomp va=0x140888d20 symbol=CL1_888D20 status=cleaned name=sub_140888d20 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL1_888D20(u8* self)
{
    *(void**)(self + 0x00) = &g_pCL1Vtbl_888_0;
    *(void**)(self + 0x10) = &g_pCL1Vtbl_888_10;
    *(void**)(self + 0x18) = &g_pCL1Vtbl_888_18;
    *(void**)(self + 0x20) = &g_pCL1Vtbl_888_20;
    *(void**)(self + 0x28) = &g_pCL1Vtbl_888_28;
    CL1_FindAndFastRemove(&g_CL1Vec_888, self);
    CL1_DestroyBase_616890(self);
}

struct CL1_Key16 { u32 a, b, c; float val; };

static __forceinline void CL1_Swap16(CL1_Idx16* a, CL1_Idx16* b)
{
    CL1_Idx16 t = *a;
    *a = *b;
    *b = t;
}




// @decomp va=0x140841f60 symbol=CL1_841F60 status=cleaned name=sub_140841f60 subsys=client_entities
struct CL1_RowDesc { u8 pad[0x0c]; int offset; };
struct CL1_Table41
{
    u32          pad00;
    int          count;
    CL1_RowDesc* rows;
    u8*          base;
    u8           pad18[8];
    int          stride;
};

extern "C" DECOMP_NOINLINE int CL1_841F60(CL1_Table41* tbl, int rowIdx, const char* name)
{
    u8* p = tbl->base + tbl->rows[rowIdx].offset;
    for (int i = 0; i < tbl->count; ++i)
    {
        if (CL1_StrCmp(*(const char**)p, name) == 0)
            return i;
        p += tbl->stride;
    }
    return -1;
}



// @decomp va=0x1408dfec0 symbol=CL1_8DFEC0 status=cleaned name=sub_1408dfec0 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL1_8DFEC0(const char* name)
{
    if (!name[0])
        return -1;
    for (int i = 0; i < g_nCL1Cnt_42C; ++i)
    {
        if (CL1_StrCmp(name, g_CL1Arr_42C[i].name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x1408dff40 symbol=CL1_8DFF40 status=cleaned name=sub_1408dff40 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL1_8DFF40(const char* name)
{
    if (!name[0])
        return -1;
    for (int i = 0; i < g_nCL1Cnt_124; ++i)
    {
        if (CL1_StrCmp(name, g_CL1Arr_124[i].name) == 0)
            return i;
    }
    return -1;
}

// @decomp va=0x1408dfe40 symbol=CL1_8DFE40 status=cleaned name=sub_1408dfe40 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL1_8DFE40(const char* name)
{
    if (!name[0])
        return -1;
    for (int i = 0; i < g_nCL1Cnt_24; ++i)
    {
        if (CL1_StrCmp(name, g_CL1Arr_24[i].name) == 0)
            return i;
    }
    return -1;
}







// @decomp va=0x14092d7b0 symbol=CL1_92D7B0 status=cleaned name=sub_14092d7b0 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* CL1_92D7B0(int idx)
{
    switch (idx)
    {
    case 0: return g_szCL1Ret0;
    case 1: return g_szCL1Ret1;
    case 2: return g_szCL1Ret2;
    case 3: return g_szCL1Ret3;
    case 4: return g_szCL1Ret4;
    case 5: return g_szCL1Ret5;
    case 6: return g_szCL1Ret6;
    case 7: return nullptr;
    }
    __assume(0);
}

// @decomp va=0x140782370 symbol=CL1_782370 status=cleaned name=sub_140782370 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL1_782370(u8* self)
{
    if (*(u8**)(self + 0x978) || *(u8**)(self + 0x980) || g_pCL1NodeHead_782 == self)
    {
        u8* prev = *(u8**)(self + 0x978);
        if (prev)
            *(u8**)(prev + 0x980) = *(u8**)(self + 0x980);
        u8* next = *(u8**)(self + 0x980);
        if (next)
            *(u8**)(next + 0x978) = *(u8**)(self + 0x978);
        if (g_pCL1NodeHead_782 == self)
            g_pCL1NodeHead_782 = *(u8**)(self + 0x978);
        *(u8**)(self + 0x978) = nullptr;
        *(u8**)(self + 0x980) = nullptr;
    }
}




// @decomp va=0x140786140 symbol=CL1_786140 status=cleaned name=sub_140786140 subsys=client_entities
extern "C" DECOMP_NOINLINE void* CL1_786140(const char* name)
{
    for (u32 i = 0; i < 6; ++i)
    {
        if (CL1_StrCmp(g_CL1Pairs_786[i].key, name) == 0)
            return g_CL1Pairs_786[i].val;
    }
    return nullptr;
}

static __forceinline bool CL1_PairLess(const CL1_IntPair& a, const CL1_IntPair& b)
{
    return (a.second == b.second) ? (a.first < b.first) : (a.second < b.second);
}
static __forceinline void CL1_PairSwap(CL1_IntPair* a, CL1_IntPair* b)
{
    CL1_IntPair t = *a;
    *a = *b;
    *b = t;
}





// @decomp va=0x14089be10 symbol=CL1_89BE10 status=cleaned name=sub_14089be10 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL1_89BE10(const char* name)
{
    for (int i = 0; i < g_nCL1Cnt_28; ++i)
    {
        if (CL1_StrCmp(g_CL1Arr_28[i].name, name) == 0)
            return i;
    }
    return -1;
}
