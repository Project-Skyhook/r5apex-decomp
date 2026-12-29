// Client player, sprite, trace filter, particle query, and kinematics helpers (float_control precise).
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <math.h>
#include <intrin.h>
#include <string.h>
#include <immintrin.h>
#include <xmmintrin.h>

// ===========================================================================
// Client entity 0-call pure leaf functions batch A (Wave 8)

// ---------------------------------------------------------------------------
// Source Engine client view offset, kinematics, box, plane & weapon spread
// ---------------------------------------------------------------------------

struct C0A_Vec3 { float x, y, z; };
struct C0A_VecBase { float x, y, z; };

extern u32 g_nC0A_OffViewBase;
extern u32 g_nC0A_OffDuckView;
extern u32 g_nC0A_OffStandView;
extern C0A_Vec3 g_C0A_DefaultOffset;

extern u32 g_nC0A_808_A, g_nC0A_808_B, g_nC0A_808_C, g_nC0A_808_D;
extern u32 g_nC0A_808_E, g_nC0A_808_F, g_nC0A_808_G, g_nC0A_808_H;



struct C0A_OffEntry { float x, y, z, lo, hi; float pad[3]; };


// @decomp va=0x1408b6dc0 symbol=C0A_8B6DC0 status=cleaned name=sub_1408b6dc0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C0A_8B6DC0(
    const float* o1, const float* mn1, const float* mx1,
    const float* o2, const float* mn2, const float* mx2,
    float tol)
{
    float aMinX = o1[0] + mn1[0];
    float aMinY = o1[1] + mn1[1];
    float aMinZ = o1[2] + mn1[2];
    float aMaxX = o1[0] + mx1[0];
    float aMaxY = o1[1] + mx1[1];
    float aMaxZ = o1[2] + mx1[2];

    float bMinX = o2[0] + mn2[0];
    float bMinY = o2[1] + mn2[1];
    float bMinZ = o2[2] + mn2[2];
    float bMaxX = o2[0] + mx2[0];
    float bMaxY = o2[1] + mx2[1];
    float bMaxZ = o2[2] + mx2[2];

    if (tol > 0.0f)
    {
        aMinX -= tol; aMinY -= tol; aMinZ -= tol;
        aMaxX += tol; aMaxY += tol; aMaxZ += tol;
    }

    if (aMinX > bMaxX || bMinX > aMaxX) return false;
    if (aMinY > bMaxY || bMinY > aMaxY) return false;
    if (aMinZ > bMaxZ || bMinZ > aMaxZ) return false;
    return true;
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity 1-call helpers (Wave 8 batch c01b)

// ---------------------------------------------------------------------------
// Source Engine client job submit, struct copy, trace, bitset & debug helpers
// ---------------------------------------------------------------------------

struct C01B_ConVar
{
    u8  pad_00[0x6c];
    s32 m_nValue;
};

#pragma pack(push, 4)
struct C01B_Job
{
    u64   p0;
    u64   p8;
    u8    bIdx;
    u8    bType;
    u16   pad12;
    u64   q14;
    u32   z1c;
    u64   info;
    u64   z28;
    u64   q30;
    u32   val38;
    u32   z3c;
};
#pragma pack(pop)
static_assert(sizeof(C01B_Job) == 0x40, "C01B_Job");

struct C01B_Out
{
    float f0;
    float f4;
    u32   u8;
    u32   uc;
    u32   u10;
    u32   u14;
    u32   u18;
    float f1c;
    float f20;
    u32   pad24;
    u64   q28;
    u64   q30;
    u64   q38;
    u64   q40;
    u64   q48;
    u64   q50;
};

extern C01B_ConVar* g_pC01B_Cvar912;
extern u8           g_bC01B_Flag912;
extern u32          g_nC01B_Mode912;
extern u8           g_C01B_ZeroArr[];
extern u8           g_bC01B_JobIdx;
extern u8           g_C01B_JobInfoBase[];
extern C01B_Job     g_C01B_Jobs[];
extern u64          g_qC01B_DoneA;
extern u32          g_nC01B_DoneB;
extern u32          g_nC01B_LastJob;

extern u32 g_nC01B_O8, g_nC01B_Oc, g_nC01B_O10, g_nC01B_O14, g_nC01B_O18;
extern u32 g_nC01B_O28, g_nC01B_O30, g_nC01B_O38, g_nC01B_O40, g_nC01B_O48, g_nC01B_O50;

extern void* g_pC01B_TraceFilterVtbl;
extern void* g_pC01B_EngineTrace;
extern u64*  g_pC01B_Bits;
extern u8*   g_pC01B_BitOut;
extern void* g_pC01B_DebugOverlay;

extern "C" s32  C01B_AllocJob(void);
extern "C" u8*  C01B_GetData80B(void* ctx);
extern "C" bool C01B_CheckBit(s32 tlsVal, u32 idx, u32 mask);
extern "C" s32  C01B_GetItemType(s32 id);





// @decomp va=0x1408cec30 symbol=C01B_8CEC30 status=cleaned name=sub_1408cec30 subsys=client_entities
extern "C" DECOMP_NOINLINE void C01B_8CEC30(float a, float b, const char* text, const float* color)
{
    s32 r = (1.0f >= color[0]) ? (s32)((double)color[0] * 255.0) : (s32)color[0];
    s32 g = (1.0f >= color[1]) ? (s32)((double)color[1] * 255.0) : (s32)color[1];
    s32 bl = (1.0f >= color[2]) ? (s32)((double)color[2] * 255.0) : (s32)color[2];
    if (!g_pC01B_DebugOverlay)
        return;
    typedef void (__fastcall* Fn)(void*, float, float, float, s32, s32, s32, s32, const char*, s32);
    (*(Fn*)(*(u8**)g_pC01B_DebugOverlay + 0x58))(g_pC01B_DebugOverlay, a, b, 0.02046f, r, g, bl, 0xff, text, 0);
}

// ===========================================================================
#pragma float_control(precise, on)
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

#undef CL1_StrCmp

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client entity helpers, linked lists, and virtual methods
// ---------------------------------------------------------------------------

struct CL2_VObj { void* vtbl; };

struct CL2_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern CL2_EntInfo g_CL2EntList[];

struct CL2_VecPtr
{
    void** m_pMemory;
    s64    m_nAlloc;
    s64    m_nGrow;
    int    m_Size;
};

struct CL2_Vec3 { float x, y, z; };

extern u8*        g_pCL2Head_8E8;
extern u8*        g_pCL2Head_8E9;
extern u8         g_CL2ClassTable[];
extern u32        g_CL2SlotIds[];
extern u64        g_CL2SlotStates[];
extern CL2_VecPtr g_CL2Vec_8CC;
extern CL2_VecPtr g_CL2Vec_788;
extern CL2_VecPtr g_CL2Vec_CBF;
extern u8*        g_pCL2ConVar_822;
extern float*     g_pCL2Globals;
extern u32        g_uCL2LocalHandle;
extern u16        g_wCL2LocalSerial;
extern u8         g_CL2NetTable[];
extern CL2_VObj*  g_pCL2NetTarget;
extern u8*        g_pCL2ConVar_869;
extern const char g_szCL2WarnA[];
extern const char g_szCL2WarnB[];
extern float      g_flCL2Default_868;
extern u8*        g_pCL2Table_88E;
extern u8*        g_pCL2Table_8AD;
extern void*      g_CL2Callbacks[];
extern CL2_VObj*  g_pCL2ParticleMgr;
extern const char g_szCL2Name_3FE[];
extern const char g_szCL2Case0[], g_szCL2Case1[], g_szCL2Case2[];

extern "C" void CL2_Msg_1057610(void* pObj, const char* fmt, ...);
extern "C" void CL2_Warning(const char* fmt, ...);
extern "C" void CL2_Call_9A8250(int idx);
extern "C" void CL2_Call_945050(u8* self, int key);

static __forceinline u8* CL2_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CL2_EntInfo* info = &g_CL2EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}


struct CL2_NetRange { u16 start; u16 count; };

// @decomp va=0x14088e8e0 symbol=CL2_88E8E0 status=cleaned name=sub_14088e8e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL2_88E8E0(u8* self)
{
    self[0x140c] = 0;
    u8* prev = *(u8**)(self + 0x1410);
    if (prev)
        *(u8**)(prev + 0x1418) = *(u8**)(self + 0x1418);
    u8* next = *(u8**)(self + 0x1418);
    if (next)
        *(u8**)(next + 0x1410) = *(u8**)(self + 0x1410);
    if (self == g_pCL2Head_8E8)
        g_pCL2Head_8E8 = *(u8**)(self + 0x1418);
    *(u8**)(self + 0x1418) = nullptr;
    *(u8**)(self + 0x1410) = nullptr;
}

// @decomp va=0x14088e950 symbol=CL2_88E950 status=cleaned name=sub_14088e950 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL2_88E950(u8* self)
{
    self[0x1420] = 0;
    u8* prev = *(u8**)(self + 0x1428);
    if (prev)
        *(u8**)(prev + 0x1430) = *(u8**)(self + 0x1430);
    u8* next = *(u8**)(self + 0x1430);
    if (next)
        *(u8**)(next + 0x1428) = *(u8**)(self + 0x1428);
    if (self == g_pCL2Head_8E9)
        g_pCL2Head_8E9 = *(u8**)(self + 0x1430);
    *(u8**)(self + 0x1430) = nullptr;
    *(u8**)(self + 0x1428) = nullptr;
}







// @decomp va=0x1408d53c0 symbol=CL2_8D53C0 status=cleaned name=sub_1408d53c0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL2_8D53C0(const float* mins1, const float* maxs1, const float* mins2, const float* maxs2)
{
    if (mins1[0] > maxs2[0] || mins2[0] > maxs1[0]) return false;
    if (mins1[1] > maxs2[1] || mins2[1] > maxs1[1]) return false;
    if (mins1[2] > maxs2[2] || mins2[2] > maxs1[2]) return false;
    return true;
}












// @decomp va=0x140869f40 symbol=CL2_869F40 status=cleaned name=sub_140869f40 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL2_869F40(u8* self, u8* pEnt)
{
    if (!pEnt)
    {
        CL2_Msg_1057610(g_pCL2ConVar_869, g_szCL2WarnA);
        return;
    }
    typedef u8* (__fastcall* Fn)(u8*);
    u8* pSub = (*(Fn*)(*(u8**)pEnt + 0x110))(pEnt);
    if (!pSub)
    {
        CL2_Warning(g_szCL2WarnB);
        return;
    }
    *(u32*)(self + 0x2860) = *(u32*)(pSub + 0x08);
    *(float*)(self + 0x2864) = 0.3f;
    *(float*)(self + 0x2868) = 0.3f;
    self[0x286c] = 0;
}








