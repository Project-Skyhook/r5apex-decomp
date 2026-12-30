// Particle Force/Ramp Operator Definitions & Script Bindings
// Source Engine particles module (r5apex.exe)
// @decomp-flags /fp:precise

#include "tier0/platform.h"
#include "vscript/native_calls.h"
#include "mathlib/vector.h"

#define VSLOT1(n) virtual void _v##n() = 0;
#define VSLOT5(n) VSLOT1(n##_0) VSLOT1(n##_1) VSLOT1(n##_2) VSLOT1(n##_3) VSLOT1(n##_4)
#define VSLOT10(n) VSLOT5(n##a) VSLOT5(n##b)
#define VSLOT50(n) VSLOT10(n##0) VSLOT10(n##1) VSLOT10(n##2) VSLOT10(n##3) VSLOT10(n##4)

// Fixed-size POD copy blocks for CParticleOperatorDefinition::InitParams
struct SOpCopy132 { u8 m_data[0x84]; };
struct SOpTarget78_132 { u8 _pad00[0x78]; SOpCopy132 m_data; };

struct SOpCopy136 { u8 m_data[0x88]; };
struct SOpTarget78_136 { u8 _pad00[0x78]; SOpCopy136 m_data; };
struct SOpTarget70_136 { u8 _pad00[0x70]; SOpCopy136 m_data; };

struct SOpCopy140 { u8 m_data[0x8c]; };
struct SOpTarget70_140 { u8 _pad00[0x70]; SOpCopy140 m_data; };

struct SOpCopy148 { u8 m_data[0x94]; };
struct SOpTarget78_148 { u8 _pad00[0x78]; SOpCopy148 m_data; };

struct SOpCopy164 { u8 m_data[0xa4]; };
struct SOpTarget70_164 { u8 _pad00[0x70]; SOpCopy164 m_data; };

struct SOpCopy168 { u8 m_data[0xa8]; };
struct SOpTarget70_168 { u8 _pad00[0x70]; SOpCopy168 m_data; };

struct SOpCopy172 { u8 m_data[0xac]; };
struct SOpTarget78_172 { u8 _pad00[0x78]; SOpCopy172 m_data; };
struct SOpTarget70_172 { u8 _pad00[0x70]; SOpCopy172 m_data; };

struct SOpCopy808 { u8 m_data[0x328]; };
struct SOpTargetB0_808 { u8 _pad00[0xb0]; SOpCopy808 m_data; };

// Field-by-field parameter layouts for CParticleOperatorDefinition::InitParams
struct SOpFieldsU7 { u32 f[7]; };
struct SOpTarget78_U7 { u8 _pad00[0x78]; u32 f[7]; };

struct SOpFieldsU7B2 { u32 f[7]; u8 b0, b1; };
struct SOpTarget78_U7B2 { u8 _pad00[0x78]; u32 f[7]; u8 b0, b1; };

struct SOpFieldsU7B3 { u32 f[7]; u8 b0, b1, b2; };
struct SOpTarget78_U7B3 { u8 _pad00[0x78]; u32 f[7]; u8 b0, b1, b2; };

struct SOpFieldsU9B1 { u32 f[9]; u8 b0; };
struct SOpTarget78_U9B1 { u8 _pad00[0x78]; u32 f[9]; u8 b0; };
struct SOpTarget70_U9B1 { u8 _pad00[0x70]; u32 f[9]; u8 b0; };

struct SOpFieldsU9B2 { u32 f[9]; u8 b0, b1; };
struct SOpTarget78_U9B2 { u8 _pad00[0x78]; u32 f[9]; u8 b0, b1; };

struct SOpFieldsU1B2U9 { u32 f0; u8 b0, b1; u16 _pad6; u32 f[9]; };
struct SOpTarget78_U1B2U9 { u8 _pad00[0x78]; u32 f0; u8 b0, b1; u16 _pad6; u32 f[9]; };

struct SOpFieldsU10 { u32 f[10]; };
struct SOpTarget70_U10 { u8 _pad00[0x70]; u32 f[10]; };

struct SOpFieldsU8B1U1 { u32 f[8]; u8 b0; u8 _p[3]; u32 f9; };
struct SOpTarget70_U8B1U1 { u8 _pad00[0x70]; u32 f[8]; u8 b0; u8 _p[3]; u32 f9; };

