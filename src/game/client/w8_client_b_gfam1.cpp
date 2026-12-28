#include "tier0/platform.h"
#pragma float_control(precise, on)

// ---------------------------------------------------------------------------
// Source Engine client script-binding and entity clone-family helpers
// ---------------------------------------------------------------------------

struct GF_SQObj { u32 type; u32 pad; union { s64 i; float f; void* p; const char* s; u64 u; }; };
struct GF_SQArg { union { s64 i; float f; void* p; const char* s; u64 u; }; u32 pad; u32 type; };
static_assert(sizeof(GF_SQObj) == 16, "GF_SQObj");
struct GF_RefObj { void** vtbl; u32 _uiRef; };
struct GF_VM { u8 pad[0x58]; GF_SQObj* m_pArgs; u8* m_pShared; u8 pad2[0x10]; int m_nTop; u8 pad3[0x0c]; GF_SQObj* m_pStack; };
struct GF_Shared { u8 pad[0x4428]; void* m_pErrState; u8 pad2[0x08]; int m_nError; };
struct GF_Str { u8 pad[0x40]; char m_sz[1]; };

extern "C" void GF_Warning(const char* fmt, ...);
extern "C" void GF_ThrowError(void* pErr, GF_VM* v);
extern "C" void* GF_SQGetEntity(GF_VM* v, GF_SQObj* o, void* pType);
extern "C" float GF_Call_8743C0(void* pEnt, float a, float b, float c, float d);
extern "C" float GF_Call_8D4770(const char* s);
extern "C" bool  GF_Call_890B80_placeholder(void* pEnt);
extern "C" void  GF_Call_1061CD0(GF_VM* v, u8 val);
extern "C" void* GF_Call_7D9330(u8* self);
extern "C" void  GF_Call_1055BF0(void* vm, void* fn, GF_SQArg* args, int nargs, void* ret, void* unk);
extern "C" const char* GF_Call_7864A0(GF_SQObj* o, const char* a, const char* b);
extern "C" void  GF_Call_5A8FB0(GF_VM* v, const char* s);
extern "C" int   GF_Call_720A20(GF_VM* v, int idx);
extern "C" void  GF_Call_1061C70(GF_VM* v, int val);
extern "C" bool  GF_Call_8CACE0(GF_VM* v, int idx, u16* out);
extern "C" u16   GF_Call_2A6480(void* tbl, u16* key);
extern "C" u16*  GF_Call_2A6900(void* tbl, u16 idx);
extern "C" void  GF_Call_923E70(void* obj);
extern "C" void  GF_Call_92B7D0(void* obj);
extern "C" void  GF_Call_8E5740(u8* self);
extern "C" void  GF_Call_119FA5C_placeholder(void);

extern void* g_pGFType_8FE;
extern void* g_pGFType_843;
extern void* g_pGFType_8F8;
extern const char g_szGFWarn_843A[];
extern const char g_szGFWarn_843B[];
struct GF_Vec3 { float x, y, z; };
extern GF_Vec3 g_GFDefVec_843;
extern float g_fGFScale_7A5A, g_fGFScale_7A5B;
struct GF_Arr7A5 { u8 pad[8]; u8* ptr; u8 pad2[0x18]; };
extern GF_Arr7A5 g_GFArr_7A5A[];
extern GF_Arr7A5 g_GFArr_7A5B[];

extern float* g_pGFGlobals_870;
extern void*  g_pGFVM_870;
extern void*  g_pGFFn_870A;
extern void*  g_pGFFn_870B;
extern const char g_szGFWarn_870A[];
extern const char g_szGFWarn_870B[];

extern float g_fGFMax_846A;
extern float g_fGFMax_846B;
extern const char g_szGFWarn_846A[];
extern const char g_szGFWarn_846B[];
struct GF_VObj { void** vtbl; };
extern GF_VObj* g_pGFObj_846A;
extern GF_VObj* g_pGFObj_846B;

extern "C" void* GF_Call_8743C0_dummy;
struct GF_BitObj { u8 pad[0x10]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 rest : 4; };
extern GF_BitObj g_GFBit_789A;
extern GF_BitObj g_GFBit_789B;
extern GF_VObj* g_pGFEngine_789;
extern int g_nGFVal_789A;
extern int g_nGFVal_789B;
extern void* g_pGFArg_789A;
extern void* g_pGFArg_789B;

static __forceinline void GF_PushObj(GF_VM* v, const GF_SQObj& val)
{
    int top = v->m_nTop;
    v->m_nTop = top + 1;
    GF_SQObj* slot = &v->m_pStack[top];
    if (slot->type & 0x8000000u)
    {
        GF_RefObj* ref = (GF_RefObj*)slot->p;
        *slot = val;
        if (--ref->_uiRef == 0)
        {
            typedef void (__fastcall* FnRel)(void*);
            (*(FnRel*)(ref->vtbl + 1))(ref);
        }
    }
    else
    {
        *slot = val;
    }
}