// @decomp va=0x140932b70 symbol=PlayerListItem_vfunc110 status=cleaned name=PlayerListItem::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void PlayerListItem_vfunc110(u8* self, int key)
{
    if (self[0x6c9])
        return;
    if (key == 0x6d)
    {
        u8* pEnt = CL2_ResolveHandle(*(u32*)(self + 0x6c4));
        if (!pEnt)
            return;
        typedef u8* (__fastcall* ToPlayerFn)(u8*);
        u8* pPlayer = (*(ToPlayerFn*)(*(u8**)pEnt + 0x550))(pEnt);
        if (!pPlayer)
            return;
        CL2_Call_9A8250(*(int*)(pPlayer + 0x38) - 1);
        return;
    }
    CL2_Call_945050(self, key);
}


// @decomp va=0x1408adf80 symbol=CL2_8ADF80 status=cleaned name=sub_1408adf80 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL2_8ADF80(u8* self, u8* other, u32 unused, int group)
{
    if (!self)
        return true;
    typedef bool (__fastcall* Fn)(u8*, u8*, int, u32);
    if (!(*(Fn*)(*(u8**)self + 0x668))(self, other, group, unused))
        return false;
    u32 mask = *(u32*)(g_pCL2Table_8AD + (s64)group * 4 + 0x40);
    return (mask & (1u << *(int*)(self + 0x4d8))) != 0;
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client entity accessors, vgui helpers, and hash lookups
// ---------------------------------------------------------------------------

struct CL4_VObj { void* vtbl; };

struct CL4_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern CL4_EntInfo g_CL4EntList[];

extern float*     g_pCL4Globals;
extern CL4_VObj*  g_pCL4Sound;
extern const char g_szCL4WarnEmpty[];
extern const char g_szCL4WarnMissing[];
extern u8*        g_pCL4Arr_8D4;
extern CL4_VObj*  g_pCL4Target_8CE;
extern CL4_VObj*  g_pCL4Mgr_92C;
extern u8*        g_pCL4Flyout;
extern u8*        g_pCL4ConVar_789;
extern CL4_VObj*  g_pCL4Engine_789;
extern const char g_szCL4Cmd_789[];
extern CL4_VObj*  g_pCL4StrMgr;
extern int        g_nCL4Off_866;
extern CL4_VObj   g_CL4MsgPool;
extern const char g_szCL4MsgName[];

extern "C" void CL4_Warning(const char* fmt, ...);
extern "C" void CL4_Call_84C570(void* p);
extern "C" void CL4_Call_93BD40(u8* pFlyout, void* ctx);
extern "C" void __declspec(dllimport) InitializeCriticalSection(void* lpCS);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lpCS);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lpCS);

static __forceinline u8* CL4_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CL4_EntInfo* info = &g_CL4EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}

struct CL4_Slab;
struct CL4_SlabMgr
{
    CL4_VObj* pool;
    u32       pad08;
    u32       cursor;
    CL4_Slab* cur;
};




struct CL4_Slab { CL4_Slab* next; u32 endOff; };
struct CL4_Bucket { u8* m_pMemory; u8 pad[0x10]; int m_Size; int m_pad; };

// @decomp va=0x140869de0 symbol=CL4_869DE0 status=cleaned name=sub_140869de0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL4_869DE0(u8* self)
{
    u8* ent = CL4_ResolveHandle(*(u32*)(self + 0x2998));
    if (!ent)
        return false;
    typedef bool (__fastcall* BoolFn)(u8*);
    if (!(*(BoolFn*)(*(u8**)ent + 0x4e0))(ent))
        return false;
    return *(int*)(ent + 0xa0c) == 2;
}

// @decomp va=0x1408b26f0 symbol=CL4_8B26F0 status=cleaned name=sub_1408b26f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_8B26F0(const char* name)
{
    if (!name || !name[0])
    {
        CL4_Warning(g_szCL4WarnEmpty);
        return;
    }
    typedef int (__fastcall* PrecacheFn)(CL4_VObj*, const char*);
    if (!(*(PrecacheFn*)((u8*)g_pCL4Sound->vtbl + 0x10))(g_pCL4Sound, name))
        CL4_Warning(g_szCL4WarnMissing, name);
}

// @decomp va=0x140930490 symbol=GridButtonListPanel_vfunc113 status=cleaned name=GridButtonListPanel::vfunc_113 subsys=client_entities
extern "C" DECOMP_NOINLINE void GridButtonListPanel_vfunc113(u8* self, int delta)
{
    u8* pBar = *(u8**)(self + 0x300);
    typedef int (__fastcall* GetValFn)(u8*);
    int val = (*(GetValFn*)(*(u8**)pBar + 0x780))(pBar);
    int step = (*(int*)(self + 0x328) + *(int*)(self + 0x318)) * delta;
    typedef void (__fastcall* SetValFn)(u8*, int);
    u8* pBar2 = *(u8**)(self + 0x300);
    (*(SetValFn*)(*(u8**)pBar2 + 0x778))(pBar2, val - step);
}



// @decomp va=0x1408ced60 symbol=CL4_8CED60 status=cleaned name=sub_1408ced60 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_8CED60(void* a, void* b, int c, int d, int e, u8 f, float g)
{
    if (!g_pCL4Target_8CE)
        return;
    typedef void (__fastcall* Fn)(CL4_VObj*, void*, void*, int, int, int, u8, float);
    (*(Fn*)((u8*)g_pCL4Target_8CE->vtbl + 0x28))(g_pCL4Target_8CE, a, b, c, d, e, f, g);
}


// @decomp va=0x14092cbf0 symbol=CL4_92CBF0 status=cleaned name=sub_14092cbf0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_92CBF0(u8* self)
{
    u16 h = *(u16*)(self + 0x2dc);
    if (h != 0xFFFF)
    {
        *(u16*)(self + 0x2dc) = 0xFFFF;
        typedef void (__fastcall* Fn)(CL4_VObj*, u16);
        (*(Fn*)((u8*)g_pCL4Mgr_92C->vtbl + 0x48))(g_pCL4Mgr_92C, h);
    }
    self[0x2fc] = 0;
}

// @decomp va=0x14093dab0 symbol=CL4_93DAB0 status=cleaned name=sub_14093dab0 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL4_93DAB0(u8* ctx)
{
    u8* pFly = g_pCL4Flyout;
    if (!pFly)
        return;
    typedef bool (__fastcall* BoolFn)(u8*);
    if (!(*(BoolFn*)(*(u8**)pFly + 0x138))(pFly))
        return;
    u8* pOld = g_pCL4Flyout;
    g_pCL4Flyout = nullptr;
    CL4_Call_93BD40(pOld, ctx);
}


// @decomp va=0x14087a230 symbol=CL4_87A230 status=cleaned name=sub_14087a230 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87A230(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x520))(self) && (u32)idx <= 0xc)
        return *(float*)(self + (s64)idx * 4 + 0xb0c);
    return 0.0f;
}

// @decomp va=0x14087a300 symbol=CL4_87A300 status=cleaned name=sub_14087a300 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87A300(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x520))(self) && (u32)idx <= 0xc)
        return *(float*)(self + (s64)idx * 4 + 0xb74);
    return 0.0f;
}

// @decomp va=0x14087f7e0 symbol=CL4_87F7E0 status=cleaned name=sub_14087f7e0 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87F7E0(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x518))(self) && (u32)idx <= 7)
        return *(float*)(self + (s64)idx * 4 + 0xac8);
    return 0.0f;
}

// @decomp va=0x14087f960 symbol=CL4_87F960 status=cleaned name=sub_14087f960 subsys=client_entities
extern "C" DECOMP_NOINLINE float CL4_87F960(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x518))(self) && (u32)idx <= 7)
        return *(float*)(self + (s64)idx * 4 + 0xa88);
    return 0.0f;
}


// @decomp va=0x14087a2b0 symbol=CL4_87A2B0 status=cleaned name=sub_14087a2b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL4_87A2B0(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x520))(self) && (u32)idx <= 0xc)
        return *(int*)(self + (s64)idx * 4 + 0xb40);
    return 0;
}

// @decomp va=0x14087f8b0 symbol=CL4_87F8B0 status=cleaned name=sub_14087f8b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int CL4_87F8B0(u8* self, int idx)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    if ((*(BoolFn*)(*(u8**)self + 0x518))(self) && (u32)idx <= 7)
        return *(int*)(self + (s64)idx * 4 + 0xaa8);
    return 0;
}

// @decomp va=0x1408acc20 symbol=CL4_8ACC20 status=cleaned name=sub_1408acc20 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* CL4_8ACC20(u8* self)
{
    u8* base = self + 0x10040;
    u8* it = base + 0x224;
    for (int i = 0; i < 0x2000; ++i)
    {
        InitializeCriticalSection(it - 0x1e4);
        *(u64*)(it + 0) = 0xFFFFFFFFFFFFFFFFull;
        *(u64*)(it + 8) = 0xFFFFFFFFFFFFFFFFull;
        it += 0x240;
    }
    InitializeCriticalSection(self + 0x490060);
    *(u32*)(self + 0x490044) = 0x1fff;
    *(u32*)(self + 0x490040) = 0;
    *(u32*)(self + 0x490058) = 0;
    *(u32*)(self + 0x490048) = 0x240;
    *(u32*)(self + 0x49004c) = 0x2000;
    *(u8**)(self + 0x490050) = base;
    for (u32 i = 0; i < 0x1fff; ++i)
    {
        *(u32*)base = i + 1;
        base += 0x240;
    }
    *(u32*)base = 0x2000;
    return self;
}



struct CL4_HashTable
{
    CL4_Bucket* m_Buckets;
    s64         m_nAlloc;
    s64         m_nGrow;
    u32         m_nBucketCount;
    u32         m_pad1c;
    bool (__fastcall* m_Compare)(const void*, const void*);
    u32  (__fastcall* m_Hash)(const void*);
    u8          m_bPowerOfTwo;
    u8          m_pad31[3];
    u32         m_nMask;
};

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client entity float helpers, bitstream reads, and slider sync
// ---------------------------------------------------------------------------

struct CL5_VObj { void* vtbl; };

struct CL5_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern CL5_EntInfo g_CL5EntList[];

struct CL5_VecPtr
{
    void** m_pMemory;
    s64    m_nAlloc;
    s64    m_nGrow;
    int    m_Size;
};

struct CL5_HandleSlot
{
    u64 m_pad00;
    u8* m_pEnt;
    u64 m_pad10[2];
};