struct SOpFieldsU11B2 { u32 f[11]; u8 b0, b1; };
struct SOpTarget70_U11B2 { u8 _pad00[0x70]; u32 f[11]; u8 b0, b1; };

struct SOpFieldsU11B4 { u32 f[11]; u8 b0, b1, b2, b3; };
struct SOpTarget70_U11B4 { u8 _pad00[0x70]; u32 f[11]; u8 b0, b1, b2, b3; };

struct SOpFieldsU12 { u32 f[12]; };
struct SOpTarget78_U12 { u8 _pad00[0x78]; u32 f[12]; };

struct SOpFieldsU13 { u32 f[13]; };
struct SOpTarget78_U13 { u8 _pad00[0x78]; u32 f[13]; };
struct SOpTarget70_U13 { u8 _pad00[0x70]; u32 f[13]; };

struct SOpFieldsU12B1U1B1 { u32 f[12]; u8 b0; u8 _p0[3]; u32 f13; u8 b1; };
struct SOpTarget78_U12B1U1B1 { u8 _pad00[0x78]; u32 f[12]; u8 b0; u8 _p0[3]; u32 f13; u8 b1; };

struct SOpFieldsU7B1U6B2 { u32 a[7]; u8 b0; u8 _p0[3]; u32 c[6]; u8 b1, b2; };
struct SOpTarget78_U7B1U6B2 { u8 _pad00[0x78]; u32 a[7]; u8 b0; u8 _p0[3]; u32 c[6]; u8 b1, b2; };

struct SOpFieldsU15 { u32 f[15]; };
struct SOpTarget78_U15 { u8 _pad00[0x78]; u32 f[15]; };

struct SOpFieldsU16 { u32 f[16]; };
struct SOpTarget70_U16 { u8 _pad00[0x70]; u32 f[16]; };

struct SOpFieldsU16B3U1 { u32 a[16]; u8 b0, b1, b2, _p; u32 c0; };
struct SOpTarget78_U16B3U1 { u8 _pad00[0x78]; u32 a[16]; u8 b0, b1, b2, _p; u32 c0; };

struct SOpFieldsU16B4U1 { u32 a[16]; u8 b0, b1, b2, b3; u32 c0; };
struct SOpTarget70_U16B4U1 { u8 _pad00[0x70]; u32 a[16]; u8 b0, b1, b2, b3; u32 c0; };

struct SOpFieldsU20B1 { u32 a[20]; u8 b0; };
struct SOpTarget78_U20B1 { u8 _pad00[0x78]; u32 a[20]; u8 b0; };

struct SOpFieldsU20B1U1 { u32 a[20]; u8 b0; u8 _p[3]; u32 c0; };
struct SOpTarget70_U20B1U1 { u8 _pad00[0x70]; u32 a[20]; u8 b0; u8 _p[3]; u32 c0; };

struct SOpFieldsU13B4U7 { u32 a[13]; u8 b0, b1, b2, b3; u32 c[7]; };
struct SOpTarget78_U13B4U7 { u8 _pad00[0x78]; u32 a[13]; u8 b0, b1, b2, b3; u32 c[7]; };

struct SOpFieldsU13B1U4B1U2 { u32 a[13]; u8 b0; u8 _p0[3]; u32 c[4]; u8 b1; u8 _p1[3]; u32 d[2]; };
struct SOpTarget70_U13B1U4B1U2 { u8 _pad00[0x70]; u32 a[13]; u8 b0; u8 _p0[3]; u32 c[4]; u8 b1; u8 _p1[3]; u32 d[2]; };

struct SOpFieldsRenderB0
{
    u32 a[4];
    u8 b0, b1; u16 _p0;
    u32 c[4];
    u8 b2, b3; u16 _p1;
    u64 q0;
    u32 d0;
    u8 b4, b5, b6;
};
struct SOpTargetB0_Render
{
    u8 _pad00[0xb0];
    u32 a[4];
    u8 b0, b1; u16 _p0;
    u32 c[4];
    u8 b2, b3; u16 _p1;
    u64 q0;
    u32 d0;
    u8 b4, b5, b6;
};