static __forceinline int GF_Finish(GF_VM* v, int ok)
{
    GF_Shared* sh = (GF_Shared*)v->m_pShared;
    if (!sh->m_nError)
        return ok;
    GF_ThrowError(sh->m_pErrState, v);
    return -1;
}

static __forceinline float GF_GetFloat(GF_SQObj* o)
{
    if (o->type == 0x5000004u)
        return o->f;
    return (float)(int)o->i;
}









struct GF_EntInfo { u8* m_pEntity; int m_SerialNumber; int m_pad0c; u8 pad[0x10]; };

// @decomp va=0x140846420 symbol=GF_846420 status=cleaned name=sub_140846420 subsys=client_entities
extern "C" DECOMP_NOINLINE int GF_846420(GF_VM* v)
{
    float val = GF_GetFloat(&v->m_pArgs[1]);
    if (val < 0.0f || val > g_fGFMax_846A)
    {
        GF_Warning(g_szGFWarn_846A, (double)val);
    }
    else
    {
        typedef void (__fastcall* Fn)(void*, float);
        (*(Fn*)(g_pGFObj_846A->vtbl + 0x4c0 / 8))(g_pGFObj_846A, val);
    }
    return GF_Finish(v, 0);
}

// @decomp va=0x1408464b0 symbol=GF_8464B0 status=cleaned name=sub_1408464b0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GF_8464B0(GF_VM* v)
{
    float val = GF_GetFloat(&v->m_pArgs[1]);
    if (val < 0.0f || val > g_fGFMax_846B)
    {
        GF_Warning(g_szGFWarn_846B, (double)val);
    }
    else
    {
        typedef void (__fastcall* Fn)(void*, float);
        (*(Fn*)(g_pGFObj_846B->vtbl + 0x4b8 / 8))(g_pGFObj_846B, val);
    }
    return GF_Finish(v, 0);
}







// @decomp va=0x140789e00 symbol=GF_789E00 status=cleaned name=sub_140789e00 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF_789E00(void)
{
    typedef bool (__fastcall* FnBool)(void*);
    typedef int  (__fastcall* FnInt)(void*);
    typedef void (__fastcall* FnVoid)(void*);
    if ((*(FnBool*)(g_pGFEngine_789->vtbl + 0x3a0 / 8))(g_pGFEngine_789))
    {
        if ((*(FnInt*)(g_pGFEngine_789->vtbl + 0x3d0 / 8))(g_pGFEngine_789) != 0)
            (*(FnVoid*)(g_pGFEngine_789->vtbl + 0x3d8 / 8))(g_pGFEngine_789);
    }
    GF_Call_923E70(&g_GFBit_789A);
    u8 wasSet = g_GFBit_789A.b1;
    g_GFBit_789A.b1 = 1;
    if (!wasSet)
    {
        int cur = (*(FnInt*)(g_pGFEngine_789->vtbl + 0x8b8 / 8))(g_pGFEngine_789);
        if (g_nGFVal_789A != cur)
            g_nGFVal_789A = cur;
    }
    g_GFBit_789A.b3 = 0;
    GF_Call_92B7D0(g_pGFArg_789A);
}

// @decomp va=0x14092bce0 symbol=GF_92BCE0 status=cleaned name=sub_14092bce0 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF_92BCE0(void)
{
    typedef bool (__fastcall* FnBool)(void*);
    typedef int  (__fastcall* FnInt)(void*);
    typedef void (__fastcall* FnVoid)(void*);
    if ((*(FnBool*)(g_pGFEngine_789->vtbl + 0x3a0 / 8))(g_pGFEngine_789))
    {
        if ((*(FnInt*)(g_pGFEngine_789->vtbl + 0x3d0 / 8))(g_pGFEngine_789) != 0)
            (*(FnVoid*)(g_pGFEngine_789->vtbl + 0x3d8 / 8))(g_pGFEngine_789);
    }
    GF_Call_923E70(&g_GFBit_789B);
    u8 wasSet = g_GFBit_789B.b1;
    g_GFBit_789B.b1 = 1;
    if (!wasSet)
    {
        int cur = (*(FnInt*)(g_pGFEngine_789->vtbl + 0x8b8 / 8))(g_pGFEngine_789);
        if (g_nGFVal_789B != cur)
            g_nGFVal_789B = cur;
    }
    g_GFBit_789B.b3 = 0;
    GF_Call_92B7D0(g_pGFArg_789B);
}

extern GF_EntInfo g_GFEntList[];
extern u32   g_hGFEnt_782A;
extern u32   g_hGFEnt_782B;
extern void* g_pGFFn_782A;
extern void* g_pGFFn_782B;

static __forceinline u8* GF_Resolve(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    GF_EntInfo* info = &g_GFEntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}



