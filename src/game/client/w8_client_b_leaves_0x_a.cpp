#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client entity, netvar, and pure leaf helpers
// ---------------------------------------------------------------------------

#pragma pack(push, 4)
struct L0_CopyObj
{
    u32  f00;           // +0x00
    u32  f04;           // +0x04
    u16  f08;           // +0x08
    u16  f0a;           // +0x0a
    u16  f0c;           // +0x0c
    u16  f0e;           // +0x0e
    u64  f10;           // +0x10
    u64  f18;           // +0x18 (skipped in copy)
    struct B16 { u32 v[4]; } f20[3]; // +0x20..+0x4f
    u64  f50;           // +0x50
    u64  f58;           // +0x58
    u64  f60;           // +0x60
    u32  f68[6];        // +0x68..+0x7f
    B16  f80;           // +0x80..+0x8f
    double f90;         // +0x90
    u64  f98;           // +0x98
    u32  fa0;           // +0xa0
    u32  bf_low : 24;   // +0xa4 bits 0..23
    u32  bf_24  : 1;    // +0xa4 bit 24
    u32  bf_25  : 1;    // +0xa4 bit 25
    u32  bf_pad : 6;
};
#pragma pack(pop)
static_assert(sizeof(L0_CopyObj) == 0xa8, "L0_CopyObj");

static __forceinline L0_CopyObj* L0_DoCopy(L0_CopyObj* dst, const L0_CopyObj* src)
{
    dst->f00 = src->f00;
    dst->f04 = src->f04;
    dst->f08 = src->f08;
    dst->f0a = src->f0a;
    dst->f0c = src->f0c;
    dst->f0e = src->f0e;
    dst->f10 = src->f10;
    dst->f20[0] = src->f20[0];
    dst->f20[1] = src->f20[1];
    dst->f20[2] = src->f20[2];
    dst->f50 = src->f50;
    dst->f58 = src->f58;
    dst->f60 = src->f60;
    dst->f68[0] = src->f68[0];
    dst->f68[1] = src->f68[1];
    dst->f68[2] = src->f68[2];
    dst->f68[3] = src->f68[3];
    dst->f68[4] = src->f68[4];
    dst->f68[5] = src->f68[5];
    dst->f80 = src->f80;
    double d90 = src->f90;
    dst->f90 = d90;
    dst->f98 = src->f98;
    dst->fa0 = src->fa0;
    dst->bf_low = src->bf_low;
    dst->bf_24 = src->bf_24;
    dst->bf_25 = src->bf_25;
    return dst;
}



struct L0_Elem64 { u8 data[64]; };
typedef bool (__fastcall* L0_Less64Fn)(const L0_Elem64*, const L0_Elem64*);

static __forceinline void L0_Swap64(L0_Elem64* a, L0_Elem64* b)
{
    L0_Elem64 t = *b;
    *b = *a;
    *a = t;
}

// @decomp va=0x1407b9190 symbol=Med3_64_7B9190 status=cleaned name=sub_1407b9190 subsys=client_entities
extern "C" DECOMP_NOINLINE void Med3_64_7B9190(L0_Elem64* first, L0_Elem64* mid, L0_Elem64* last, L0_Less64Fn pred)
{
    if (pred(mid, first))
        L0_Swap64(first, mid);
    if (pred(last, mid))
    {
        L0_Swap64(mid, last);
        if (pred(mid, first))
            L0_Swap64(first, mid);
    }
}

struct L0_VObj { void* vtbl; };
struct L0_EntInfo
{
    u8* m_pEntity;
    int m_SerialNumber;
    int m_pad0c;
    u8  pad_10[0x10];
};
extern L0_VObj* g_pL0ModelInfo;
extern L0_EntInfo g_L0EntList[];
extern float* g_pL0Globals;
extern int* g_pL0TeamFlags;

static __forceinline u8* L0_ResolveHandle(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    L0_EntInfo* pInfo = &g_L0EntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return pInfo->m_pEntity;
}