struct SOpStringSlot
{
    const char* m_pszStr;        // +0x00
    u8 _pad08[0x10];
    u64 m_nLen;                  // +0x18
};
static_assert(sizeof(SOpStringSlot) == 0x20, "SOpStringSlot size mismatch");

struct SOpFieldsStr4
{
    u32 f0;                      // +0x00
    u8 b0, b1;                   // +0x04, +0x05
    u16 _pad06;
    SOpStringSlot s[4];          // +0x08..+0x88
};
struct SOpTargetB0_Str4
{
    u8 _pad00[0xb0];
    u32 f0;                      // +0xb0
    u8 b0, b1;                   // +0xb4, +0xb5
    u16 _padb6;
    SOpStringSlot s[4];          // +0xb8..+0x138
};

struct SQStringPart
{
    u8 _pad00[0x38];
    u64 m_nHash;                 // +0x38
    char m_szVal[1];             // +0x40
};

struct SQObjectPart
{
    u32 m_nType;                 // +0x00
    s32 m_nPad;                  // +0x04
    union
    {
        SQStringPart* pString;
        void* pPtr;
        s32 nInt;
        f32 flFloat;
    } m_Val;                     // +0x08
};
static_assert(sizeof(SQObjectPart) == 0x10, "SQObjectPart size mismatch");

struct SQSharedStatePart
{
    u8 _pad00[0x4428];
    void* m_pErrHandler;         // +0x4428
    u8 _pad4430[0x08];
    s32 m_bHasError;             // +0x4438
};

struct SQVMPart
{
    u8 _pad00[0x58];
    SQObjectPart* m_pStackBase;  // +0x58
    SQSharedStatePart* m_pShared; // +0x60
};

class IEngineServerSQ
{
public:
    VSLOT50(a0) VSLOT10(a1) VSLOT10(a2) VSLOT10(a3) VSLOT5(a4) VSLOT1(a5) VSLOT1(a6) VSLOT1(a7)
    virtual const char* GetString2C0() = 0; // slot 88 = +0x2c0
    VSLOT1(b0) VSLOT1(b1)
    virtual const char* GetString2D8() = 0; // slot 91 = +0x2d8
    VSLOT50(c0) VSLOT10(c1) VSLOT10(c2) VSLOT10(c3)
    virtual const char* GetString560() = 0; // slot 172 = +0x560
    VSLOT10(d0) VSLOT10(d1) VSLOT10(d2) VSLOT10(d3)
    virtual void Notify6A8() = 0;           // slot 213 = +0x6a8
};

struct CScriptEntityPart
{
    u8 _pad00[0x2540];
    void* m_pData2540;           // +0x2540
};

struct CEntityListNodePart
{
    CEntityListNodePart* m_pNextFree; // +0x00
    void* _f08;                       // +0x08
    CEntityListNodePart* m_pNext;     // +0x10
    void* m_pPrev;                    // +0x18
};

extern "C" {
extern IEngineServerSQ* g_pEngineServerSQ;
extern s32 g_nEntityIterCount;
extern CEntityListNodePart* g_apEntityIters[];
extern s32 g_nActiveEntityNodes;
extern CEntityListNodePart* g_pEntityNodeFreeList;
extern s32 g_nEntityNodeAllocCount;

void CParticleStr_Assign(void* pDst, const char* pszSrc, u64 nLen);
void sq_pushstring(SQVMPart* v, const char* pszStr, s32 nLen);
bool sq_getentity(SQVMPart* v, CScriptEntityPart** ppEnt);
void sq_pushentity(SQVMPart* v, void* pEnt);
void Script_FuncB80E30(s32 nVal, void* pA, void* pB);
void Script_FuncB81190(s32 nVal, void* pA, void* pB, void* pC);
void Script_FuncB7E6A0(CScriptEntityPart* pEnt, bool bFlag);
void Script_FuncB67480(CScriptEntityPart* pEnt, void* pVec, void* pExtra);
void* Script_FuncB7E380(CScriptEntityPart* pEnt);
bool Script_FuncB7E360(CScriptEntityPart* pEnt);
bool Script_FuncB7E870(CScriptEntityPart* pEnt);
void* Script_FuncB68350(CScriptEntityPart* pEnt);
}

