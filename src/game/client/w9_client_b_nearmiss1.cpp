// Client entity helpers (Wave 9 near-exact refinements)
#include <stdint.h>
#include <math.h>
#include <string.h>

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

struct NM_VecElem
{
    u8 _pad[0x20];
    u8* m_pEnt;
};

struct NM_Vec
{
    NM_VecElem* m_pData;
    u8 _pad[0x10];
    s32 m_nCount;
};

struct NM_Host
{
    u8 _pad[0x10];
    NM_Vec m_vec;
};

struct NM_EntEntry
{
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

struct NM_Vector
{
    float x, y, z;
};

struct NM_LightParams
{
    float m_vecPos[3];
    float m_flRadius;
    float m_flOne;
    float m_flBias;
    u8 m_bUseRadius;
    u8 m_bFlag1;
    u8 m_bFlag2;
    u8 m_bFlag3;
};

struct NM_AllocObj
{
    void* m_pVtbl;
    void* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_nCount;
};

struct NM_DualAllocObj
{
    void* m_pVtbl;
    u8 _pad0[0x10];
    NM_AllocObj m_a; // +0x18 (offset differs, inline buffer)
};

struct NM_DualObj
{
    void* m_pVtbl;
    u8 _pad0[0x10];
    void* m_pMem0;
    s64 m_nAlloc0;
    s64 m_nGrow0;
    u8 _pad1[0x18];
    void* m_pMem1;
    s64 m_nAlloc1;
    s64 m_nGrow1;
};

struct NM_IMemAlloc
{
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

struct NM_EntLink
{
    void* m_pEnt;        // +0x00
    s32 m_nSerial;       // +0x08
    s32 m_pad0c;         // +0x0c
    NM_EntLink* m_pPrev; // +0x10
    NM_EntLink* m_pNext; // +0x18
};

struct NM_EntList
{
    void* m_pVtbl;                  // +0x00
    NM_EntLink m_entries[0x10000];  // +0x08 (size 0x200000)
    NM_EntLink* m_pActiveHead;      // +0x200008
    NM_EntLink* m_pActiveTail;      // +0x200010
    NM_EntLink* m_pFreeHead;        // +0x200018
    NM_EntLink* m_pFreeTail;        // +0x200020
};

struct NM_SQObj
{
    u8 _pad0[0x10];
    u32 m_nType;
};

struct NM_SQVM
{
    u8 _pad0[0x58];
    NM_SQObj* m_pArgs;
};

struct NM_CUtlIntVec
{
    s32* m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Size;
};

struct NM_EntHandleInfo
{
    void* m_pEnt;
    s32 m_nSerial;
    u8 _pad[0x14];
};

extern "C" {
extern NM_EntEntry g_nmEntList[];      // 0x141f33f58
extern NM_IMemAlloc* g_pMemAlloc;      // 0x14d40b528
extern u8* g_nmAiSettings;             // 0x16570c5c0
extern u8* g_nmWepInfoArr;             // 0x142327de8
extern u16 g_nmInvalidWepIdx;          // 0x14286b498
extern void* g_nmWepLookup;            // 0x14d415020
extern u32 g_nmLocalEntHandle;         // 0x141732af8
extern char g_nmBuf64[0x40];           // 0x1642b1ec0
extern NM_CUtlIntVec g_nmPendingVec;   // 0x164c68c90
extern void* g_nmVtbl911;              // 0x14147a860
extern void* g_nmVtbl90A_a;            // 0x1413db140
extern void* g_nmVtbl90A_b;            // 0x1413ea040
extern s32 g_nmOff1;                   // 0x1423883c8
extern s32 g_nmOff2;                   // 0x142387f28

extern const char s_nmLunge1[];
extern const char s_nmLunge2[];
extern const char s_nmFmtS[];
extern const char s_nmEmpty[];
extern const char s_nmErrDot[];
extern const char s_nmErrMiss[];
extern const char s_nmErrEmpty[];
extern const char s_nmKvRoot[];
extern const char s_nmKvKey[];
extern const char s_nmKvDef[];
extern const char s_nmWepWarn1[];
extern const char s_nmWepWarn2[];
extern const char s_nmNoWep[];
extern const char s_nmBadModArg[];
extern const char s_nmModErr[];

void NM_RemoveAt(NM_Vec* vec, s32 idx);
void NM_Detach(void* ent, s32 a, bool b, s32 c, bool d);
u8 NM_IsLungingA(void* ent);
u8 NM_IsLungingB(void* ent);
void NM_Warning(const char* fmt, ...);
float NM_QueryLight(void* pObj, const NM_LightParams* pParams);
NM_IMemAlloc* NM_CreateMemAlloc();
void* NM_GetMin(void* ent);
void* NM_GetMax(void* ent);
void NM_SetBounds(void* box, void* mn, void* mx);
void NM_Base8DF(void* self, void* a, void* b, void* c);
void* NM_GetAttachCtx(void* self);
s32 NM_LookupAttach(void* ent, void* ctx, s32 a, s32 b);
void NM_GetAttachInt(void* ent, void* target, s32 idx, s32* outVal);
void NM_GetAttachFloat(void* ent, void* target, s32 idx, float* outVal);
void* NM_KvFind(void* kv, const char* key, bool bCreate);
const char* NM_KvGetString(void* kv, const char* key, const char* defVal);
void NM_DestroySub90D(void* p);
void NM_DestroyBase83B(void* p);
u16* NM_LookupWepData(const char* name);
u8 NM_CalcModBitfield(NM_SQVM* vm, s32 argIdx, void* wepInfo, u32* outBits);
const char* NM_GetPickupWepName(void* ent);
void NM_GrowIntVec(NM_CUtlIntVec* vec, s64 delta);
s32 NM_Snprintf(char* dst, size_t n, const char* fmt, ...);
void* NM_StrNormalize(char* s);
u8 NM_CheckAsset(char* s, void* norm);
u64 NM_HashCase(const char* s);
u64 NM_HashNoCase(const char* s);
void* NM_CopyMem(void* dst, const void* src, size_t n);
}

static __forceinline void* NM_GetEntityFromHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    NM_EntEntry* e = &g_nmEntList[h & 0xFFFFu];
    if (e->m_nSerial != (s32)(h >> 16))
        return nullptr;
    return e->m_pEnt;
}

static __forceinline void NM_FreeMem(void* p)
{
    if (!g_pMemAlloc)
        g_pMemAlloc = NM_CreateMemAlloc();
    g_pMemAlloc->Free(p);
}

// ---------------------------------------------------------------------------
// @decomp symbol=NM_KvLookup927 va=0x140927fa0
extern "C" void NM_KvLookup927(u8* self, const char* key, u8* outFlag)
{
    *outFlag = 0;
    void* node = NM_KvFind(NM_KvFind(*(void**)(self + 0x6e8), s_nmKvRoot, false), key, false);
    if (!node)
        return;
    const char* val = NM_KvGetString(node, s_nmKvKey, s_nmKvDef);
    typedef void (__fastcall *Fn)(u8*, const char*, u8*);
    (*(Fn*)(*(u8**)self + 0x9f8))(self, val, outFlag);
}

// ---------------------------------------------------------------------------
// @decomp symbol=NM_CheckAiState8CE va=0x1408cee50
extern "C" bool NM_CheckAiState8CE(u8* self)
{
    typedef bool (__fastcall *FnBool)(u8*);
    u8** vtbl = *(u8***)self;
    if (((FnBool)vtbl[0x4d8 / 8])(self))
        return true;
    vtbl = *(u8***)self;
    if (!((FnBool)vtbl[0x598 / 8])(self))
        return false;
    s32 idx = *(s32*)(self + 0x1a34);
    s32 state = *(s32*)(g_nmAiSettings + (s64)idx * 0x1ac8 + 0xf90);
    switch (state)
    {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 15:
    case 16:
        return true;
    default:
        return false;
    }
}