static __forceinline int L0_ComputeRenderFlags(u8* self)
{
    int flags = (*(int*)(self + 0x8c4) != 0) ? 1 : 0;
    typedef void* (__fastcall* GetModelFn)(void*);
    void* pModel = (*(GetModelFn*)(*(u8**)(self + 0x10) + 0x58))(self + 0x10);
    bool bIsBrush = false;
    if (pModel)
    {
        typedef int (__fastcall* GetTypeFn)(L0_VObj*, void*);
        if ((*(GetTypeFn*)((u8*)g_pL0ModelInfo->vtbl + 0x60))(g_pL0ModelInfo, pModel) == 1)
            bIsBrush = true;
    }
    if (!bIsBrush)
        flags |= 0x80;
    if (self[0x520])
        flags |= 0x400;
    u8* pOwner = L0_ResolveHandle(*(u32*)(self + 0x118));
    if (pOwner)
    {
        typedef bool (__fastcall* BoolFn)(u8*);
        if (!(*(BoolFn*)(*(u8**)self + 0x4b8))(self))
        {
            typedef int (__fastcall* GetOwnerFlagsFn)(u8*);
            int ownerFlags = (*(GetOwnerFlagsFn*)(*(u8**)pOwner + 0x1f0))(pOwner);
            int mask = bIsBrush ? 0x0f : 0x8f;
            ownerFlags &= mask;
            if ((*(BoolFn*)(*(u8**)pOwner + 0x4b8))(pOwner))
                ownerFlags |= 0x80;
            flags |= ownerFlags;
        }
    }
    return flags;
}



struct L0_Vec3 { float x, y, z; };


extern u32 g_L0SlotMasks[];




struct L0_NetVarDesc
{
    u64 m_pad00;
    int m_nTableIdx;    // +0x08
    int m_nType;        // +0x0c
    int m_nOffset;      // +0x10
};

struct L0_NetVarVal
{
    u64 val;
};

struct L0_NetVarData
{
    u8    pad_00[0x28];
    u8    m_bytes[0x10];    // +0x28
    u16   m_shorts[0x20];   // +0x38
    int   m_ints[0x0c];     // +0x78
    float m_floats[0x10];   // +0xa8
};

// @decomp va=0x140889ff0 symbol=NetVar_ReadVal_889FF0 status=cleaned name=sub_140889ff0 subsys=client_entities
extern "C" DECOMP_NOINLINE L0_NetVarVal* NetVar_ReadVal_889FF0(u8* self, L0_NetVarVal* out, const L0_NetVarDesc* desc)
{
    int type = desc->m_nType;
    out->val = 0;
    switch (type)
    {
    case 0:
    {
        typedef u8 (__fastcall* Fn)(u8*, int);
        *(u8*)out = (*(Fn*)(*(u8**)self + 0x748))(self, desc->m_nOffset);
        break;
    }
    case 1:
    case 2:
    case 3:
    {
        typedef u16 (__fastcall* Fn)(u8*, int);
        *(u16*)out = (*(Fn*)(*(u8**)self + 0x750))(self, desc->m_nOffset);
        break;
    }
    case 4:
    case 5:
    {
        typedef int (__fastcall* Fn)(u8*, int);
        *(int*)out = (*(Fn*)(*(u8**)self + 0x758))(self, desc->m_nOffset);
        break;
    }
    case 6:
    {
        typedef float (__fastcall* Fn)(u8*, int);
        *(float*)out = (*(Fn*)(*(u8**)self + 0x760))(self, desc->m_nOffset);
        break;
    }
    case 7:
    {
        u32 tmp;
        typedef u32* (__fastcall* Fn)(u8*, u32*, int);
        u32 h = *(*(Fn*)(*(u8**)self + 0x768))(self, &tmp, desc->m_nOffset);
        *(u32*)out = h;
        if (!L0_ResolveHandle(h))
            *(u32*)out = 0xFFFFFFFFu;
        break;
    }
    default:
        break;
    }
    return out;
}