extern u8*            g_pCL5ConVar_86D;
extern u8*            g_pCL5ConVar_86D_B;
extern int            g_nCL5Off_86D;
extern float*         g_pCL5Globals;
extern int            g_nCL5Off_91E;
extern u32            g_CL5BitMasks[33];
extern float          g_flCL5Last_A;
extern float          g_flCL5Last_B;
extern u64            g_uCL5Zero_A;
extern u64            g_uCL5Zero_B;
extern CL5_VObj*      g_pCL5Timer;
extern CL5_VecPtr     g_CL5Vec_787;
extern CL5_HandleSlot g_CL5HandleTable[];
extern CL5_VObj*      g_pCL5Cvar;
extern u8             g_CL5StaticCvar[0x40];
extern u8             g_bCL5StaticCvarFlag;

static __forceinline u8* CL5_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CL5_EntInfo* info = &g_CL5EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}

struct CL5_BitBuf { u32* m_pDataIn; u32* m_pDataEnd; u32 m_nCurVal; int m_nBitsLeft; u8 pad[0x10]; u8 m_bOverflow; };

// @decomp va=0x140869210 symbol=CL5_869210 status=cleaned name=sub_140869210 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL5_869210(u8* self)
{
    if (!self[0x3ae0])
    {
        u8* ent = CL5_ResolveHandle(*(u32*)(self + 0x3adc));
        if (!ent || ent[0x730])
            return false;
    }
    float lim = *(float*)(self + 0x3b1c);
    if (lim > 0.0f && *(float*)(self + 0x1d18) - *(float*)(self + 0x3b08) > lim)
        return false;
    if (self[0x2c7c] && *(float*)(self + 0x3b0c) > 0.0f && *(float*)(self + 0x1d18) > *(float*)(self + 0x3b0c))
        return false;
    return true;
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client C_Player virtual methods
// ---------------------------------------------------------------------------

struct CP_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct CP_GlobalVars
{
    u8 pad_00[0x20];
    float m_flCurTime;  // +0x20 (or tickfraction)
    float m_flPad24;
    float m_flTime;     // +0x28
};

struct CP_ConVar
{
    u8 pad_00[0x6c];
    int m_nInt;         // +0x6c
};

struct CP_Vec3
{
    float x, y, z;
};

struct CP_WeaponX
{
    u8 pad_00[0x1434];
    int m_nSlot;        // +0x1434
    u8 pad_1438[0x280];
    u8* m_pWeaponData;  // +0x16b8
    u8 pad_16c0[0x1146];
    u16 m_nFlags;       // +0x2806
};

struct CP_Player
{
    virtual void vfunc0() = 0;
    u8 pad_08[0x144];
    CP_Vec3 m_vecOrigin;      // +0x14c
    u8 pad_158[0x298];
    int m_iTeamNum;           // +0x3f0
    u8 pad_3f4[0x48];
    u32 m_hOwner;             // +0x43c
    u8 pad_440[0x18];
    u8 m_angBlock[0x80];      // +0x458
    int m_nFilterMode;        // +0x4d8
    u32 m_nFilterBits;        // +0x4dc
    u8 pad_4e0[0x250];
    u8 m_bStateFlag;          // +0x730
    u8 pad_731[0xcb];
    u8 m_bInterpFlag;         // +0x7fc
    u8 pad_7fd[0x1eb];
    u64 m_iGroupMask;         // +0x9e8
    u8 pad_9f0[0xa35];
    u8 m_bItemFlags[0x9f];    // +0x1425
    int m_nItemIds[0x36];     // +0x14c4
    float m_flItemVals[0x40]; // +0x159c
    u8 pad_169c[0xa0];
    int m_nModelIndices[16];  // +0x173c
    u8 pad_177c[0x14];
    float m_flStartTime;      // +0x1790
    float m_flEndTime;        // +0x1794
    u8 pad_1798[0x718];
    float m_flHalfHeight;     // +0x1eb0
    u8 pad_1eb4[0x238];
    CP_Vec3 m_vecVel;         // +0x20ec
    u8 pad_20f8[0x148];
    u8* m_pNetData;           // +0x2240
    u8 pad_2248[0x354];
    float m_flBoneWeights[16];// +0x259c
    u8 pad_25dc[0x26c];
    u32 m_hViewModel;         // +0x2848
    u8 pad_284c[0x704];
    void* m_pEffect;          // +0x2f50
    u8 pad_2f58[0x110];
    u8* m_pAnimStack;         // +0x3068
    u8 pad_3070[0xa22];
    u8 m_bLocalView;          // +0x3a92
    u8 pad_3a93[0x16d];
    u8 m_PendingHits[0x240];  // +0x3c00
    int m_nPendingHitCount;   // +0x3e40
    CP_Vec3 m_vecCachedEye;   // +0x3e44
};

struct CP_HitEntry
{
    float start[3];     // +0x00
    int pad_0c;         // +0x0c
    float end[3];       // +0x10
    int arg68;          // +0x1c
    int arg60_id;       // +0x20
    int r9_id;          // +0x24
}; // sizeof = 0x24 (9 dwords!)

struct CP_HitEntry36
{
    float start[3];     // +0x00
    int pad_0c;         // +0x0c
    float end[3];       // +0x10
    int arg68;          // +0x1c
    int arg60_id;       // +0x20
    // r9_id at +0x1ab*9*4 = 0x3c24? wait let's check: 0x1ab * 9 * 4 = 0x3c0c!
};

extern CP_CEntInfo g_CPEntList[];
extern CP_GlobalVars* g_pCPGlobalVars;
extern CP_ConVar* g_pCPConVar;
extern u32 g_CPNetOffset_TeamRule;
extern u32 g_CPNetOffset_State;
extern u8 g_bCPQueueHits;
extern u8 g_bCPQueueHitsEnabled;

extern "C" void CP_BaseGetPos(CP_Player* self, CP_Vec3* pOut);
extern "C" int CP_GetViewMode(CP_Player* self);
extern "C" bool CP_IsInSpecialView(CP_Player* self);
extern "C" void* CP_GetViewTarget(CP_Player* self);
extern "C" int C_BaseViewModel_vfunc19(void* pVM);
extern "C" CP_WeaponX* C_BaseCombatCharacter_GetActiveWeapon(CP_Player* self);
extern "C" int C_WeaponX_vfunc19(CP_WeaponX* pWpn);
extern "C" void* C_WeaponX_vfunc20(CP_WeaponX* pWpn);
extern "C" bool CP_CheckTargetValid(CP_Player* self, void* pTarget);
extern "C" void* CP_GetVecA(CP_Player* self);
extern "C" void* CP_GetVecB(CP_Player* self);
extern "C" void CP_PreUpdateEye(CP_Player* self);
extern "C" void CP_GetDefaultAngles(void* pSrc, CP_Vec3* pOut);
extern "C" int CP_ClassifyItem(int itemId);
extern "C" size_t CP_BuildBoneList(void* pCtx, int* pOut);
extern "C" bool CP_AnimHasLayer(void* pAnimStack, int idx, int flag);
extern "C" void CP_PrepareLayer(CP_Player* self, int idx);
extern "C" void CP_ApplyLayer(CP_Player* self, int idx, int flag, float blend, float weight, float unk, u8 bFlag);
extern "C" void CP_SendHit(void* pTarget, const float* pStart, const float* pEnd, void* pExtra, int arg68);

static __forceinline void* CP_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    CP_CEntInfo* pInfo = &g_CPEntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

// @decomp va=0x140858d70 symbol=C_Player_vfunc200 status=cleaned name=C_Player::vfunc_200 subsys=client_entities
extern "C" DECOMP_NOINLINE CP_Vec3* C_Player_vfunc200(CP_Player* self, CP_Vec3* pOut)
{
    CP_Vec3 base;
    CP_BaseGetPos(self, &base);
    CP_Vec3 offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    if (self->m_bInterpFlag)
    {
        float dt = g_pCPGlobalVars->m_flCurTime - 1.0f;
        offset.x += dt * self->m_vecVel.x;
        offset.y += dt * self->m_vecVel.y;
        offset.z += dt * self->m_vecVel.z;
    }
    pOut->x = offset.x + base.x;
    pOut->y = offset.y + base.y;
    pOut->z = offset.z + base.z;
    return pOut;
}


// @decomp va=0x140860d70 symbol=C_Player_vfunc19 status=cleaned name=C_Player::vfunc_19 subsys=client_entities
extern "C" DECOMP_NOINLINE int C_Player_vfunc19(CP_Player* self)
{
    if (self->m_bLocalView)
    {
        int mode = CP_GetViewMode(self);
        if ((mode & 0xFFFFFFFA) == 0 && mode != 1 && !CP_IsInSpecialView(self))
        {
            if (CP_GetViewMode(self) == 5)
            {
                void* pTarget = CP_GetViewTarget(self);
                if (pTarget)
                {
                    typedef void (__fastcall* Fn550)(void*);
                    (*(Fn550*)(*(u8**)pTarget + 0x550))(pTarget);
                }
            }
            void* pVM = CP_ResolveHandle(self->m_hViewModel);
            if (pVM)
                return C_BaseViewModel_vfunc19(pVM);
        }
    }

    CP_WeaponX* pWpn = C_BaseCombatCharacter_GetActiveWeapon(self);
    if (pWpn)
    {
        int slot = pWpn->m_nSlot;
        if ((slot >= 0 && pWpn->m_pWeaponData[(size_t)slot * 256 + 0x581d8]) || pWpn->m_nFlags != 0)
            return C_WeaponX_vfunc19(pWpn);

        int idx = *(int*)(pWpn->m_pWeaponData + 0x284);
        int mdl = self->m_nModelIndices[idx];
        if (mdl != -1)
            return mdl;
    }
    return self->m_nModelIndices[0];
}



// @decomp va=0x14086bd00 symbol=C_Player_vfunc275 status=cleaned name=C_Player::vfunc_275 subsys=client_entities
extern "C" DECOMP_NOINLINE float C_Player_vfunc275(CP_Player* self)
{
    const float* pA = (const float*)CP_GetVecA(self);
    const float* pB = (const float*)CP_GetVecB(self);
    float d = (pA[0] - pB[0]) * 0.0f + (pA[1] - pB[1]) * 0.0f + (pA[2] - pB[2]);
    return (float)fabs((double)d);
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client C_Sprite and C_SpriteOriented virtual methods
// ---------------------------------------------------------------------------

struct CS_Vec3
{
    float x, y, z;
};

struct CS_GlobalVars
{
    u8 pad_00[0x10];
    int m_nTickCount; // +0x10
};

struct CS_Model
{
    int m_nType;     // +0x00
    int m_nWidth;    // +0x04
    int m_nHeight;   // +0x08
};

struct CS_IModelInfo
{
    u8 pad_00[0x68];
};

struct CS_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct CS_Sprite
{
    u8 pad_00[0xa18];
    int m_nFrame;        // +0xa18
    int m_pad_a1c;       // +0xa1c
    float m_flScale;     // +0xa20
    float m_flPad_a24;   // +0xa24
    float m_flWorldSize; // +0xa28
    float m_flGlowSize;  // +0xa2c
    u8 m_bWorldSpace;    // +0xa30
    u8 pad_a31[0x0b];
    float m_flOldScale1; // +0xa3c
    float m_flOldScale2; // +0xa40
    float m_flMinSize;   // +0xa44
    float m_flMaxSize;   // +0xa48
    int m_nOldFrame;     // +0xa4c
};

struct CS_SpriteOriented
{
    u8 pad_00[0xa10];
    int m_nBrightness;      // +0xa10
    int m_pad_a14;          // +0xa14
    float m_flScale;        // +0xa18 (also handle in vfunc_46)
    int m_nAttachment;      // +0xa1c
    u8 pad_a20[0x14];
    float m_flStartScale;   // +0xa34
    float m_flLastScale;    // +0xa38
    int m_nScaleChangeTick; // +0xa3c
    int m_nStartBright;     // +0xa40 (also u8 m_bWorldSpace in vfunc_80)
    int m_nLastBright;      // +0xa44
    int m_nBrightChangeTick;// +0xa48
};

struct CS_SpriteOriented46
{
    u8 pad_00[0xa18];
    u32 m_hAttachedTo;   // +0xa18
    int m_nAttachment;   // +0xa1c
};

extern void* g_pCSModelInfo;
extern CS_GlobalVars* g_pCSGlobalVars;
extern CS_CEntInfo g_CSEntList[];

extern "C" void CS_BasePostDataUpdate(u8* self, int updateType);
extern "C" void CS_BaseOnDataChanged(u8* self, int flags);

static __forceinline void* CS_GetRenderableModel(void* self)
{
    typedef void* (__fastcall* Fn58)(void*);
    return (*(Fn58*)(*(u8**)self + 0x58))(self);
}

static __forceinline const CS_Vec3* CS_GetRenderOrigin(void* self)
{
    typedef const CS_Vec3* (__fastcall* Fn40)(void*);
    return (*(Fn40*)(*(u8**)self + 0x40))(self);
}



// @decomp va=0x14089b470 symbol=C_Sprite_vfunc7 status=cleaned name=C_Sprite::vfunc_7 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_Sprite_vfunc7(u8* self, int updateType)
{
    CS_BasePostDataUpdate(self, updateType);
    if (updateType == 1)
    {
        float scale = *(float*)(self + 0xa20);
        int frame = *(int*)(self + 0xa18);
        *(float*)(self + 0xa40) = scale;
        *(float*)(self + 0xa3c) = scale;
        *(int*)(self + 0xa4c) = frame;
        *(int*)(self + 0xa48) = frame;
    }

    u8* pEnt = self - 0x18;
    typedef void (__fastcall* Fn328)(void*);
    (*(Fn328*)(*(u8**)pEnt + 0x328))(pEnt);

    float curScale = *(float*)(self + 0xa20);
    float flVal;
    if (curScale == *(float*)(self + 0xa40) && *(int*)(self + 0xa18) == *(int*)(self + 0xa4c))
        flVal = -1.0f;
    else
        flVal = -1293.0f;

    typedef void (__fastcall* Fn3A0)(void*, float);
    (*(Fn3A0*)(*(u8**)pEnt + 0x3a0))(pEnt, flVal);
}

// @decomp va=0x14089b510 symbol=C_SpriteOriented_vfunc2 status=cleaned name=C_SpriteOriented::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_SpriteOriented_vfunc2(CS_SpriteOriented* self)
{
    bool bUnchanged = true;
    CS_GlobalVars* pGlobals = g_pCSGlobalVars;
    float curScale = self->m_flScale;
    float lastScale = self->m_flLastScale;
    if (curScale != lastScale)
    {
        self->m_flStartScale = lastScale;
        self->m_flLastScale = curScale;
        self->m_nScaleChangeTick = pGlobals->m_nTickCount;
        bUnchanged = false;
    }

    int curBright = self->m_nBrightness;
    int lastBright = self->m_nLastBright;
    if (curBright != lastBright)
    {
        self->m_nStartBright = lastBright;
        self->m_nLastBright = curBright;
        self->m_nBrightChangeTick = pGlobals->m_nTickCount;
        bUnchanged = false;
    }

    u8* pEnt = (u8*)self - 0x20;
    CS_BaseOnDataChanged(pEnt, 0x10);
    if (bUnchanged)
    {
        typedef void (__fastcall* Fn3A0)(void*, float);
        (*(Fn3A0*)(*(u8**)pEnt + 0x3a0))(pEnt, -1.0f);
    }
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client Squirrel script native bindings (batch 1)
// ---------------------------------------------------------------------------

#pragma pack(push, 4)
struct ES1_Object
{
    u32 _type;
    union
    {
        struct
        {
            u32 _pad04;
            union
            {
                s32         _nInteger;
                float       _flFloat;
                const char* _pStr;
                u64         _u64;
            };
        };
        float _vec[3];
    };
};
#pragma pack(pop)
static_assert(sizeof(ES1_Object) == 0x10, "ES1_Object must be 16 bytes");

struct ES1_SharedState
{
    u8    pad_00[0x4428];
    void* _errObj;
    u64   _pad4430;
    s32   _errorFlag;
};

struct ES1_VM
{
    u8               pad_00[0x58];
    ES1_Object*      _stackbase;
    ES1_SharedState* _sharedstate;
};

struct ES1_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};

struct ES1_DescEntry
{
    void* m_pEnt;
    void* m_pSub;
    u8*   m_pData;
};

struct ES1_HashSlot
{
    u64 m_key;
    u64 m_pad08;
    u8* m_pVal;
    u64 m_pad18;
};

extern "C" void ES1_RaiseError(void* errObj, ES1_VM* v);
extern "C" void ES1_PushBool(ES1_VM* v, u32 val);
extern "C" void ES1_PushInt(ES1_VM* v, s32 val);
extern "C" void ES1_PushString(ES1_VM* v, const char* s, s32 len);
extern "C" void ES1_NewTable(ES1_VM* v, s32 initialCapacity);
extern "C" void ES1_ArrayAppend(ES1_VM* v, s32 idx);
extern "C" void* ES1_GetEntity(ES1_VM* v, ES1_Object* slot, void* pTypeInfo);
extern "C" void ES1_Warning(const char* fmt, ...);
extern "C" void ES1_Error(const char* fmt, ...);
extern "C" void ES1_Call_8CE600(void* pObj, int a, int b, int c, int d, float e, float f, int g);
extern "C" void ES1_Call_7FB800(int a, int b, void* pObj, int c, int d, const float* pVec);
extern "C" void ES1_Call_8744D0(void* pObj, float a, float b, float c, float d);
extern "C" void ES1_Call_774880(void* pObj, int a, const char* s1, const char* s2, int b);
extern "C" void ES1_Call_774720(void* pObj, const float* v1, const float* v2);
extern "C" void ES1_Call_8B3B60(void* pObj, const char* s, ES1_Object* opt);
extern "C" const char* ES1_Call_68DB80(void* self, int idx);
extern "C" const char* ES1_Call_66D5A0(void* pEnt);
extern "C" const char* ES1_Call_82CA80(int a, const char* s, bool b);
extern "C" void ES1_Call_925080(void** out, const char* name);
extern "C" int* ES1_Call_7F1DD0(ES1_VM* v, int a, int b);
extern "C" bool ES1_Call_82D5C0(ES1_Object* pObj);
extern "C" bool ES1_Call_8ECD80(const char* s1, const char* s2);
extern "C" bool ES1_Call_82C240(const char* s, bool b);

extern void* g_pES1EntTypeInfo;
extern void* g_pES1PlayerTypeInfo;
extern u16   g_wES1InvalidHandle;
extern ES1_DescEntry* g_pES1Descs;
extern const char g_szES1Warn1[];
extern const char* g_szES1StrA;
extern const char* g_szES1StrB;
extern const char g_szES1Empty[];
extern const char g_szES1CvarName[];
extern const char g_szES1Warn2[];
extern const char g_szES1Err1[];
extern void* g_pES1Ptr_456;
extern void* g_pES1Ptr_07d;
extern u32   g_uES1LocalHandle;
extern u16   g_wES1LocalSerial;
extern ES1_EntInfo g_ES1EntList[];
extern ES1_HashSlot g_ES1HashTable[];
extern int   g_nES1ThreadIdx;
extern u8    g_bES1Flag22b;
extern u8    g_bES1Flag21f;
extern void* g_pES1PtrE92;
extern u8    g_bES1FlagE17;

static __forceinline int ES1_Finish(ES1_VM* v, int nRet)
{
    ES1_SharedState* ss = v->_sharedstate;
    if (ss->_errorFlag == 0)
        return nRet;
    ES1_RaiseError(ss->_errObj, v);
    return -1;
}

static __forceinline s32 ES1_AsInt(const ES1_Object* o)
{
    return (o->_type == 0x05000002u) ? o->_nInteger : (s32)o->_flFloat;
}

static __forceinline float ES1_AsFloat(const ES1_Object* o)
{
    return (o->_type == 0x05000004u) ? o->_flFloat : (float)o->_nInteger;
}


// @decomp va=0x1407acd90 symbol=ES1_7ACD90 status=cleaned name=sub_1407acd90 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7ACD90(ES1_VM* v)
{
    ES1_PushString(v, g_szES1StrA, -1);
    return ES1_Finish(v, 1);
}

// @decomp va=0x1407acde0 symbol=ES1_7ACDE0 status=cleaned name=sub_1407acde0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7ACDE0(ES1_VM* v)
{
    ES1_PushString(v, g_szES1StrB, -1);
    return ES1_Finish(v, 1);
}

// @decomp va=0x140847750 symbol=ES1_847750 status=cleaned name=sub_140847750 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_847750(ES1_VM* v)
{
    ES1_PushBool(v, g_pES1Ptr_456 != nullptr);
    return ES1_Finish(v, 1);
}

// @decomp va=0x1407ad660 symbol=ES1_7AD660 status=cleaned name=sub_1407ad660 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7AD660(ES1_VM* v)
{
    ES1_PushBool(v, 0);
    return ES1_Finish(v, 1);
}










// @decomp va=0x1407ac840 symbol=ES1_7AC840 status=cleaned name=sub_1407ac840 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7AC840(ES1_VM* v)
{
    void* arr[2];
    ES1_Call_925080(arr, g_szES1CvarName);
    u8* pCvar = (u8*)arr[1 + (s64)g_nES1ThreadIdx * 2];
    ES1_PushBool(v, *(int*)(pCvar + 0x6c) == 0);
    return ES1_Finish(v, 1);
}

// @decomp va=0x140842130 symbol=ES1_842130 status=cleaned name=sub_140842130 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_842130(ES1_VM* v)
{
    int* pVal = ES1_Call_7F1DD0(v, 1, -1);
    int ret = 1;
    if (!pVal)
        ret = -1;
    else
        ES1_PushInt(v, *pVal);
    ES1_SharedState* ss = v->_sharedstate;
    if (ss->_errorFlag != 0)
    {
        ES1_RaiseError(ss->_errObj, v);
        return -1;
    }
    return ret;
}


// @decomp va=0x1408fa0b0 symbol=ES1_8FA0B0 status=cleaned name=sub_1408fa0b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_8FA0B0(ES1_VM* v)
{
    u8 b;
    if (!g_bES1Flag22b)
    {
        ES1_Warning(g_szES1Warn2);
        b = 1;
    }
    else
    {
        b = g_bES1Flag21f;
    }
    ES1_PushBool(v, b);
    return ES1_Finish(v, 1);
}


// @decomp va=0x1407aa860 symbol=ES1_7AA860 status=cleaned name=sub_1407aa860 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_7AA860(ES1_VM* v)
{
    if (!g_pES1PtrE92)
        ES1_Error(g_szES1Err1);
    ES1_PushBool(v, g_bES1FlagE17);
    return ES1_Finish(v, 1);
}


// @decomp va=0x140847d40 symbol=ES1_847D40 status=cleaned name=sub_140847d40 subsys=client_entities
extern "C" DECOMP_NOINLINE int ES1_847D40(ES1_VM* v)
{
    ES1_Object* sb = v->_stackbase;
    const char* s = (const char*)(sb[1]._u64 + 0x40);
    bool b = ES1_Call_82C240(s, sb[2]._nInteger != 0);
    ES1_PushBool(v, b);
    return ES1_Finish(v, 1);
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client C_ParticleSystemQuery & C_EntityDataInstantiator helpers
// ---------------------------------------------------------------------------

struct PSQ_Ray
{
    u8 pad_00[0x50];
    void* m_pUserData; // +0x50
    u8 pad_58[0x08];
    float m_flStart;   // +0x60 (actually +0x58 inside Ray)
};

struct PSQ_TraceFilter
{
    void* m_pVtbl;     // +0x00
    int m_nType;       // +0x08
    int m_pad0c;       // +0x0c
    void* m_pIgnore;   // +0x10
    void* m_pPad;      // +0x18
    int m_nGroup;      // +0x20
    int m_pad24;       // +0x24
};

struct PSQ_Trace
{
    u8 pad_00[0x30];
    float m_flFraction; // +0x30
    u8 pad_34[0x05];
    u8 m_bStartSolid;   // +0x39
    u8 pad_3a[0x06];
}; // sizeof = 0x40

struct PSQ_TraceBig
{
    u8 pad_00[0x39];
    u8 m_bStartSolid;   // +0x39
    u8 pad_3a[0x146];
}; // sizeof = 0x180

struct PSQ_IEngineTrace
{
    virtual void vfunc0() = 0;
    virtual void TraceRay_Simple(void* pRay, u32 fMask, void* pIgnore, PSQ_TraceBig* pTrace) = 0; // +0x08
    virtual void vfunc2() = 0;
    virtual void TraceRay(void* pRay, u32 fMask, PSQ_TraceFilter* pFilter, PSQ_Trace* pTrace) = 0; // +0x18
};

struct PSQ_LightParams
{
    float m_vecPos[3];    // +0x00
    float m_flRadius;     // +0x0c
    float m_flOne;        // +0x10
    float m_flBias;       // +0x14
    u8 m_bUseRadius;      // +0x18
    u8 m_bFlag1;          // +0x19
    u8 m_bFlag2;          // +0x1a
    u8 m_bFlag3;          // +0x1b
};

extern "C" float PSQ_QueryLight(void* pObj, const PSQ_LightParams* pParams);

struct PSQ_HandleEntry
{
    u8 pad_00[0x10044];
    int m_nState;       // +0x10044
    volatile long m_nRefCount; // +0x10048
    u8 pad_1004c[0x34];
    void* m_csLock;     // +0x10080 (CRITICAL_SECTION)
    u8 pad_10088[0x1ba];
    u8 m_nFlag;         // +0x10242
};

struct PSQ_CEntInfo
{
    void* m_pEntity;    // +0x00
    int m_SerialNumber; // +0x08
    int m_pad0c;
    u8 pad_10[0x10];
};

struct PSQ_CBaseHandle
{
    u16 m_Index;
    u16 m_Serial;
};

struct PSQ_Mat4x4
{
    u8 data[0x40];
};

struct PSQ_Self49
{
    u8 pad_00[0x10];
    PSQ_Mat4x4 m_Matrices[2]; // +0x10
    int m_nWidth;             // +0x90
    int m_nHeight;            // +0x94
};

extern void* g_pPSQEngine;
extern PSQ_IEngineTrace* g_pPSQTrace;
extern void* g_pPSQTraceFilterVtbl;
extern u8* g_pPSQConVarState;
extern u8 g_PSQHandleTable[];
extern void* g_PSQFreeList;
extern void* g_PSQGlobalLock;
extern PSQ_CBaseHandle g_PSQLocalPlayerHandle;
extern PSQ_CEntInfo g_PSQEntList[];
extern int g_PSQFovScaleOffset;
extern void* g_pPSQDisplayInfo;

extern "C" void PSQ_RayInit(void* pRay, const float* pStart, const float* pEnd);
extern "C" void PSQ_AdjustTrace(PSQ_Trace* pTrace, const float* pEnd);
extern "C" void PSQ_FreeSlot(void* pFreeList, int idx);
extern "C" float C_Player_GetFOV(void* pPlayer);
extern "C" float PSQ_GetBaseFovScale(void);
extern "C" void __declspec(dllimport) EnterCriticalSection(void* lpCriticalSection);
extern "C" void __declspec(dllimport) LeaveCriticalSection(void* lpCriticalSection);






// @decomp va=0x14083f9d0 symbol=C_ParticleSystemQuery_vfunc49 status=cleaned name=C_ParticleSystemQuery::vfunc_49 subsys=client_entities
extern "C" DECOMP_NOINLINE void C_ParticleSystemQuery_vfunc49(PSQ_Self49* self)
{
    u8* pDisp = (u8*)g_pPSQDisplayInfo;
    typedef void (__fastcall* GetSizeFn)(void*, int*, int*);
    typedef bool (__fastcall* HasMatFn)(void*, u8);
    typedef PSQ_Mat4x4* (__fastcall* GetMatFn)(void*, u8);

    (*(GetSizeFn*)(*(u8**)pDisp + 0x78))(pDisp, &self->m_nWidth, &self->m_nHeight);
    for (int i = 0; i != 2; ++i)
    {
        if ((*(HasMatFn*)(*(u8**)g_pPSQDisplayInfo + 0x88))(g_pPSQDisplayInfo, (u8)i))
        {
            PSQ_Mat4x4* pM = (*(GetMatFn*)(*(u8**)g_pPSQDisplayInfo + 0x80))(g_pPSQDisplayInfo, (u8)i);
            self->m_Matrices[i] = *pM;
        }
        else
        {
            memset(&self->m_Matrices[i], 0, sizeof(PSQ_Mat4x4));
        }
    }
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client zero-call floating-point and geometry helpers
// ---------------------------------------------------------------------------

struct GX_Globals { u8 pad[0x10]; int tickcount; };
extern GX_Globals* g_pGXGlobals;
extern u32 g_nGXOff_86E;
extern u32 g_nGXCount_83F;
extern u32 g_nGXLast_83F;
extern u32 g_nGXTick_83F;
struct GX_Rec83F { u8 pad[0x42ef8]; float a; float b; };
extern u8 g_GXArr_83F[];
extern u32 g_nGXOff_864;
extern u32 g_nGXOff_81A_A, g_nGXOff_81A_B, g_nGXOff_81A_C;
extern u8  g_bGXDisable_930;

extern "C" void GX_8700B0(u8* self, int idx);



struct GX_Vec3 { float x, y, z; };

// @decomp va=0x14083fd20 symbol=C_ParticleSystemQuery_vfunc51 status=cleaned name=C_ParticleSystemQuery::vfunc_51 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_ParticleSystemQuery_vfunc51(u8* self, u32 idx, float* out)
{
    (void)self;
    if (idx >= g_nGXCount_83F)
        return false;
    g_nGXLast_83F = g_nGXTick_83F;
    u8* p = g_GXArr_83F + (u64)idx * 0x4c;
    float v = *(float*)(p + 0x42ef8) * *(float*)(p + 0x42efc);
    if (v < 0.0f)
        v = 0.0f;
    else if (v > 1.0f)
        v = 1.0f;
    *out = v;
    return true;
}

// @decomp va=0x140864750 symbol=GX_864750 status=cleaned name=sub_140864750 subsys=client_entities
extern "C" DECOMP_NOINLINE void GX_864750(u8* self, float val)
{
    if (val < 0.0f)
        *(float*)(self + 0x2a6c) = 0.0f;
    else
    {
        float maxVal = *(float*)(*(u8**)(self + 0x2240) + g_nGXOff_864);
        if (val > maxVal)
            *(float*)(self + 0x2a6c) = maxVal;
        else
            *(float*)(self + 0x2a6c) = val;
    }
}


// @decomp va=0x1408cc1a0 symbol=GX_8CC1A0 status=cleaned name=sub_1408cc1a0 subsys=client_entities
extern "C" DECOMP_NOINLINE float GX_8CC1A0(float val, float lo, float hi)
{
    while (lo > hi)
    {
        float tmp = lo;
        lo = hi;
        hi = tmp;
    }
    if (val < lo)
        return lo;
    if (val > hi)
        return hi;
    return val;
}







// @decomp va=0x140934e70 symbol=GX_934E70 status=cleaned name=sub_140934e70 subsys=client_entities
__declspec(align(16)) struct GX_Rect { int x, y, w, h; };
static __forceinline bool GX_PtInRect(int px, int py, GX_Rect r)
{
    return px >= r.x && px < r.x + r.w && py >= r.y && py < r.y + r.h;
}
extern "C" DECOMP_NOINLINE bool GX_934E70(const GX_Rect* a, const GX_Rect* b)
{
    if (GX_PtInRect(a->x, a->y, *b) ||
        GX_PtInRect(a->x + a->w - 1, a->y, *b) ||
        GX_PtInRect(b->x, b->y, *a) ||
        GX_PtInRect(b->x + b->w - 1, b->y, *a))
        return true;
    return false;
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client trace filters, material proxy, and panel factory
// ---------------------------------------------------------------------------

struct TR_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern TR_IMemAlloc* g_pTRMemAlloc;
extern "C" TR_IMemAlloc* TR_CreateGlobalMemAlloc(void);

struct TR_VObj
{
    void* vtbl;
};

struct TR_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8 pad_10[0x10];
};

extern TR_VObj* g_pTRWaterLOD;
extern TR_VObj g_TREngineEnts;
extern TR_EntInfo g_TREntList[];
extern int g_nTREnumCount;

static __forceinline u8* TR_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    TR_EntInfo* pInfo = &g_TREntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

static __forceinline u8* TR_GetEntFromHandleEntity(TR_VObj* pHandleEnt)
{
    typedef u8* (__fastcall* GetEntFn)(TR_VObj*);
    return (*(GetEntFn*)((u8*)pHandleEnt->vtbl + 0x30))(pHandleEnt);
}

static __forceinline TR_VObj* TR_LookupHandleEntity(u32 handle)
{
    typedef TR_VObj* (__fastcall* LookupFn)(TR_VObj*, const u32*);
    return (*(LookupFn*)((u8*)g_TREngineEnts.vtbl + 0x28))(&g_TREngineEnts, &handle);
}


extern "C" TR_VObj* TR_ConstructPanel74ED00(void* pMem, void* parent);


extern "C" bool TR_Check824810(void* pOwner, u8* pEnt);
extern "C" bool TR_FilterBase8AE210(void* self, TR_VObj* pHandleEnt, int contentsMask);

// @decomp va=0x140805600 symbol=C_TraceFilterGameMovement_vfunc1 status=cleaned name=C_TraceFilterGameMovement::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_TraceFilterGameMovement_vfunc1(u8* self, TR_VObj* pHandleEnt, int contentsMask)
{
    u8* pEnt = TR_GetEntFromHandleEntity(pHandleEnt);
    if (pEnt && !TR_Check824810(*(void**)(self + 0xd0), pEnt))
        return false;
    return TR_FilterBase8AE210(self, pHandleEnt, contentsMask);
}

extern "C" void TR_Memset(void* p, int val, size_t n);


extern "C" bool TR_Check7F16F0(void* p);


extern "C" bool TR_ShouldHitBase8ADE40(TR_VObj* pHandleEnt, int contentsMask);
extern "C" bool TR_CheckPairs8ADF80(void* pEnt, void* pPass, int contentsMask, int colGroup);
extern "C" bool TR_ShouldHitSimple8ADFF0(TR_VObj* pHandleEnt, void* pPass, void* pIgnore, int contentsMask, int colGroup);


// @decomp va=0x14084f510 symbol=AvoidCrushTraceFilter_Client_vfunc1 status=cleaned name=AvoidCrushTraceFilter_Client::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool AvoidCrushTraceFilter_Client_vfunc1(u8* self, TR_VObj* pHandleEnt, int contentsMask)
{
    if (!TR_ShouldHitSimple8ADFF0(pHandleEnt, *(void**)(self + 0x10), *(void**)(self + 0x18), contentsMask, *(int*)(self + 0x20)))
        return false;
    u8* pEnt = TR_GetEntFromHandleEntity(pHandleEnt);
    typedef bool (__fastcall* BoolFn)(void*);
    if (!(*(BoolFn*)(*(u8**)pEnt + 0x598))(pEnt) && !(*(BoolFn*)(*(u8**)pEnt + 0x4b8))(pEnt))
        return TR_ShouldHitSimple8ADFF0(pHandleEnt, *(void**)(self + 0x38), *(void**)(self + 0x28), contentsMask, *(int*)(self + 0x30));
    return false;
}


// @decomp va=0x1408accf0 symbol=C_TraceFilterGroundSurfaceForCharacter_vfunc1 status=cleaned name=C_TraceFilterGroundSurfaceForCharacter::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE bool C_TraceFilterGroundSurfaceForCharacter_vfunc1(u8* self, TR_VObj* pHandleEnt, int contentsMask)
{
    u8* pEnt = TR_GetEntFromHandleEntity(pHandleEnt);
    if (pEnt)
    {
        typedef bool (__fastcall* BoolFn)(void*);
        typedef void* (__fastcall* PtrFn)(void*);
        if ((*(BoolFn*)(*(u8**)pEnt + 0x508))(pEnt) || (*(PtrFn*)(*(u8**)pEnt + 0x548))(pEnt))
            return false;
    }
    return TR_ShouldHitSimple8ADFF0(pHandleEnt, *(void**)(self + 0x10), *(void**)(self + 0x18), contentsMask, *(int*)(self + 0x20));
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client 1-call wrappers, bit writers, and entity callbacks
// ---------------------------------------------------------------------------

struct OC1_Entry { int id; u16 idx; u16 pad; };
struct OC1_VecEntry
{
    OC1_Entry* m_pMemory;
    s64        m_nAlloc;
    s64        m_nGrow;
    int        m_Size;
};
struct OC1_VecInt
{
    int* m_pMemory;
    s64  m_nAlloc;
    s64  m_nGrow;
    int  m_Size;
};
struct OC1_PoolNode { void* a; void* b; void* c; };
struct OC1_Pool
{
    u8            pad_00[0x08];
    OC1_PoolNode* m_pNodes;
    u16           m_nCount;
    u8            pad_12[0x14];
    u16           m_nMax;
};
struct OC1_BitBuf
{
    u8* m_pData;
    u32 pad08;
    int m_nMaxBits;
    int m_nCurBit;
    u8  m_bOverflow;
};
struct OC1_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
struct OC1_VObj { void* vtbl; };

extern OC1_VecEntry g_OC1Vec_7BA;
extern OC1_Pool*    g_pOC1Pool_7BA;
extern void*        g_pOC1Default_7BA;
extern OC1_VecInt   g_OC1Vec_87A;
extern u8*          g_pOC1Mgr_93F;
extern int          g_nOC1Count_91A;
extern int          g_nOC1Limit_91A;
extern u8           g_OC1Arr_91A[];
extern u32          g_uOC1LocalHandle;
extern u16          g_wOC1LocalSerial;
extern OC1_EntInfo  g_OC1EntList[];
extern u8           g_OC1TeamValid[4];
struct OC1_TeamData { int a; int b; u64 c; u64 d; };
extern OC1_TeamData g_OC1TeamData[4];
struct OC1_VecPtr
{
    void** m_pMemory;
    s64    m_nAlloc;
    s64    m_nGrow;
    int    m_Size;
};
extern OC1_VecPtr   g_OC1Teams;
extern const char   g_szOC1FmtA[];
extern const char   g_szOC1FmtB[];
extern const char   g_szOC1FmtC[];
extern const char   g_szOC1Empty[];
extern char         g_szOC1Buf[0x40];
extern const char   g_szOC1Warn1[];
extern const char   g_szOC1Warn2[];
extern const char   g_szOC1Warn3[];
extern const char   g_szOC1Warn4[];
extern OC1_VObj*    g_pOC1SoundMgr;

extern "C" u16* OC1_Call_1B5460(OC1_Pool* pool, u16 idx);
extern "C" void OC1_Call_1E9C50(OC1_VecInt* vec);
extern "C" void OC1_Call_1F9620(OC1_BitBuf* buf, int val, int bits);
extern "C" int  OC1_Call_229970(int key, int slot);
extern "C" void OC1_Call_4A7CF0(u8* self, int key);
extern "C" void OC1_Call_45BF20(int a, int b, int c);
extern "C" void OC1_Error(const char* fmt, ...);
extern "C" void OC1_Warning(const char* fmt, ...);
extern "C" void OC1_Call_46D090(OC1_BitBuf* buf, int val, int bits);
extern "C" void OC1_Call_46D130(OC1_BitBuf* buf, const float* pVal, int bits);
extern "C" int  OC1_Vsnprintf(char* dst, size_t n, const char* fmt, u64 arg);
extern "C" void OC1_Call_49F920(u8* self);
extern "C" void OC1_Call_78E990(u8 a, u64 b);
extern "C" void OC1_Call_4C6FD0(u8* self, int x, int y);
extern "C" bool OC1_Call_5BDC20(void* p, const char* name);
extern "C" bool OC1_Call_5C37E0(const char* name);
extern "C" void OC1_Call_5F5FC0(u8* self);
extern "C" void OC1_Call_88E9C0(u8* self);
extern "C" void OC1_Call_5F65F0(u8* self);
extern "C" void OC1_Call_7D7E40(u8* self, int flags);



static __forceinline void OC1_WriteBit(OC1_BitBuf* buf, int bit)
{
    if (buf->m_nCurBit + 1 > buf->m_nMaxBits)
    {
        buf->m_bOverflow = 1;
        return;
    }
    if (!buf->m_bOverflow)
    {
        s64 cur = buf->m_nCurBit;
        u8* p = &buf->m_pData[cur >> 3];
        if (bit)
            *p |= (u8)(1u << (cur & 7));
        else
            *p &= (u8)~(1u << (cur & 7));
        ++buf->m_nCurBit;
    }
}




static __forceinline u8* OC1_FindTeam(int id)
{
    for (int i = 0; i < g_OC1Teams.m_Size; ++i)
    {
        u8* p = (u8*)g_OC1Teams.m_pMemory[i];
        if (*(int*)(p + 0xa14) == id)
            return p;
    }
    return nullptr;
}

static __forceinline u8* OC1_GetLocalEnt(void)
{
    u32 h = g_uOC1LocalHandle;
    if (h == 0xFFFFFFFFu)
        return nullptr;
    OC1_EntInfo* info = &g_OC1EntList[(u16)h];
    if (info->m_SerialNumber != (int)g_wOC1LocalSerial)
        return nullptr;
    return info->m_pEntity;
}



// @decomp va=0x140903b50 symbol=OC1_903B50 status=cleaned name=sub_140903b50 subsys=client_entities
extern "C" DECOMP_NOINLINE int OC1_903B50(int t)
{
    if (t == 2)
        return 3;
    if (t == 3)
        return 2;
    OC1_Error(g_szOC1FmtA, g_szOC1FmtB, t, 2, 3);
    return 0;
}




// @decomp va=0x140936530 symbol=ChatRoomList_vfunc103 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_103 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc103(u8* self)
{
    OC1_Call_49F920(self);
    self[0x35d] = 1;
    if (self[0x360])
        OC1_Call_78E990(self[0x3cc], *(u64*)(self + 0x400));
    else
        OC1_Call_78E990(8, 0);
}

// @decomp va=0x1409363b0 symbol=ChatRoomList_vfunc107 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_107 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc107(u8* self, int x, int y)
{
    OC1_Call_4C6FD0(self, x, y);
    if (self[0x35d])
    {
        *(int*)(self + 0x350) = x;
        *(int*)(self + 0x354) = y;
        self[0x35c] = 0;
    }
}


// @decomp va=0x1408b26a0 symbol=OC1_8B26A0 status=cleaned name=sub_1408b26a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void OC1_8B26A0(const char* name)
{
    if (!name || !name[0])
    {
        OC1_Warning(g_szOC1Warn3);
        return;
    }
    if (!OC1_Call_5C37E0(name))
        OC1_Warning(g_szOC1Warn4, name);
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client 1-call helpers, status effects, and pool utilities
// ---------------------------------------------------------------------------

struct OC3_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern OC3_EntInfo g_OC3EntList[];

struct OC3_Vec3 { float x, y, z; };
extern OC3_Vec3   g_OC3DefVec_88F;
extern OC3_Vec3   g_OC3DefVec_87A;
extern const char g_szOC3Warn_88F_A[], g_szOC3Warn_88F_B[];
extern int        g_nOC3Idx_867, g_nOC3Idx_8A0_A, g_nOC3Idx_8A0_B;
extern float      g_flOC3Thresh_867, g_flOC3Min_8A0;
extern int        g_nOC3Max_905;
extern u8         g_bOC3Warned_905A, g_bOC3Warned_905B;
extern const char g_szOC3Warn_8B1[], g_szOC3Warn_888[], g_szOC3Warn_87A_A[], g_szOC3Warn_87A_B[], g_szOC3Warn_883[];
extern u8         g_OC3Base_888[];
extern const char* g_OC3Names_888[];
extern const char g_szOC3Empty[];
struct OC3_VObj { void* vtbl; };
extern OC3_VObj*  g_pOC3Mgr_883;
extern volatile s64 g_nOC3WriteIdx, g_nOC3ReadIdx;
extern u32        g_OC3RingBuf[0x4000];
struct OC3_PoolA
{
    u8* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    int m_Size;
    int m_pad1c;
    int m_FirstFree;
    int m_NumFree;
};
extern OC3_PoolA  g_OC3PoolA;
struct OC3_PoolB
{
    u8* m_pMem;
    s64 m_nAlloc;
    s64 m_nGrow;
    u16 m_Size;
    u16 m_pad1a;
    u16 m_FirstFree;
    u16 m_NumFree;
};
extern OC3_PoolB  g_OC3PoolB;
extern u8         g_OC3Visited_912[];
struct OC3_TreeNode { u8 pad[0x0c]; u32 packed; u8 pad10[0x10]; };
extern OC3_TreeNode* g_pOC3Nodes_912;

extern "C" void  OC3_Call_88E9C0(u8* self);
extern "C" void  OC3_Call_88FC70(u8* self);
extern "C" float OC3_Call_890AE0(u8* self);
extern "C" void  OC3_Call_89D7C0(void* p, int idx, float* outA, float* outB, u8 flag);
extern "C" float OC3_Call_8A0680(float val, float lo);
extern "C" void  OC3_Call_89E300(u8* pTarget, u8 a, u8 b);
extern "C" void  OC3_Call_621D70(u8* self);
extern "C" void  OC3_Call_61E720(u8* self);
extern "C" void  OC3_Call_8A6910(u8* self);
extern "C" void  OC3_Call_8ACD80(void);
extern "C" void  OC3_Warning(const char* fmt, ...);
extern "C" int   OC3_Call_8EB4D0(void* tbl, const void* key);
extern "C" int*  OC3_Call_901340(void* unused, int idx);
extern "C" u16*  OC3_Call_9015C0(void* unused, u16 idx);
extern "C" void  OC3_Call_905FF0(u8* self, u8* pItem, int idx, u64 zero);

static __forceinline u8* OC3_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    OC3_EntInfo* info = &g_OC3EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}


extern "C" void OC3_88FD30(u8* self);
struct OC3_RingItem { u64 val; int status; int pad; };
struct OC3_RangeArr { int cur[4]; int max[4]; };
struct OC3_HashKey { u64 key; u64 pad; };

// @decomp va=0x14088fec0 symbol=OC3_88FEC0 status=cleaned name=sub_14088fec0 subsys=client_entities
extern "C" DECOMP_NOINLINE void OC3_88FEC0(u8* self)
{
    if (self[0x1534])
    {
        OC3_Warning(g_szOC3Warn_88F_A);
        return;
    }
    if (!self[0x1440])
    {
        OC3_Warning(g_szOC3Warn_88F_B);
        return;
    }
    OC3_Call_88FC70(self);
    OC3_88FD30(self);
}


// @decomp va=0x140867f10 symbol=OC3_867F10 status=cleaned name=sub_140867f10 subsys=client_entities
extern "C" DECOMP_NOINLINE bool OC3_867F10(u8* self)
{
    if (!self)
        return false;
    if ((self[0x2cac] & 1) || (self[0x98] & 0x10) || (self[0x3ad8] & 2))
        return true;
    float a = 0.0f, b = 0.0f;
    OC3_Call_89D7C0(self, g_nOC3Idx_867, &a, &b, 0);
    return a > g_flOC3Thresh_867;
}

// @decomp va=0x140905980 symbol=OC3_905980 status=cleaned name=sub_140905980 subsys=client_entities
extern "C" DECOMP_NOINLINE float OC3_905980(void* p, int idx)
{
    if (idx < 0 || idx >= g_nOC3Max_905)
    {
        if (!g_bOC3Warned_905A)
            g_bOC3Warned_905A = 1;
        return 0.0f;
    }
    float a = 0.0f, b = 0.0f;
    OC3_Call_89D7C0(p, idx, &a, &b, 0);
    return a;
}

// @decomp va=0x1409059e0 symbol=OC3_9059E0 status=cleaned name=sub_1409059e0 subsys=client_entities
extern "C" DECOMP_NOINLINE float OC3_9059E0(void* p, int idx)
{
    if (idx < 0 || idx >= g_nOC3Max_905)
    {
        if (!g_bOC3Warned_905B)
            g_bOC3Warned_905B = 1;
        return 0.0f;
    }
    float a = 0.0f, b = 0.0f;
    OC3_Call_89D7C0(p, idx, &a, &b, 0);
    return b;
}




// @decomp va=0x14089bcc0 symbol=StatusEffectPlugin_vfunc21 status=cleaned name=C_StatusEffectPlugin::vfunc_21 subsys=client_entities
extern "C" DECOMP_NOINLINE void StatusEffectPlugin_vfunc21(u8* self)
{
    u8* pTarget = OC3_ResolveHandle(*(u32*)(self + 0x424));
    if (pTarget && *(u8**)(pTarget + 0x9d0) != nullptr)
    {
        OC3_Call_89E300(pTarget, 0, 1);
        *(u8**)(pTarget + 0x9d0) = nullptr;
    }
    OC3_Call_61E720(self);
}









// @decomp va=0x1408839f0 symbol=OC3_8839F0 status=cleaned name=sub_1408839f0 subsys=client_entities
extern "C" DECOMP_NOINLINE const char* OC3_8839F0(u8* self)
{
    u16 idx = *(u16*)(self + 0x1310);
    if (idx == 0xff)
    {
        OC3_Warning(g_szOC3Warn_883, 0xff);
        return g_szOC3Empty;
    }
    int id = (int)idx;
    if (id == 0xffff || id == 0xff)
        return g_szOC3Empty;
    typedef const char* (__fastcall* GetFn)(OC3_VObj*, int);
    return (*(GetFn*)((u8*)g_pOC3Mgr_883->vtbl + 0x50))(g_pOC3Mgr_883, id);
}

struct OC3_HashBucket { u8* mem; u64 pad[3]; };
struct OC3_HashHolder { u64 vtbl; OC3_HashBucket* buckets; };



// @decomp va=0x140912df0 symbol=OC3_912DF0 status=cleaned name=sub_140912df0 subsys=client_entities
extern "C" DECOMP_NOINLINE void OC3_912DF0(u64* bits, u32 idx)
{
    bits[idx >> 6] |= (1ull << (idx & 0x3f));
    u32 packed = g_pOC3Nodes_912[idx].packed;
    u32 count = packed & 0xffu;
    u32 base = (packed >> 8) & 0x3fffffu;
    for (u32 i = 0; i < count; ++i)
        OC3_912DF0(bits, base + i);
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client 2-call helpers, entity state checks, and filters
// ---------------------------------------------------------------------------

struct TC2_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern TC2_EntInfo g_TC2EntList[];

struct TC2_Vec3 { float x, y, z; };
extern TC2_Vec3   g_TC2DefVec;
extern const char g_szTC2True[], g_szTC2False[];
extern const char g_szTC2Warn_868A[], g_szTC2Warn_868B[], g_szTC2Warn_868C[], g_szTC2Warn_868D[];
extern const char g_szTC2Warn_89D_A[], g_szTC2Warn_89D_B[];
extern const char g_szTC2Warn_8B4_A[], g_szTC2Warn_8B4_B[], g_szTC2Warn_8B4_C[];
extern const char g_szTC2Warn_890[];
extern const char g_szTC2Empty[];
extern const char g_szTC2Tag_89D[];
extern const char g_szTC2Fmt_928A[], g_szTC2Fmt_928B[], g_szTC2Key_928[], g_szTC2Def_928[];
extern const char g_szTC2Key_8B1[], g_szTC2Err_8B1A[], g_szTC2Err_8B1B[];
extern int        g_nTC2Idx_8B1;
extern u8         g_TC2Flags_8B1[];
extern void*      g_pTC2Vtbl_8A5_0, *g_pTC2Vtbl_8A5_10, *g_pTC2Vtbl_8A5_18, *g_pTC2Vtbl_8A5_20, *g_pTC2Vtbl_8A5_28;
extern u8*        g_pTC2Ignore_8B8;
extern u8         g_bTC2Flag_782;
extern u32        g_nTC2Cnt_782;
extern u8         g_TC2Arr_782[];

extern "C" void  TC2_Warning(const char* fmt, ...);
extern "C" void  TC2_Error(const char* fmt, ...);
extern "C" int   TC2_StrCmp_466D30(const char* a, const char* b);
extern "C" int   TC2_StrICmp_11C3A50(const char* a, const char* b);
extern "C" void  TC2_Call_61C290(u8* self, int mode);
extern "C" void  TC2_Call_88DE10(void* p, u8* self, int a, u8 b);
extern "C" int   TC2_Vsnprintf(char* dst, size_t n, const char* fmt, ...);
extern "C" const char* TC2_Call_474AE0(void* p, const char* k, const char* d);
extern "C" u8*   TC2_Call_5B8F00(u8* self);
extern "C" void  TC2_Call_5C8870(u8* self);
extern "C" bool  TC2_Call_869210(u8* self);
extern "C" bool  TC2_Call_89CB30(const char* tag, u8* self);
extern "C" int   TC2_Call_89D3A0(u8* self, int a, u32 mask, u8 b);
extern "C" bool TC2_Call_89D220(u8* self, int a);
extern "C" void  TC2_Call_7F12F0(u8* p);
extern "C" bool  TC2_Call_61D440(void);
extern "C" void  TC2_Call_782C20(void* p);
extern "C" const char* TC2_Call_7DC230(u8* self);
extern "C" bool  TC2_Call_84BE90(void* p);
extern "C" void  TC2_Call_6986F0(void* vec, void* pItem);

struct TC2_Val16 { u64 a; u16 b; u16 c; u16 d; u16 tag; };
extern "C" TC2_Val16* TC2_Call_8B3D10(TC2_Val16* out, const char* a, u32 zero, const char* b);

static __forceinline u8* TC2_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    TC2_EntInfo* info = &g_TC2EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}


// @decomp va=0x140897900 symbol=ScriptMoverTrainNode_vfunc57 status=cleaned name=C_ScriptMoverTrainNode::vfunc_57 subsys=client_entities
extern "C" DECOMP_NOINLINE void ScriptMoverTrainNode_vfunc57(u8* self, int mode)
{
    TC2_Call_61C290(self, mode);
    if (mode != 1 && *(int*)(self + 0xa10) == self[0xa04])
        return;
    if (TC2_ResolveHandle(*(u32*)(self + 0x118)))
        return;
    TC2_Call_88DE10(self + 0xa20, self, *(int*)(self + 0xa00), self[0xa0c]);
}

// @decomp va=0x140928020 symbol=TC2_928020 status=cleaned name=shared_vfunc_928020 subsys=client_entities
extern "C" DECOMP_NOINLINE void TC2_928020(u8* self, const char* s, char* out)
{
    if (s[0] != '^')
    {
        TC2_Vsnprintf(out, 0x100, g_szTC2Fmt_928A, s);
        return;
    }
    const char* prefix = TC2_Call_474AE0(*(void**)(self + 0x6e8), g_szTC2Key_928, g_szTC2Def_928);
    TC2_Vsnprintf(out, 0x100, g_szTC2Fmt_928B, s + 1, prefix);
}




// @decomp va=0x1408b16d0 symbol=TC2_8B16D0 status=cleaned name=sub_1408b16d0 subsys=client_entities
struct TC2_Node { const char* name; int type; int pad; s64 val; };
struct TC2_Wrap { u64 pad; TC2_Node* node; };
extern "C" DECOMP_NOINLINE void TC2_8B16D0(int idx, const TC2_Wrap* w)
{
    TC2_Node* n = w->node;
    g_nTC2Idx_8B1 = idx;
    if (!n || TC2_StrICmp_11C3A50(n->name, g_szTC2Key_8B1) != 0)
        return;
    if (n->type == 0x10)
    {
        g_TC2Flags_8B1[idx] = (n->val > 0);
        return;
    }
    TC2_Error(g_szTC2Err_8B1A, g_szTC2Err_8B1B);
}


struct TC2_Ent868
{
    u8 pad[0x3ae0];
    u8 m_flag;
    u8 pad2[3];
    TC2_Vec3 m_v1;
    TC2_Vec3 m_v2;
    DECOMP_NOINLINE TC2_Vec3 GetV1();
    DECOMP_NOINLINE TC2_Vec3 GetV2();
};

// @decomp va=0x140868ea0 symbol=?GetV1@TC2_Ent868@@QEAA?AUTC2_Vec3@@XZ status=cleaned name=sub_140868ea0 subsys=client_entities
DECOMP_NOINLINE TC2_Vec3 TC2_Ent868::GetV1()
{
    if (!TC2_Call_869210((u8*)this))
    {
        TC2_Warning(g_szTC2Warn_868A);
        return g_TC2DefVec;
    }
    if (!m_flag)
    {
        TC2_Warning(g_szTC2Warn_868B);
        return g_TC2DefVec;
    }
    return m_v1;
}

// @decomp va=0x140868f10 symbol=?GetV2@TC2_Ent868@@QEAA?AUTC2_Vec3@@XZ status=cleaned name=sub_140868f10 subsys=client_entities
DECOMP_NOINLINE TC2_Vec3 TC2_Ent868::GetV2()
{
    if (!TC2_Call_869210((u8*)this))
    {
        TC2_Warning(g_szTC2Warn_868C);
        return g_TC2DefVec;
    }
    if (m_flag)
    {
        TC2_Warning(g_szTC2Warn_868D);
        return g_TC2DefVec;
    }
    return m_v2;
}




// @decomp va=0x140890b80 symbol=TC2_890B80 status=cleaned name=sub_140890b80 subsys=client_entities
extern "C" DECOMP_NOINLINE u8* TC2_890B80(u8* self)
{
    int mode = *(int*)(self + 0x1444);
    u32 h;
    if (mode == 4)
        h = *(u32*)(self + 0x1498);
    else if (mode != 0)
    {
        TC2_Warning(g_szTC2Warn_890, TC2_Call_7DC230(self));
        return nullptr;
    }
    else
        h = *(u32*)(self + 0x14ac);
    return TC2_ResolveHandle(h);
}

// @decomp va=0x1408b8370 symbol=ConeFilter_vfunc3 status=cleaned name=C_FindVisibleEntitiesInConeFilter::vfunc_3 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ConeFilter_vfunc3(u8* self, u8* pItem)
{
    u8* pEnt = *(u8**)(pItem + 0x60);
    if (!pEnt || pEnt == g_pTC2Ignore_8B8 || *(int*)(pEnt + 0x408) != 0)
        return false;
    if (!TC2_Call_84BE90(pItem))
        return false;
    TC2_Call_6986F0(self + 0xd0, pItem + 0x60);
    return true;
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity SSE/math/vector helpers (Wave 8 batch xmm1)

// ---------------------------------------------------------------------------
// Source Engine client BVH traversal, highlight fade, transform & vector ops
// ---------------------------------------------------------------------------

struct XMM1_EntInfo
{
    u8* m_pEntity;      // +0x00
    s32 m_SerialNumber; // +0x08
    s32 m_pad0c;
    u8  pad_10[0x10];
};

struct XMM1_BVHNode
{
    u32 m_nSplit;       // +0x00 (0xffffffff for leaf)
    u32 m_nChildOrLeaf; // +0x04
};

struct XMM1_BVHQuery
{
    __m128 m_vecOrigin; // +0x00
    __m128 m_vecInvDir; // +0x10
    u32*   m_pLeaves;   // +0x20
    u32    m_nLeaves;   // +0x28
};

struct XMM1_Globals
{
    u8    pad_00[0x10];
    float curtime;      // +0x10
};

struct XMM1_BigElem
{
    u8 data[0x4d8];
};

struct XMM1_BigVec
{
    XMM1_BigElem* m_pMemory; // +0x00
    u8            pad_08[0x10];
    s32           m_Size;    // +0x18
};

extern XMM1_BVHNode* g_pXMM1BVHNodes;
extern __m128*       g_pXMM1BVHPlanes;
extern XMM1_Globals* g_pXMM1Globals;
extern XMM1_EntInfo  g_XMM1EntList[];
extern u32           g_nXMM1Off_A, g_nXMM1Off_B, g_nXMM1Off_C, g_nXMM1Off_D, g_nXMM1Off_E;

extern "C" void  XMM1_UpdateMatrix(u8* self);
extern "C" void  XMM1_Warning(const char* fmt, ...);
extern "C" float XMM1_GetFadeFrac(float curVal);
extern "C" void  XMM1_GrowVec(XMM1_BigVec* vec, s32 add);
extern "C" float XMM1_Approach(float target, float value, float speed);


// @decomp va=0x1408af8d0 symbol=XMM1_8AF8D0 status=cleaned name=sub_1408af8d0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool XMM1_8AF8D0(u8* self, void* unused, const float* pNormal)
{
    (void)unused;
    float d = *(float*)(self + 0x40c);
    if (d != 0.0f)
    {
        XMM1_UpdateMatrix(self);
        float dot = (*(float*)(self + 0x870) * pNormal[0]) +
                    (*(float*)(self + 0x880) * pNormal[1]) +
                    (*(float*)(self + 0x890) * pNormal[2]);
        if (dot * d > 0.0f || dot * dot < d * d)
            return false;
    }
    return true;
}



// @decomp va=0x140911570 symbol=XMM1_911570 status=cleaned name=sub_140911570 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 XMM1_911570(XMM1_BigVec* vec, const XMM1_BigElem* elem)
{
    s32 idx = vec->m_Size;
    XMM1_GrowVec(vec, 1);
    vec->m_pMemory[idx] = *elem;
    return idx;
}

static __forceinline void XMM1_VectorRotate(const float* in, const u8* mat, float* out)
{
    out[0] = *(const float*)(mat + 0x00) * in[0] + *(const float*)(mat + 0x04) * in[1] + *(const float*)(mat + 0x08) * in[2];
    out[1] = *(const float*)(mat + 0x10) * in[0] + *(const float*)(mat + 0x14) * in[1] + *(const float*)(mat + 0x18) * in[2];
    out[2] = *(const float*)(mat + 0x20) * in[0] + *(const float*)(mat + 0x24) * in[1] + *(const float*)(mat + 0x28) * in[2];
}


// @decomp va=0x1408920a0 symbol=XMM1_8920A0 status=cleaned name=sub_1408920a0 subsys=client_entities
extern "C" DECOMP_NOINLINE float XMM1_8920A0(u8* self, float curTime)
{
    float endTime = *(float*)(self + 0x1490);
    float startTime = *(float*)(self + 0x148c);
    if (endTime >= startTime && curTime >= endTime)
        return 0.0f;
    float a = *(float*)(self + 0x14a0);
    float b = *(float*)(self + 0x14a4);
    if (a == b)
        return a;
    float elapsed = curTime - startTime;
    if (elapsed <= 0.0f)
        return a;
    float rate = *(float*)(self + 0x14a8);
    if (rate == 0.0f)
        return a;
    float dist = (float)fabs((double)(b - a));
    if (elapsed >= dist / rate)
        return b;
    return XMM1_Approach(b, a, rate * elapsed);
}

static __forceinline float XMM1_MaxF(float a, float b) { return (a > b) ? a : b; }