// @decomp va=0x140ac2e20 symbol=CParticleOpDef_Copy132 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy132(void* self, SOpTarget78_132* pDst, const SOpCopy132* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ac3040 symbol=CParticleOpDef_CopyU7B3 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU7B3(void* self, SOpTarget78_U7B3* pDst, const SOpFieldsU7B3* pSrc)
{
    for (s32 i = 0; i < 7; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1; pDst->b2 = pSrc->b2;
}

// @decomp va=0x140ac31d0 symbol=CParticleOpDef_CopyU7_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU7_78(void* self, SOpTarget78_U7* pDst, const SOpFieldsU7* pSrc)
{
    for (s32 i = 0; i < 7; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140ac3330 symbol=CParticleOpDef_Copy136_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy136_78(void* self, SOpTarget78_136* pDst, const SOpCopy136* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ac36b0 symbol=CParticleOpDef_Copy172_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy172_78(void* self, SOpTarget78_172* pDst, const SOpCopy172* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ac3bb0 symbol=CParticleOpDef_CopyU16B3U1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU16B3U1(void* self, SOpTarget78_U16B3U1* pDst, const SOpFieldsU16B3U1* pSrc)
{
    for (s32 i = 0; i < 16; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1; pDst->b2 = pSrc->b2;
    pDst->c0 = pSrc->c0;
}

// @decomp va=0x140ac4240 symbol=CParticleOpDef_CopyU13_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU13_78(void* self, SOpTarget78_U13* pDst, const SOpFieldsU13* pSrc)
{
    for (s32 i = 0; i < 13; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140ac4330 symbol=CParticleOpDef_CopyU12B1U1B1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU12B1U1B1(void* self, SOpTarget78_U12B1U1B1* pDst, const SOpFieldsU12B1U1B1* pSrc)
{
    for (s32 i = 0; i < 12; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0;
    pDst->f13 = pSrc->f13;
    pDst->b1 = pSrc->b1;
}

// @decomp va=0x140ac44f0 symbol=CParticleOpDef_CopyU7B1U6B2 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU7B1U6B2(void* self, SOpTarget78_U7B1U6B2* pDst, const SOpFieldsU7B1U6B2* pSrc)
{
    for (s32 i = 0; i < 7; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0;
    for (s32 i = 0; i < 6; ++i) pDst->c[i] = pSrc->c[i];
    pDst->b1 = pSrc->b1; pDst->b2 = pSrc->b2;
}

// @decomp va=0x140ac4e20 symbol=CParticleOpDef_CopyU1B2U9 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU1B2U9(void* self, SOpTarget78_U1B2U9* pDst, const SOpFieldsU1B2U9* pSrc)
{
    pDst->f0 = pSrc->f0;
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1;
    for (s32 i = 0; i < 9; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140ac4fc0 symbol=CParticleOpDef_CopyU9B2 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU9B2(void* self, SOpTarget78_U9B2* pDst, const SOpFieldsU9B2* pSrc)
{
    for (s32 i = 0; i < 9; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1;
}

// @decomp va=0x140ac5500 symbol=CParticleOpDef_CopyU12_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU12_78(void* self, SOpTarget78_U12* pDst, const SOpFieldsU12* pSrc)
{
    for (s32 i = 0; i < 12; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140ac5600 symbol=CParticleOpDef_CopyU15_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU15_78(void* self, SOpTarget78_U15* pDst, const SOpFieldsU15* pSrc)
{
    for (s32 i = 0; i < 15; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140ac6220 symbol=CParticleOpDef_CopyU20B1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU20B1(void* self, SOpTarget78_U20B1* pDst, const SOpFieldsU20B1* pSrc)
{
    for (s32 i = 0; i < 20; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0;
}

// @decomp va=0x140ac6410 symbol=CParticleOpDef_CopyU9B1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU9B1(void* self, SOpTarget78_U9B1* pDst, const SOpFieldsU9B1* pSrc)
{
    for (s32 i = 0; i < 9; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0;
}

// @decomp va=0x140ac6590 symbol=CParticleOpDef_Copy148_78 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy148_78(void* self, SOpTarget78_148* pDst, const SOpCopy148* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ac6730 symbol=CParticleOpDef_CopyU7B2 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU7B2(void* self, SOpTarget78_U7B2* pDst, const SOpFieldsU7B2* pSrc)
{
    for (s32 i = 0; i < 7; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1;
}

// @decomp va=0x140ac6af0 symbol=CParticleOpDef_CopyU13B4U7 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU13B4U7(void* self, SOpTarget78_U13B4U7* pDst, const SOpFieldsU13B4U7* pSrc)
{
    for (s32 i = 0; i < 13; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1; pDst->b2 = pSrc->b2; pDst->b3 = pSrc->b3;
    for (s32 i = 0; i < 7; ++i) pDst->c[i] = pSrc->c[i];
}

// @decomp va=0x140acd3a0 symbol=CParticleOpDef_CopyU16_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU16_70(void* self, SOpTarget70_U16* pDst, const SOpFieldsU16* pSrc)
{
    for (s32 i = 0; i < 16; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140acd560 symbol=CParticleOpDef_CopyU8B1U1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU8B1U1(void* self, SOpTarget70_U8B1U1* pDst, const SOpFieldsU8B1U1* pSrc)
{
    for (s32 i = 0; i < 8; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0;
    pDst->f9 = pSrc->f9;
}

// @decomp va=0x140acd6e0 symbol=CParticleOpDef_CopyU13_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU13_70(void* self, SOpTarget70_U13* pDst, const SOpFieldsU13* pSrc)
{
    for (s32 i = 0; i < 13; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140ae54d0 symbol=CParticleOpDef_CopyU10_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU10_70(void* self, SOpTarget70_U10* pDst, const SOpFieldsU10* pSrc)
{
    for (s32 i = 0; i < 10; ++i) pDst->f[i] = pSrc->f[i];
}

// @decomp va=0x140ae5f00 symbol=CParticleOpDef_CopyU16B4U1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU16B4U1(void* self, SOpTarget70_U16B4U1* pDst, const SOpFieldsU16B4U1* pSrc)
{
    for (s32 i = 0; i < 16; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1; pDst->b2 = pSrc->b2; pDst->b3 = pSrc->b3;
    pDst->c0 = pSrc->c0;
}

// @decomp va=0x140ae68e0 symbol=CParticleOpDef_CopyU9B1_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU9B1_70(void* self, SOpTarget70_U9B1* pDst, const SOpFieldsU9B1* pSrc)
{
    for (s32 i = 0; i < 9; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0;
}

// @decomp va=0x140ae71d0 symbol=CParticleOpDef_Copy164_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy164_70(void* self, SOpTarget70_164* pDst, const SOpCopy164* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae75a0 symbol=CParticleOpDef_Copy136_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy136_70(void* self, SOpTarget70_136* pDst, const SOpCopy136* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae7790 symbol=CParticleOpDef_CopyU11B2 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU11B2(void* self, SOpTarget70_U11B2* pDst, const SOpFieldsU11B2* pSrc)
{
    for (s32 i = 0; i < 11; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1;
}

// @decomp va=0x140ae7930 symbol=CParticleOpDef_Copy140_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy140_70(void* self, SOpTarget70_140* pDst, const SOpCopy140* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae7bb0 symbol=CParticleOpDef_Copy168_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy168_70(void* self, SOpTarget70_168* pDst, const SOpCopy168* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae7cb0 symbol=CParticleOpDef_CopyU11B4 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU11B4(void* self, SOpTarget70_U11B4* pDst, const SOpFieldsU11B4* pSrc)
{
    for (s32 i = 0; i < 11; ++i) pDst->f[i] = pSrc->f[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1; pDst->b2 = pSrc->b2; pDst->b3 = pSrc->b3;
}

// @decomp va=0x140ae7e20 symbol=CParticleOpDef_Copy172_70 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy172_70(void* self, SOpTarget70_172* pDst, const SOpCopy172* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140ae80c0 symbol=CParticleOpDef_CopyU20B1U1 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU20B1U1(void* self, SOpTarget70_U20B1U1* pDst, const SOpFieldsU20B1U1* pSrc)
{
    for (s32 i = 0; i < 20; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0;
    pDst->c0 = pSrc->c0;
}

// @decomp va=0x140ae9b80 symbol=CParticleOpDef_CopyU13B1U4B1U2 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyU13B1U4B1U2(void* self, SOpTarget70_U13B1U4B1U2* pDst, const SOpFieldsU13B1U4B1U2* pSrc)
{
    for (s32 i = 0; i < 13; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0;
    for (s32 i = 0; i < 4; ++i) pDst->c[i] = pSrc->c[i];
    pDst->b1 = pSrc->b1;
    pDst->d[0] = pSrc->d[0];
    pDst->d[1] = pSrc->d[1];
}

// @decomp va=0x140afc290 symbol=CParticleOpDef_Copy808 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_Copy808(void* self, SOpTargetB0_808* pDst, const SOpCopy808* pSrc)
{
    pDst->m_data = *pSrc;
}

// @decomp va=0x140afc6d0 symbol=CParticleOpDef_CopyRenderB0 status=cleaned name=CParticleOperatorDefinition::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void CParticleOpDef_CopyRenderB0(void* self, SOpTargetB0_Render* pDst, const SOpFieldsRenderB0* pSrc)
{
    for (s32 i = 0; i < 4; ++i) pDst->a[i] = pSrc->a[i];
    pDst->b0 = pSrc->b0; pDst->b1 = pSrc->b1;
    for (s32 i = 0; i < 4; ++i) pDst->c[i] = pSrc->c[i];
    pDst->b2 = pSrc->b2; pDst->b3 = pSrc->b3;
    pDst->q0 = pSrc->q0;
    pDst->d0 = pSrc->d0;
    pDst->b4 = pSrc->b4; pDst->b5 = pSrc->b5; pDst->b6 = pSrc->b6;
}

// @decomp va=0x140b2ee80 symbol=SQObject_Hash status=cleaned name=SQObject::Hash subsys=particles
extern "C" DECOMP_NOINLINE u64 SQObject_Hash(const SQObjectPart* pObj)
{
    switch (pObj->m_nType)
    {
    case 0x01000008u:
    case 0x05000002u:
        return (s64)pObj->m_Val.nInt;
    case 0x05000004u:
        return (s64)(s32)pObj->m_Val.flFloat;
    case 0x08000010u:
    case 0x08000400u:
        return pObj->m_Val.pString->m_nHash;
    default:
        return ((s64)pObj->m_Val.pPtr >> 3) ^ (s64)pObj->m_nPad;
    }
}

// @decomp va=0x140bcc240 symbol=CEntityList_RecycleNode status=cleaned name=CEntityList::RecycleNode subsys=particles
extern "C" DECOMP_NOINLINE void CEntityList_RecycleNode(CEntityListNodePart* pNode)
{
    if (!pNode)
        return;
    for (s32 i = 0; i < g_nEntityIterCount; ++i)
    {
        if (pNode == g_apEntityIters[i])
            g_apEntityIters[i] = pNode->m_pNext;
    }
    --g_nActiveEntityNodes;
    pNode->m_pNext = nullptr;
    pNode->m_pPrev = nullptr;
    --g_nEntityNodeAllocCount;
    pNode->m_pNextFree = g_pEntityNodeFreeList;
    g_pEntityNodeFreeList = pNode;
}

// @decomp va=0x140bc6780 symbol=SQBind_EngineNotify6A8 status=cleaned name=SQBind::EngineNotify6A8 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EngineNotify6A8(SQVMPart* v)
{
    g_pEngineServerSQ->Notify6A8();
    if (!v->m_pShared->m_bHasError)
        return 0;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc61e0 symbol=SQBind_EngineGetString560 status=cleaned name=SQBind::EngineGetString560 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EngineGetString560(SQVMPart* v)
{
    sq_pushstring(v, g_pEngineServerSQ->GetString560(), -1);
    if (!v->m_pShared->m_bHasError)
        return 1;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc6e10 symbol=SQBind_EngineGetString2C0 status=cleaned name=SQBind::EngineGetString2C0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EngineGetString2C0(SQVMPart* v)
{
    sq_pushstring(v, g_pEngineServerSQ->GetString2C0(), -1);
    if (!v->m_pShared->m_bHasError)
        return 1;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc7e70 symbol=SQBind_EngineGetString2D8 status=cleaned name=SQBind::EngineGetString2D8 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EngineGetString2D8(SQVMPart* v)
{
    sq_pushstring(v, g_pEngineServerSQ->GetString2D8(), -1);
    if (!v->m_pShared->m_bHasError)
        return 1;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc9520 symbol=SQBind_CallB80E30 status=cleaned name=SQBind::CallB80E30 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_CallB80E30(SQVMPart* v)
{
    SQObjectPart* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x05000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    Script_FuncB80E30(nVal, reinterpret_cast<u8*>(pBase) + 0x24, reinterpret_cast<u8*>(pBase) + 0x34);
    if (!v->m_pShared->m_bHasError)
        return 0;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc94c0 symbol=SQBind_CallB81190 status=cleaned name=SQBind::CallB81190 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_CallB81190(SQVMPart* v)
{
    SQObjectPart* pBase = v->m_pStackBase;
    s32 nVal = (pBase[1].m_nType == 0x05000002u) ? pBase[1].m_Val.nInt : (s32)pBase[1].m_Val.flFloat;
    Script_FuncB81190(nVal, reinterpret_cast<u8*>(pBase) + 0x24, reinterpret_cast<u8*>(pBase) + 0x34, reinterpret_cast<u8*>(pBase) + 0x44);
    if (!v->m_pShared->m_bHasError)
        return 0;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc98b0 symbol=SQBind_EntityCallB7E6A0 status=cleaned name=SQBind::EntityCallB7E6A0 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EntityCallB7E6A0(SQVMPart* v)
{
    CScriptEntityPart* pEnt;
    if (!sq_getentity(v, &pEnt))
        return -1;
    Script_FuncB7E6A0(pEnt, v->m_pStackBase[1].m_Val.nInt != 0);
    if (!v->m_pShared->m_bHasError)
        return 0;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bca350 symbol=SQBind_EntityCallB67480 status=cleaned name=SQBind::EntityCallB67480 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EntityCallB67480(SQVMPart* v)
{
    CScriptEntityPart* pEnt;
    if (!sq_getentity(v, &pEnt))
        return -1;
    Script_FuncB67480(pEnt, reinterpret_cast<u8*>(v->m_pStackBase) + 0x14, nullptr);
    if (!v->m_pShared->m_bHasError)
        return 0;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bca2f0 symbol=SQBind_EntityCallB67480WithData status=cleaned name=SQBind::EntityCallB67480WithData subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EntityCallB67480WithData(SQVMPart* v)
{
    CScriptEntityPart* pEnt;
    if (!sq_getentity(v, &pEnt))
        return -1;
    Script_FuncB67480(pEnt, reinterpret_cast<u8*>(v->m_pStackBase) + 0x14, pEnt->m_pData2540);
    if (!v->m_pShared->m_bHasError)
        return 0;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc9790 symbol=SQBind_EntityGetOwnerB7E380 status=cleaned name=SQBind::EntityGetOwnerB7E380 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EntityGetOwnerB7E380(SQVMPart* v)
{
    CScriptEntityPart* pEnt;
    if (!sq_getentity(v, &pEnt))
        return -1;
    sq_pushentity(v, Script_FuncB7E380(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc97f0 symbol=SQBind_EntityCheckB7E360 status=cleaned name=SQBind::EntityCheckB7E360 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EntityCheckB7E360(SQVMPart* v)
{
    CScriptEntityPart* pEnt;
    if (!sq_getentity(v, &pEnt))
        return -1;
    ScriptNative::PushBool(v, Script_FuncB7E360(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc9850 symbol=SQBind_EntityCheckB7E870 status=cleaned name=SQBind::EntityCheckB7E870 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EntityCheckB7E870(SQVMPart* v)
{
    CScriptEntityPart* pEnt;
    if (!sq_getentity(v, &pEnt))
        return -1;
    ScriptNative::PushBool(v, Script_FuncB7E870(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}

// @decomp va=0x140bc9e70 symbol=SQBind_EntityGetB68350 status=cleaned name=SQBind::EntityGetB68350 subsys=particles
extern "C" DECOMP_NOINLINE s32 SQBind_EntityGetB68350(SQVMPart* v)
{
    CScriptEntityPart* pEnt;
    if (!sq_getentity(v, &pEnt))
        return -1;
    sq_pushentity(v, Script_FuncB68350(pEnt));
    if (!v->m_pShared->m_bHasError)
        return 1;
    ScriptNative::PopPendingError(v->m_pShared->m_pErrHandler, v);
    return -1;
}
