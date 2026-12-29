// Client UI panels, heap/sort helpers, status effects, and misc operations (float_control precise).
#include "tier0/platform.h"
#pragma float_control(precise, on)
#include <string.h>
#include <xmmintrin.h>
#include <math.h>
#include <stdint.h>
#include <pmmintrin.h>
#include <intrin.h>
#include <ctype.h>
#include <stdlib.h>

// ===========================================================================
// ---------------------------------------------------------------------------
// Source Engine client 0-call helpers, entity filters, and handle checks
// ---------------------------------------------------------------------------

struct G0_EntInfo { u8* m_pEntity; int m_SerialNumber; int m_pad0c; u8 pad[0x10]; };
extern G0_EntInfo g_G0EntList[];

struct G0_VObj { void** vtbl; };
struct G0_ConVar { void** vtbl; u8 pad[0x64]; int m_nValue; };

extern G0_ConVar* g_pG0CVar_912;
extern u32        g_nG0Cnt_912;
extern u8*        g_pG0Arr_912;
extern u32*       g_pG0Ticks_912;

extern G0_VObj*   g_pG0Engine_789;
extern const char g_szG0Empty[];
extern const char g_szG0Key_789[];
extern G0_VObj*   g_pG0CVar_82D;
extern G0_VObj*   g_pG0Net_8DE;
extern const char g_szG0Cmd_8DE[];
extern u64        g_qG0Flag_8DE;
extern G0_VObj*   g_pG0Con_789A;
extern G0_VObj*   g_pG0Con_789B;
extern const char g_szG0Cmd_789A[];
extern const char g_szG0Cmd_789B[];
extern u32        g_nG0Off_805A, g_nG0Off_805B, g_nG0Off_805C, g_nG0Off_805D;
extern u32        g_nG0Off_868A, g_nG0Off_868B;
extern char       g_szG0Indent_8D5[0x80];
extern u8*        g_pG0Models_7BE;
extern G0_VObj*   g_pG0Sys_801;

extern "C" void G0_Call_770D70(void);





struct G0_Node903 { u16 left; u16 right; u16 parent; u16 tag; };

// @decomp va=0x1408de110 symbol=G0_8DE110 status=cleaned name=sub_1408de110 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_8DE110(void)
{
    if (!g_qG0Flag_8DE)
        return;
    typedef void (__fastcall* Fn)(void*, const char*, u8);
    (*(Fn*)(g_pG0Net_8DE->vtbl + 0xb0 / 8))(g_pG0Net_8DE, g_szG0Cmd_8DE, 1);
    G0_Call_770D70();
}


// @decomp va=0x14082d7b0 symbol=G0_82D7B0 status=cleaned name=sub_14082d7b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_82D7B0(int a, int b, int c, int d, int e)
{
    typedef void (__fastcall* Fn)(void*, int, int, int, int, int);
    (*(Fn*)(g_pG0CVar_82D->vtbl + 0x4b0 / 8))(g_pG0CVar_82D, a, b, c, d, e);
}





// @decomp va=0x140908bb0 symbol=G0_908BB0 status=cleaned name=sub_140908bb0 subsys=client_entities
extern "C" DECOMP_NOINLINE int G0_908BB0(const u8* a, const u8* b)
{
    int pa = *(const int*)(a + 0x70);
    int pb = *(const int*)(b + 0x70);
    if (pa < pb) return -1;
    if (pa > pb) return 1;
    u16 sa = *(const u16*)(a + 0x78);
    u16 sb = *(const u16*)(b + 0x78);
    if (sa < sb) return -1;
    return (sa > sb) ? 1 : 0;
}


// @decomp va=0x1407894a0 symbol=G0_7894A0 status=cleaned name=sub_1407894a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_7894A0(int val)
{
    G0_ConVar* cv = (G0_ConVar*)g_pG0Con_789A;
    if (val == cv->m_nValue)
        return;
    typedef void (__fastcall* FnSet)(void*, int);
    (*(FnSet*)(cv->vtbl + 0x80 / 8))(cv, val);
    typedef void (__fastcall* FnCmd)(void*, const char*);
    (*(FnCmd*)(g_pG0Engine_789->vtbl + 0xb8 / 8))(g_pG0Engine_789, g_szG0Cmd_789A);
}

// @decomp va=0x1407894e0 symbol=G0_7894E0 status=cleaned name=sub_1407894e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G0_7894E0(int val)
{
    G0_ConVar* cv = (G0_ConVar*)g_pG0Con_789B;
    if (val == cv->m_nValue)
        return;
    typedef void (__fastcall* FnSet)(void*, int);
    (*(FnSet*)(cv->vtbl + 0x80 / 8))(cv, val);
    typedef void (__fastcall* FnCmd)(void*, const char*);
    (*(FnCmd*)(g_pG0Engine_789->vtbl + 0xb8 / 8))(g_pG0Engine_789, g_szG0Cmd_789B);
}





extern G0_Node903* g_pG0Nodes_903A;
extern u16         g_nG0Root_903A;
extern "C" G0_Node903* G0_GetNode_9015C0(void* unused, u16 idx);

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client 2-call helpers, Squirrel bindings, and entity hooks
// ---------------------------------------------------------------------------

struct G2_SQObj { u32 type; u32 pad; union { int i; float f; void* p; const char* s; u64 u; }; };
struct G2_SQArg { union { s64 i; float f; void* p; const char* s; u64 u; }; u32 pad; u32 type; };
struct G2_Shared { u8 pad[0x4428]; void* m_pErrState; u8 pad2[0x08]; int m_nError; };
struct G2_VM { u8 pad[0x54]; int m_nBase; G2_SQObj* m_pArgs; G2_Shared* m_pShared; u8 pad2[0x10]; int m_nTop; u8 pad3[0x0c]; G2_SQObj* m_pStack; };
struct G2_Str { u8 pad[0x40]; char m_sz[1]; };
struct G2_EntInfo { u8* m_pEntity; int m_SerialNumber; int m_pad0c; u8 pad[0x10]; };

extern G2_EntInfo g_G2EntList[];
extern void*      g_pG2VM;
extern void*      g_pG2Fn_78E;
extern const char g_szG2Fmt_78E[];
extern const char g_szG2Def_78E[];
extern const char* g_G2Names_78E[];
extern int        g_nG2Max_8CA;
extern const char g_szG2Warn_8CAA[], g_szG2Warn_8CAB[], g_szG2Warn_8CAC[], g_szG2Warn_8CAD[];
extern u32        g_hG2Local_7A7;
extern const char* g_G2Table_7A7[];
extern u8         g_G2Ctx_7A7[];
extern void*      g_pG2Fn_87A;
extern u8         g_G2StrTbl_7BA[];
extern u8*        g_pG2Arr_7BA;
extern u8         g_G2Obj_7BA[];
extern int        g_nG2Max_7BA;
extern u8         g_bG2Flag_912;
extern u8         g_G2Arr_912[];
extern u8         g_G2Ctx_912[];
extern u8         g_G2Tbl_88E_0, g_G2Tbl_88E_10, g_G2Tbl_88E_18, g_G2Tbl_88E_20, g_G2Tbl_88E_28;
extern u8         g_bG2Flag_8AD;
extern u32        g_nG2A_8AD, g_nG2B_8AD;
extern u64        g_qG2Src_8AD, g_qG2Dst_8AD;
extern u8         g_G2EntArr_7A4[];
extern u8         g_G2Ctx_8B3[];
extern const char g_szG2Warn_8B3[];

extern "C" void  G2_ThrowError(void* pErr, G2_VM* v);
extern "C" void  G2_Warning(const char* fmt, ...);
extern "C" void  G2_Vsnprintf(char* dst, int n, const char* fmt, ...);
extern "C" void  G2_Call_1055BF0(void* vm, void* fn, G2_SQArg* args, int nargs, void* ret, void* unk);
extern "C" void* G2_Call_7D9330(u8* pEnt);
extern "C" void  G2_Call_621D70(u8* self);
extern "C" void  G2_Call_5A90B0(G2_VM* v, u8* pEnt);
extern "C" int   G2_Call_720A20(G2_VM* v, int idx);
extern "C" int   G2_Call_78D2D0(G2_VM* v, const char* a, u64 b, void* c);
extern "C" int   G2_Call_533710(void* tbl);
extern "C" u16   G2_Call_1B4CB0(void* tbl, const char* s, int* pIdx);
extern "C" int   G2_Call_45CDF0(void);
extern "C" int   G2_Call_45AB90(u8 a, u32 b, u32 c, u8* d, int e0, int two, void* e, u32 idx, u8* f, u8 zero);
extern "C" int   G2_Call_7FA3A0(int a, u8 b, u8 c, u8 d);
extern "C" void  G2_Call_88E8E0(u8* self);
extern "C" void  G2_Call_88E950(u8* self);
extern "C" void  G2_Call_692980(u8* self);
extern "C" int   G2_Call_790960(int flag, int val, G2_VM* v);
extern "C" int   G2_Call_7918B0(const char* s);
extern "C" void  G2_Call_45BF20(u32 a, int b, s64 c);
extern "C" int   G2_Call_7224C0(G2_VM* v, int a, int b, int c);
extern "C" void* G2_Call_4744E0(void* p, const char* name, int zero);
extern "C" void  G2_Call_C47290(void* obj, void* out);
extern "C" u64   G2_Call_FB3590(const char* s);
extern "C" void  G2_Call_7A1700(void);

static __forceinline int G2_Finish(G2_VM* v, int ok)
{
    G2_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return ok;
    G2_ThrowError(sh->m_pErrState, v);
    return -1;
}

static __forceinline int G2_GetInt(G2_SQObj* o)
{
    if (o->type == 0x5000002u)
        return o->i;
    return (int)o->f;
}

static __forceinline u8* G2_ResolvePacked(int packed)
{
    if (packed == 0xffffff)
        return nullptr;
    u32 h = ((u32)(packed * 4) & 0xffff0000u) | ((u32)packed & 0x3fffu);
    G2_EntInfo* info = &g_G2EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    u8* p = info->m_pEntity;
    return (p && p[0x90]) ? p : nullptr;
}



struct G2_Rec7BA { int id; s16 sym; s16 pad; };
struct G2_Slot8B3 { u64 key; u64 pad; u8* val; u64 pad2; };

// @decomp va=0x1408f8830 symbol=G2_8F8830 status=cleaned name=sub_1408f8830 subsys=client_entities
extern "C" DECOMP_NOINLINE int G2_8F8830(G2_VM* v)
{
    int packed = G2_GetInt(&v->m_pArgs[1]);
    G2_Call_5A90B0(v, G2_ResolvePacked(packed));
    return G2_Finish(v, 1);
}

// @decomp va=0x1407839d0 symbol=G2_7839D0 status=cleaned name=sub_1407839d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G2_7839D0(void* vm, u8* arr, u8 tag, G2_SQArg* arg)
{
    for (int i = 0; i < 8; ++i)
    {
        u8* e = arr + (s64)i * 0x18;
        if (*(int*)e != 0 && e[0x10] == tag)
        {
            if (e[0x11])
            {
                e[0x11] = 0;
            }
            else
            {
                G2_Call_7A1700();
                G2_Call_1055BF0(vm, e, arg, 1, nullptr, nullptr);
            }
        }
    }
}









// @decomp va=0x1407a76d0 symbol=G2_7A76D0 status=cleaned name=sub_1407a76d0 subsys=client_entities
extern "C" DECOMP_NOINLINE int G2_7A76D0(G2_VM* v)
{
    int val = G2_GetInt(&v->m_pArgs[1]);
    return G2_Finish(v, G2_Call_790960(0, val, v));
}


// @decomp va=0x1408adca0 symbol=G2_8ADCA0 status=cleaned name=sub_1408adca0 subsys=client_entities
extern "C" DECOMP_NOINLINE void G2_8ADCA0(void)
{
    if (!g_bG2Flag_8AD)
        return;
    G2_Call_45BF20(g_nG2A_8AD, 0, -1);
    G2_Call_45BF20(g_nG2B_8AD, 0, -1);
    g_qG2Dst_8AD = g_qG2Src_8AD;
    g_bG2Flag_8AD = 0;
}


// @decomp va=0x1408e9f40 symbol=G2_8E9F40 status=cleaned name=sub_1408e9f40 subsys=client_entities
struct G2_Out8E9 { u64 a; u32 b; u32 c; };
extern "C" DECOMP_NOINLINE G2_Out8E9* G2_8E9F40(G2_Out8E9* out, u8* self, const char* name)
{
    out->c = 0;
    out->a = 0;
    void* obj = G2_Call_4744E0(*(void**)(self + 0x4560), name, 0);
    if (obj)
        G2_Call_C47290(obj, out);
    return out;
}

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client 3-call entity, network, and Squirrel helpers
// ---------------------------------------------------------------------------

struct G3_SQObj { u32 type; u32 pad; union { int i; float f; void* p; const char* s; u64 u; }; };
struct G3_SQArg { union { s64 i; float f; void* p; const char* s; u64 u; }; u32 pad; u32 type; };
struct G3_Shared { u8 pad[0x4428]; void* m_pErrState; u8 pad2[0x08]; int m_nError; };
struct G3_VM { u8 pad[0x58]; G3_SQObj* m_pArgs; G3_Shared* m_pShared; };
struct G3_EntInfo { u8* m_pEntity; int m_SerialNumber; int m_pad0c; u8 pad[0x10]; };
struct G3_Globals { u8 pad[0x10]; int tickcount; };

extern G3_EntInfo g_G3EntList[];
extern G3_Globals* g_pG3Globals;
extern void* g_pG3VM;
extern void* g_pG3VM2;

extern void* g_pG3Tbl_87A_0, *g_pG3Tbl_87A_10, *g_pG3Tbl_87A_18, *g_pG3Tbl_87A_20, *g_pG3Tbl_87A_28;
extern u32   g_nG3Off_8DF_A, g_nG3Off_8DF_B;
extern void* g_pG3Fn_7A1A, *g_pG3Fn_7A1B;
extern const char g_szG3Empty[];
extern const char g_szG3Warn_89D_A[], g_szG3Warn_89D_B[];
extern u8    g_bG3Flag_848;
extern u8    g_G3Cb_848[];
extern void* g_pG3Fn_848;
extern const char g_szG3Warn_7A3[];
extern void* g_pG3Slots_7A3[];
extern const char g_szG3Warn_8EB_A[], g_szG3Warn_8EB_B[];
extern const char* g_pG3TypeName_8EB;
extern int   g_nG3State_914;
extern u8    g_bG3Idx_914;
extern u8    g_G3Arr_914[];

extern "C" void  G3_ThrowError(void* pErr, G3_VM* v);
extern "C" void  G3_Warning(const char* fmt, ...);
extern "C" void  G3_Call_6161B0(u8* self);
extern "C" void  G3_Call_7F12F0(u8* col);
extern "C" void* G3_Call_86BC40(u8* self);
extern "C" void* G3_Call_86BCA0(u8* self);
extern "C" void  G3_Call_7EFEA0(u8* col, void* a, void* b);
extern "C" void  G3_Call_8DE750(u8* self, void* a, void* b, void* c);
extern "C" void  G3_Call_10570A0(void* vm, G3_SQArg* out, u8 flag);
extern "C" void* G3_Call_7D9330(u8* pEnt);
extern "C" void  G3_Call_1056D80(void* vm, void* tbl, G3_SQArg* val);
extern "C" int   G3_Call_86E990(u8* pItem, u8* pOutFlag);
extern "C" void  G3_Call_889920(u8* pEnt, u8* pItem, int idx, int* pOut);
extern "C" void  G3_Call_889AF0(u8* pItem, int idx, int* pOut);
extern "C" int   G3_Call_11ADD80(const char* s);
extern "C" void  G3_Call_1055BF0(void* vm, void* fn, G3_SQArg* args, int nargs, void* ret, void* unk);
extern "C" u64   G3_Call_7BEE60(u8* self);
extern "C" int   G3_Call_8894E0(u8* pItem, u64 key, int a, int b, void* c);
extern "C" bool  G3_Call_89CB30(const char* tag, u8* self);
extern "C" int   G3_Call_89D3A0(u8* self, int a, u32 b, u8 c);
extern "C" u8*   G3_Call_3DE660(void* pFn, int size, int align);
extern "C" void  G3_Call_3DF1B0(int size);
extern "C" void* G3_Call_720DC0(G3_VM* v, int idx);
extern "C" u8*   G3_Call_FB3E00(void* tbl, const char* name);
extern "C" int   G3_Call_45CDF0(void);
extern "C" void  G3_Call_45A9D0(u8 a, int b);
extern "C" void  G3_Call_45A700(u8 a, int b);

static __forceinline int G3_Finish(G3_VM* v, int ok)
{
    G3_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return ok;
    G3_ThrowError(sh->m_pErrState, v);
    return -1;
}

static __forceinline u8* G3_Resolve(u32 h)
{
    if (h == 0xFFFFFFFFu)
        return nullptr;
    G3_EntInfo* info = &g_G3EntList[(u16)h];
    if (info->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return info->m_pEntity;
}





struct G3_Buf { u8 pad[8]; u8* data; int offset; };
struct G3_Job914 { u8* owner; void* fn; u8 bIdx; u8 zero; u16 pad12; u32 one; u32 pad18; u32 zero1c; u64 info; u64 zero28; };

// @decomp va=0x1407a1650 symbol=G3_7A1650 status=cleaned name=sub_1407a1650 subsys=client_entities
extern "C" DECOMP_NOINLINE void G3_7A1650(u8* cmd)
{
    void* fn = g_pG3Fn_7A1A;
    if (!fn)
        return;
    const char* s = (*(int*)(cmd + 4) <= 1) ? g_szG3Empty : *(const char**)(cmd + 0x418);
    bool b = (G3_Call_11ADD80(s) != 0);
    G3_SQArg arg;
    arg.i = 0;
    *(u8*)&arg.i = b;
    arg.type = 0x60000u;
    G3_Call_1055BF0(g_pG3VM, fn, &arg, 1, nullptr, nullptr);
    if (g_pG3Fn_7A1B)
        G3_Call_1055BF0(g_pG3VM2, g_pG3Fn_7A1B, nullptr, 0, nullptr, nullptr);
}



struct G3_Cmd { void* fn; u8 val; u8 pad[7]; };

// ===========================================================================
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

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client clone-family and single-call helpers
// ---------------------------------------------------------------------------

struct GF2_SQObj { u32 type; u32 pad; union { int i; float f; void* p; const char* s; u64 u; }; };
static_assert(sizeof(GF2_SQObj) == 16, "GF2_SQObj");
struct GF2_VM { u8 pad[0x58]; GF2_SQObj* m_pArgs; u8* m_pShared; };
struct GF2_Shared { u8 pad[0x4428]; void* m_pErrState; u8 pad2[0x08]; int m_nError; };
struct GF2_Str { u8 pad[0x40]; char m_sz[1]; };
struct GF2_VObj { void** vtbl; };

extern "C" void  GF2_ThrowError(void* pErr, GF2_VM* v);
extern "C" void  GF2_Warning(const char* fmt, ...);
extern "C" void  GF2_Call_869210_check(void);
extern "C" bool  GF2_Call_869210(u8* self);
extern "C" u8    GF2_Call_86B040(u8* self);
extern "C" float GF2_Call_891F60(u8* self);
extern "C" float GF2_Call_892000(u8* self);
extern "C" const char* GF2_Call_7DC230(u8* self);
extern "C" int  GF2_Call_790960(int flag, int val, GF2_VM* v);
extern "C" int  GF2_Call_7909A0(int flag, int val, GF2_VM* v);
extern "C" int  GF2_Call_8CDF20(GF2_VM* v, int a, int b, int c);
extern "C" int  GF2_Call_8CE000(GF2_VM* v, int a, int b, int c);
extern "C" const char** GF2_Call_8B3690(const char** out, const char* a, const char* b);
extern "C" const char** GF2_Call_8B3700(const char** out, const char* a, const char* b);
extern "C" void  GF2_Call_1061B50(GF2_VM* v, const char* s, int len);
extern "C" void  GF2_Call_1055BF0(void* vm, void* fn, GF2_SQObj* args, int nargs, void* ret, void* unk);
extern "C" void  GF2_Call_92DEF0(u8* self);
extern "C" void  GF2_Call_937C00(u8* self);
extern "C" float* GF2_Call_85F010(u8* self);
extern "C" bool  GF2_Call_82D8A0(int a, int b);
extern "C" void  GF2_Call_905FF0(u8* self, void* entry, int idx, int zero);

extern GF2_VObj* g_pGF2Sys_92D;
extern u8 g_bGF2Flag_7A8A, g_bGF2Flag_7A8B, g_bGF2Flag_7A8C;
extern u8 g_bGF2Flag_782A, g_bGF2Flag_782B, g_bGF2Flag_782C;
extern void* g_pGF2Fn_782A, *g_pGF2Fn_782B, *g_pGF2Fn_782C;
extern void* g_pGF2VM;
extern const char g_szGF2Warn_869A[], g_szGF2Warn_869B[], g_szGF2Warn_869C[];
extern const char g_szGF2Warn_890A[], g_szGF2Warn_890B[];
extern float g_fGF2Div_905A, g_fGF2Div_905B;
extern u32 g_nGF2Off_869A, g_nGF2Off_869B, g_nGF2Off_869C, g_nGF2Off_869D, g_nGF2Off_869E, g_nGF2Off_869F;
extern u8* g_pGF2Arr_7B0;
extern u64 g_qGF2Arr_7B1[3];
extern u64 g_GF2Bits_82D[4];
extern int* g_pGF2Mode_82D;

static __forceinline int GF2_Finish(GF2_VM* v, int ok)
{
    GF2_Shared* sh = (GF2_Shared*)v->m_pShared;
    if (!sh->m_nError)
        return ok;
    GF2_ThrowError(sh->m_pErrState, v);
    return -1;
}

static __forceinline int GF2_GetInt(GF2_SQObj* o)
{
    if (o->type == 0x5000002u)
        return (int)o->i;
    return (int)o->f;
}

struct GF2_Entry904 { u8 pad0[0x18]; int count; int pad1c; u8* ptr; };

// @decomp va=0x14092dff0 symbol=CDatacenterListPanel_vfunc110 status=cleaned name=CDatacenterListPanel::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void CDatacenterListPanel_vfunc110(u8* self, int code)
{
    if (code != 0x6c)
        return;
    int x, y;
    typedef void (__fastcall* FnPos)(void*, int*, int*);
    (*(FnPos*)(g_pGF2Sys_92D->vtbl + 0x40 / 8))(g_pGF2Sys_92D, &x, &y);
    int row, col;
    typedef void (__fastcall* FnHit)(void*, int, int, int*, int*);
    (*(FnHit*)(*(void***)self + 0x930 / 8))(self, x, y, &row, &col);
    if (row != -1)
    {
        typedef int (__fastcall* FnGet)(void*, int);
        int id = (*(FnGet*)(*(void***)self + 0x830 / 8))(self, row);
        typedef void (__fastcall* FnSel)(void*, int);
        (*(FnSel*)(*(void***)self + 0x910 / 8))(self, id);
        GF2_Call_92DEF0(self);
    }
}

// @decomp va=0x140937d20 symbol=CCommunityList_vfunc111 status=cleaned name=CCommunityList::vfunc_111 subsys=client_entities
extern "C" DECOMP_NOINLINE void CCommunityList_vfunc111(u8* self, int code)
{
    if (code != 0x6c)
        return;
    int x, y;
    typedef void (__fastcall* FnPos)(void*, int*, int*);
    (*(FnPos*)(g_pGF2Sys_92D->vtbl + 0x40 / 8))(g_pGF2Sys_92D, &x, &y);
    int row, col;
    typedef void (__fastcall* FnHit)(void*, int, int, int*, int*);
    (*(FnHit*)(*(void***)self + 0x930 / 8))(self, x, y, &row, &col);
    if (row != -1)
    {
        typedef int (__fastcall* FnGet)(void*, int);
        int id = (*(FnGet*)(*(void***)self + 0x830 / 8))(self, row);
        typedef void (__fastcall* FnSel)(void*, int);
        (*(FnSel*)(*(void***)self + 0x910 / 8))(self, id);
        GF2_Call_937C00(self);
    }
}



// @decomp va=0x140869120 symbol=GF2_869120 status=cleaned name=sub_140869120 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_869120(u8* self, float val)
{
    if (!GF2_Call_869210(self))
    {
        GF2_Warning(g_szGF2Warn_869A);
        return;
    }
    *(float*)(self + 0x3b18) = val;
}

// @decomp va=0x140869170 symbol=GF2_869170 status=cleaned name=sub_140869170 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_869170(u8* self, float val)
{
    if (!GF2_Call_869210(self))
    {
        GF2_Warning(g_szGF2Warn_869B);
        return;
    }
    *(float*)(self + 0x3b1c) = val;
}

// @decomp va=0x1408691c0 symbol=GF2_8691C0 status=cleaned name=sub_1408691c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_8691C0(u8* self, float val)
{
    if (!GF2_Call_869210(self))
    {
        GF2_Warning(g_szGF2Warn_869C);
        return;
    }
    *(float*)(self + 0x3b20) = val;
}






// @decomp va=0x1407829a0 symbol=GF2_7829A0 status=cleaned name=sub_1407829a0 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_7829A0(void)
{
    if (!g_bGF2Flag_782A && g_pGF2Fn_782A)
        GF2_Call_1055BF0(g_pGF2VM, g_pGF2Fn_782A, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x1407829e0 symbol=GF2_7829E0 status=cleaned name=sub_1407829e0 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_7829E0(void)
{
    if (!g_bGF2Flag_782B && g_pGF2Fn_782B)
        GF2_Call_1055BF0(g_pGF2VM, g_pGF2Fn_782B, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x140782a20 symbol=GF2_782A20 status=cleaned name=sub_140782a20 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_782A20(void)
{
    if (!g_bGF2Flag_782C && g_pGF2Fn_782C)
        GF2_Call_1055BF0(g_pGF2VM, g_pGF2Fn_782C, nullptr, 0, nullptr, nullptr);
}

// @decomp va=0x1407a7730 symbol=GF2_7A7730 status=cleaned name=sub_1407a7730 subsys=client_entities
extern "C" DECOMP_NOINLINE int GF2_7A7730(GF2_VM* v)
{
    int val = GF2_GetInt(&v->m_pArgs[1]);
    return GF2_Finish(v, GF2_Call_790960(1, val, v));
}

// @decomp va=0x1407a7790 symbol=GF2_7A7790 status=cleaned name=sub_1407a7790 subsys=client_entities
extern "C" DECOMP_NOINLINE int GF2_7A7790(GF2_VM* v)
{
    int val = GF2_GetInt(&v->m_pArgs[1]);
    return GF2_Finish(v, GF2_Call_790960(2, val, v));
}

// @decomp va=0x14086afa0 symbol=GF2_86AFA0 status=cleaned name=sub_14086afa0 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_86AFA0(u8* self)
{
    self[0x1bf0] = 1;
    self[0x2695] = GF2_Call_86B040(self);
    u8 active = (self[0x2824] || self[0x2604]) ? 1 : 0;
    if (self[0x32d1] != active)
    {
        self[0x32d1] = active;
        self[0x32d3] = 1;
    }
}

// @decomp va=0x14086aff0 symbol=GF2_86AFF0 status=cleaned name=sub_14086aff0 subsys=client_entities
extern "C" DECOMP_NOINLINE void GF2_86AFF0(u8* self)
{
    self[0x1bf0] = 0;
    self[0x2695] = GF2_Call_86B040(self);
    u8 active = (self[0x2824] || self[0x2604]) ? 1 : 0;
    if (self[0x32d1] != active)
    {
        self[0x32d1] = active;
        self[0x32d3] = 1;
    }
}



// @decomp va=0x1407a6dc0 symbol=GF2_7A6DC0 status=cleaned name=sub_1407a6dc0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GF2_7A6DC0(GF2_VM* v, int a, int b)
{
    return GF2_Finish(v, GF2_Call_8CDF20(v, a, b, 0));
}

// @decomp va=0x1407a6e00 symbol=GF2_7A6E00 status=cleaned name=sub_1407a6e00 subsys=client_entities
extern "C" DECOMP_NOINLINE int GF2_7A6E00(GF2_VM* v, int a, int b)
{
    return GF2_Finish(v, GF2_Call_8CE000(v, a, b, 0));
}




// @decomp va=0x1407b0cf0 symbol=GF2_7B0CF0 status=cleaned name=sub_1407b0cf0 subsys=client_entities
extern "C" DECOMP_NOINLINE int GF2_7B0CF0(GF2_VM* v)
{
    g_pGF2Arr_7B0[0xa19] = (v->m_pArgs[1].i != 0);
    return GF2_Finish(v, 0);
}

// ===========================================================================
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

// ===========================================================================
#pragma float_control(precise, on)
// ---------------------------------------------------------------------------
// Source Engine client pure leaf algorithms (heap, median, copy, entity list)
// ---------------------------------------------------------------------------

struct LA_Elem64 { u8 data[64]; };
struct LA_Elem16 { u64 a; int key; int b; };
struct LA_Elem16F { u32 id; u32 idx; u64 pad; };
struct LA_Key16 { u32 pad[3]; float score; };
struct LA_Elem24 { u64 a; u32 b; u32 c; u32 d; float score; };

typedef bool (__fastcall* LA_Less64Fn)(const LA_Elem64*, const LA_Elem64*);

// @decomp va=0x1407b75f0 symbol=Heap_Adjust64_7B75F0 status=cleaned name=sub_1407b75f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void Heap_Adjust64_7B75F0(LA_Elem64* first, s64 hole, s64 bottom, const LA_Elem64* val, LA_Less64Fn pred)
{
    s64 top = hole;
    s64 idx = hole;
    const s64 maxNonLeaf = (bottom - 1) >> 1;
    while (idx < maxNonLeaf)
    {
        idx = idx * 2 + 2;
        if (pred(first + idx, first + idx - 1))
            --idx;
        first[hole] = first[idx];
        hole = idx;
    }
    if (idx == maxNonLeaf && (bottom & 1) == 0)
    {
        first[hole] = first[bottom - 1];
        hole = bottom - 1;
    }
    for (s64 parent = (hole - 1) >> 1; top < hole && pred(first + parent, val); parent = (hole - 1) >> 1)
    {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = *val;
}

static __forceinline void LA_Swap16(LA_Elem16* a, LA_Elem16* b)
{
    LA_Elem16 t = *a;
    *a = *b;
    *b = t;
}

static __forceinline void LA_Med3_16(LA_Elem16* first, LA_Elem16* mid, LA_Elem16* last)
{
    if (mid->key < first->key)
        LA_Swap16(first, mid);
    if (last->key < mid->key)
    {
        LA_Swap16(mid, last);
        if (mid->key < first->key)
            LA_Swap16(first, mid);
    }
}


static __forceinline void LA_Assign24(LA_Elem24* dst, const LA_Elem24* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->score = src->score;
}

static __forceinline bool LA_Less16F(const LA_Elem16F* a, const LA_Elem16F* b, const LA_Key16* keys)
{
    return keys[a->idx].score > keys[b->idx].score;
}



struct LA_EntInfo
{
    void*       m_pEntity;      // +0x00
    int         m_SerialNumber; // +0x08
    int         m_pad0c;
    LA_EntInfo* m_pPrev;        // +0x10
    LA_EntInfo* m_pNext;        // +0x18
};

struct LA_EntInfoList
{
    LA_EntInfo* m_pHead;        // +0x00
    LA_EntInfo* m_pTail;        // +0x08
};

struct LA_EntListObj
{
    void*          vtbl;
    LA_EntInfo     m_EntPtrArray[0x10000]; // +0x08 .. +0x200008
    LA_EntInfoList m_activeList;           // +0x200008
    LA_EntInfoList m_freeNonNetworkable;   // +0x200018
};

static __forceinline void LA_Unlink(LA_EntInfoList* list, LA_EntInfo* pInfo)
{
    if (pInfo->m_pPrev != pInfo)
    {
        if (pInfo->m_pPrev)
            pInfo->m_pPrev->m_pNext = pInfo->m_pNext;
        else
            list->m_pHead = pInfo->m_pNext;

        if (pInfo->m_pNext)
            pInfo->m_pNext->m_pPrev = pInfo->m_pPrev;
        else
            list->m_pTail = pInfo->m_pPrev;

        pInfo->m_pNext = pInfo;
        pInfo->m_pPrev = pInfo;
    }
}


struct LA_Pair { u8 a; u8 b; };
struct LA_Vec16 { u8 b[16]; };
struct LA_BigState
{
    LA_Pair arr0[256];
    LA_Pair arr1[256];
    LA_Pair arr2[256];
    u32     vals[5];
    u32     pad614;
    u8      tail[0x40];
};


struct LA_BigState2
{
    LA_Pair  arr0[256];
    LA_Pair  arr1[256];
    LA_Pair  arr2[256];
    u32      vals[5];
    u32      pad614;
    LA_Vec16 tail[4];
};

extern float* g_pLAGlobals;

static __forceinline u8* LA_ResolveHandle(u32 h)
{
    extern LA_EntInfo g_LAEntList[];
    if (h == 0xFFFFFFFFu)
        return nullptr;
    LA_EntInfo* pInfo = &g_LAEntList[(u16)h];
    if (pInfo->m_SerialNumber != (int)(h >> 16))
        return nullptr;
    return (u8*)pInfo->m_pEntity;
}


extern u8* g_pLAStateFlagArr;
extern int* g_pLAStateTypeArr;
extern "C" bool LA_IsSameTeam(int t1, int t2);


static __forceinline int LA_MaxAxis(const float v[3])
{
    if (v[0] > v[1])
        return (v[0] > v[2]) ? 0 : 2;
    return (v[1] > v[2]) ? 1 : 2;
}


struct LA_StrEntry
{
    const char* m_pName;    // +0x00
    void**      m_ppItems;  // +0x08
    u64         m_pad10[2]; // +0x10..+0x1f
    int         m_nCount;   // +0x20
    int         m_pad24;
};

struct LA_StrTable
{
    LA_StrEntry* m_pMemory; // +0x00
    u64          m_pad08[2];
    int          m_Size;    // +0x18
};

struct LA_VObj { void* vtbl; };
extern u8 g_bLATableInit;
extern LA_StrTable g_LATable;
extern LA_VObj* g_pLARandom;

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 2 (Wave 8)

// ---------------------------------------------------------------------------
// Source Engine client queue, sync, settings, sort, Squirrel & overlay helpers
// ---------------------------------------------------------------------------

struct T2_ConVar { u8 pad[0x6c]; s32 m_nValue; };
struct T2_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T2_SQObj { u32 type; u32 pad; union { u64 u; void* p; }; };
struct T2_VM { u8 pad[0x58]; T2_SQObj* m_pArgs; T2_Shared* m_pShared; u8 pad2[0x10]; s32 m_nStackBase; u8 pad3[0xc]; T2_SQObj* m_pStack; };
struct T2_AllocVtbl { u8 pad[8]; void* (*Alloc)(void*, s64); };
struct T2_Alloc { T2_AllocVtbl* vtbl; };
struct T2_Item { u32 id; u32 seq; };
struct T2_Slot { s32 id; s32 state; u8 pad[0x38]; u8 cs[0x28]; u8 tail[0x1d8]; };
static_assert(sizeof(T2_Slot) == 0x240, "T2_Slot");

extern u32       g_nT2QueueCount;
extern T2_Item   g_T2Queue[];
extern T2_ConVar* g_pT2QueueMax;
extern u32       g_T2Handles[];
extern T2_Slot   g_T2Slots[];
extern const char* g_pT2BoolTypeName;
extern void*     g_pT2SettingCtx;
extern void*     g_pT2PanelMgr;
extern T2_Alloc* g_pT2Alloc;
extern const __m128 g_T2One;
extern u32       g_nT2Off_85A;
extern u32       g_nT2Off_85B;
extern u32       g_nT2Off_85C;
extern void*     g_pT2Overlay;

extern "C" void T2_9125F0(u8* p);
extern "C" void T2_912780(void);
extern "C" void __declspec(dllimport) T2_EnterCS(void* cs);
extern "C" void __declspec(dllimport) T2_LeaveCS(void* cs);
extern "C" void T2_8ACD80(T2_Slot* slot);
extern "C" void* T2_7861B0(void* obj);
extern "C" void T2_47FA30(u8* dst, const char* src, s64 len);
extern "C" u8*  T2_FB3E00(void* tbl, const char* name);
extern "C" void T2_Warning(const char* fmt, ...);
extern "C" s32  T2_466D30(const void* a, const void* b);
extern "C" void* T2_4847A0(void);
extern "C" void T2_487680(void* a, void* b, const char* c);
extern "C" void T2_SQPushStr(T2_VM* v, const char* s, s32 len);
extern "C" void T2_SQThrow(void* err, T2_VM* v);
extern "C" void* T2_98E380(void* mgr, void* key);
extern "C" void* T2_72C760(void);
extern "C" void T2_72F880(void* p);
extern "C" T2_Alloc* T2_CreateAlloc(void);
extern "C" void T2_925400(void* obj);
extern "C" void T2_722880(void* a, void* b, void* c, s32 d, s32 e, void* f, s32 g, s32 h);
extern "C" void T2_7221C0(void* a, void* b, void* c, s32 d, float e);
extern "C" bool T2_88B250(void* a, void* b, float* out);


// @decomp va=0x1408ad4b0 symbol=T2_8AD4B0 status=cleaned name=sub_1408ad4b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T2_8AD4B0(u64 base, u64 start, u64 count)
{
    for (u64 i = 0; i != count; ++i)
    {
        s32 h = (s32)g_T2Handles[(base + start + i) & 0x3fffu];
        T2_Slot* s = &g_T2Slots[h & 0x1fff];
        if (s->id == h && s->state == 1)
        {
            T2_EnterCS(s->cs);
            if (s->id == h && s->state == 1)
            {
                T2_8ACD80(s);
                s->state = 2;
            }
            T2_LeaveCS(s->cs);
        }
    }
}






// @decomp va=0x140787260 symbol=T2_787260 status=cleaned name=sub_140787260 subsys=client_entities
extern "C" DECOMP_NOINLINE void* T2_787260(void* obj)
{
    u8* p = (u8*)T2_7861B0(obj);
    if (!p)
    {
        T2_Warning("Argument is not a panel");
        return nullptr;
    }
    void* key = *(void**)(p + 0x238);
    if (!key)
        return nullptr;
    u8* r = (u8*)T2_98E380(g_pT2PanelMgr, key);
    if (!r)
        return nullptr;
    return *(void**)(r + 0x30);
}

// @decomp va=0x140849100 symbol=T2_849100 status=cleaned name=sub_140849100 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T2_849100(T2_VM* v)
{
    T2_72F880(T2_72C760());
    T2_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 0;
    T2_SQThrow(sh->m_pErr, v);
    return -1;
}






// @decomp va=0x140905a40 symbol=T2_905A40 status=cleaned name=sub_140905a40 subsys=client_entities
extern "C" DECOMP_NOINLINE float T2_905A40(void* a, void* b)
{
    float out;
    if (T2_88B250(a, b, &out))
        return out;
    return 0.0f;
}


// @decomp va=0x1408cebd0 symbol=T2_8CEBD0 status=cleaned name=sub_1408cebd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T2_8CEBD0(float a, float b, const char* text)
{
    if (!g_pT2Overlay)
        return;
    typedef void (__fastcall* Fn)(void*, float, float, float, s32, s32, s32, s32, const char*, s32);
    (*(Fn*)(*(u8**)g_pT2Overlay + 0x58))(g_pT2Overlay, a, b, 0.02046f, 0xff, 0xff, 0xff, 0xff, text, 0);
}

// ===========================================================================
#pragma float_control(precise, on)
// w8_client_b_t3.cpp — Upper client_entities helpers (batch t3)


struct T3_Vec3
{
    float x, y, z;
};

#pragma pack(push, 1)
struct T3_Entity
{
    u8 pad0[0x510];
    s32 m_i510;
    u8 pad1[0x4ec];
    float m_fA00;
    u8 pad2[0x1c];
    float m_fA20;
    float m_fA24;
    u8 pad3[0x24];
    float m_fA4C;
    float m_fA50;
    u8 pad4[0x9f0];
    s32 m_i1444;
    u8 pad5[0x68];
    float m_f14B0;
    u8 pad6[0x30];
    float m_f14E4[1];
    u8 pad7[0x674];
    s32 m_i1B5C;
    u8 pad8[0x25];
    u8 m_b1B85;
    u8 pad9[0x51e];
    float m_f20A4;
    float m_f20A8;
    float m_f20AC;
    u8 pad10[0xc];
    float m_f20BC;
    float m_f20C0;
    float m_f20C4;
    u8 pad11[0xd4];
    s32 m_i219C;
    u8 pad12[0x4];
    s32 m_i21A4;
    u8 pad13[0x98];
    u8 *m_p2240;
};
#pragma pack(pop)

// @decomp va=0x140905200 symbol=T3_905200 status=cleaned name=T3_905200 subsys=client_entities
extern "C" float T3_905200(void *self)
{
    float denom = (float)(*(s32 *)((u8 *)self + 0x510));
    typedef bool (*Fn)(void *);
    if ((*(Fn **)((u8 *)self))[0x4b8 / 8](self) && denom > 0.0f)
    {
        return (float)(u32)(*(s32 *)((u8 *)self + 0x21a4)) / denom;
    }
    return 0.0f;
}

// @decomp va=0x140905130 symbol=T3_905130 status=cleaned name=T3_905130 subsys=client_entities
extern "C" T3_Vec3 T3_905130(void *self)
{
    typedef T3_Vec3 *(*Fn)(void *, T3_Vec3 *);
    T3_Vec3 tmp;
    return *(*(Fn **)((u8 *)self))[0x648 / 8](self, &tmp);
}

struct T3_AlignJob
{
    void (*fn)(void *, float, float, float);
    void *ctx;
    float a;
    float b;
    float c;
    u32 pad;
};

// @decomp va=0x1407b4f00 symbol=T3_7B4F00 status=cleaned name=T3_7B4F00 subsys=client_entities
extern "C" u8 *T3_7B4F00(u8 *raw)
{
    u32 mis = (u32)(uintptr_t)raw;
    mis = (u32)(-(s32)mis) & 7u;
    T3_AlignJob *job = (T3_AlignJob *)(raw + mis);
    job->fn(job->ctx, job->a, job->b, job->c);
    return (u8 *)(job + 1);
}

// @decomp va=0x140905360 symbol=T3_905360 status=cleaned name=T3_905360 subsys=client_entities
extern "C" float T3_905360(void *self)
{
    if (self)
    {
        typedef void *(*Fn)(void *);
        void *sub = (*(Fn **)((u8 *)self))[0x548 / 8](self);
        if (sub)
            return (float)(*(s32 *)((u8 *)sub + 0x1690));
    }
    return 0.0f;
}

// @decomp va=0x14087a280 symbol=T3_87A280 status=cleaned name=T3_87A280 subsys=client_entities
extern "C" float T3_87A280(void *self)
{
    typedef bool (*Fn)(void *);
    if (!(*(Fn **)((u8 *)self))[0x520 / 8](self))
        return 0.0f;
    return *(float *)((u8 *)self + 0xa00);
}

extern "C" void T3_61E8E0(void *p);

// @decomp va=0x14088abf0 symbol=T3_88ABF0 status=cleaned name=T3_88ABF0 subsys=client_entities
extern "C" void T3_88ABF0(u8 *self)
{
    typedef void (*Fn)(void *, float);
    void *base = self - 0x18;
    (*(Fn **)((u8 *)base))[0x3a0 / 8](base, -1293.0f);
    T3_61E8E0(self);
}

// @decomp va=0x140905040 symbol=T3_905040 status=cleaned name=T3_905040 subsys=client_entities
extern "C" T3_Vec3 T3_905040(u8 *self)
{
    typedef T3_Vec3 *(*Fn)(void *);
    void *sub = self + 0x10;
    return *(*(Fn **)((u8 *)sub))[0x10 / 8](sub);
}

extern "C" bool T3_7F16F0(void *self);
extern "C" const float *T3_7EF950(void *self, float *outMat);


extern "C" void T3_8DDB70(const char *fmt, ...);
extern "C" void T3_42AFD0(const T3_Vec3 *in, const T3_Vec3 *axis, float radians, T3_Vec3 *out);


extern "C" float T3_856E50(void *self);
extern "C" void T3_857980(T3_Vec3 *out, void *self);


struct T3_EntSlot
{
    void *ent;
    u32 serial;
    u32 pad0;
    u32 pad1;
    u8 pad2[0x10];
};

extern T3_EntSlot g_T3_EntList[];
extern "C" void T3_A61020(void *a, void **outEnt, void *outExtra);
extern "C" s32 T3_A5A6A0(void *ent);


struct T3_TraceParams
{
    u8 pad0[0x10];
    T3_Vec3 start;
    float pad1;
    T3_Vec3 end;
    u8 pad2[0x34];
    void *ent;
    u8 pad3[0x110];
};

extern "C" bool T3_84BE90(T3_TraceParams *p);

// @decomp va=0x1408ba680 symbol=T3_8BA680 status=cleaned name=T3_8BA680 subsys=client_entities
extern "C" bool T3_8BA680(void *ent, const T3_Vec3 *end, const T3_Vec3 *start)
{
    if (!ent)
    {
        T3_8DDB70("Must have a valid entity to check pass through direction\n");
        return false;
    }
    T3_TraceParams p;
    p.end.x = end->x;
    p.end.y = end->y;
    p.end.z = end->z;
    p.start.x = start->x;
    p.start.y = start->y;
    p.start.z = start->z;
    p.pad1 = 0.0f;
    p.ent = ent;
    return T3_84BE90(&p);
}

struct T3_Globals
{
    u8 pad0[0x10];
    float curtime;
};

extern T3_Globals *g_pT3Globals;
extern "C" void T3_7D7290(void *self, float t, s32 flags);

// @decomp va=0x14089b310 symbol=T3_89B310 status=cleaned name=T3_89B310 subsys=client_entities
extern "C" void T3_89B310(u8 *self)
{
    float dt = g_pT3Globals->curtime - *(float *)(self + 0xa4c);
    float v = dt * *(float *)(self + 0xa20) + *(float *)(self + 0xa24);
    float maxv = *(float *)(self + 0xa50);
    *(float *)(self + 0xa24) = v;
    if (v > maxv && maxv > 0.0f)
    {
        *(float *)(self + 0xa24) = fmodf(v, maxv);
    }
    T3_7D7290(self, g_pT3Globals->curtime, 0);
    *(float *)(self + 0xa4c) = g_pT3Globals->curtime;
}

struct T3_HandleSlot
{
    void *ptr;
    u8 pad[0x20];
};

extern T3_HandleSlot g_T3_Handles[];
extern void *(*g_pT3_FindField)(void *ctx, void *name, s32 a, u8 b);
extern "C" bool T3_937EF0(void *self);


struct T3_Proxy
{
    u8 pad[0x8];
    u8 *ent;
    s32 idx;
};

extern "C" void T3_7D7E40(u8 *ent, s32 mask);

// @decomp va=0x1407bfcf0 symbol=T3_7BFCF0 status=cleaned name=T3_7BFCF0 subsys=client_entities
extern "C" void T3_7BFCF0(T3_Proxy *self, float val)
{
    float old = *(float *)(self->ent + (s64)self->idx * 4 + 0x14e4);
    if (old == val)
        return;
    if (old == 0.0f || val == 0.0f)
    {
        T3_7D7E40(self->ent, 0x10);
    }
    *(float *)(self->ent + (s64)self->idx * 4 + 0x14e4) = val;
    if (*(u8 *)(self->ent + 0xee8) == 0)
    {
        T3_7D7E40(self->ent, 8);
    }
}
#pragma float_control(precise, off)

extern u32 g_T3_FovOff;
extern "C" float T3_860F40(u8 *self);


extern "C" float T3_8610C0(u8 *self, void *out);
extern "C" float T3_683D90(u8 *self);


extern "C" float T3_891F60(u8 *self, float t);
extern "C" const char *T3_7DC230(u8 *self);

// @decomp va=0x140890bf0 symbol=T3_890BF0 status=cleaned name=T3_890BF0 subsys=client_entities
extern "C" float T3_890BF0(u8 *self)
{
    s32 state = *(s32 *)(self + 0x1444);
    if (state == 4)
        return T3_891F60(self, g_pT3Globals->curtime);
    if (state != 0)
    {
        T3_8DDB70("Mover %s is not stopped or moving to a train node\n", T3_7DC230(self));
        return 0.0f;
    }
    return *(float *)(self + 0x14b0);
}

extern "C" float T3_42FE50(void *self);


extern "C" void T3_8B1C50(void *out, void *self);
extern "C" void T3_42C5D0(const void *in, T3_Vec3 *out);

// @decomp va=0x1408b1dd0 symbol=T3_8B1DD0 status=cleaned name=T3_8B1DD0 subsys=client_entities
extern "C" T3_Vec3 *T3_8B1DD0(T3_Vec3 *out, void *self)
{
    u8 q[16];
    T3_8B1C50(q, self);
    T3_Vec3 ang;
    T3_42C5D0(q, &ang);
    out->x = ang.x;
    out->y = ang.y;
    out->z = ang.z;
    return out;
}

extern "C" float T3_A43ED0(void *ent);


extern "C" float T3_868750(void *self);
extern "C" float T3_868820(void *self);

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 6 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T6_Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad1[0x14];
    float frametime;
};
struct T6_TeamInfo
{
    u8 pad0[0xf98];
    s32 state;
    u8 pad1[0xb2c];
};
static_assert(sizeof(T6_TeamInfo) == 0x1ac8, "T6_TeamInfo");

struct T6_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T6_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T6_VM
{
    u8 pad[0x58];
    T6_SQObj* m_pArgs;
    T6_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T6_SQObj* m_pStack;
};
struct T6_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T6_EntInfo) == 0x20, "T6_EntInfo");

struct T6_NetVar
{
    s32 pad0;
    s32 pad1;
    s32 ownerIdx;
    s32 type;
    s32 offset;
    u8 pad2[0x24];
};
static_assert(sizeof(T6_NetVar) == 0x38, "T6_NetVar");

struct T6_NetBlock
{
    u8 pad0[0xa8];
    float times[1];
    u8 pad1[0x160];
};
static_assert(sizeof(T6_NetBlock) == 0x20c, "T6_NetBlock");

struct T6_BvhNode
{
    __m128 lo;
    __m128 hi;
};
static_assert(sizeof(T6_BvhNode) == 0x20, "T6_BvhNode");

struct T6_Vec3 { float x, y, z; };
struct T6_RetVal
{
    union { u8 b; s32 i; float f; u64 u; };
    u8 pad[0xa];
    s16 type;
};

extern T6_Globals* g_pT6Globals;
extern T6_TeamInfo* g_pT6Teams;
extern void* g_pT6_867_Ctx;
extern void* g_pT6_867_VM;
extern T6_BvhNode* g_pT6_BvhNodes;
extern const __m128 g_T6_AbsMask;
extern T6_EntInfo g_T6_EntList[];
extern void* g_pT6_904_Mgr;
extern const char* g_pT6_VecTypeStr;
extern const char* g_pT6_FltTypeStr;
extern T6_NetVar g_T6_NetVars[];
extern T6_NetBlock g_T6_NetBlocks[];
extern void* g_pT6_88A_Owner;
extern const char* g_pT6_StrTblA[];
extern const char* g_pT6_StrTblB[];
extern const char g_szT6_Empty[];
extern s32 g_nT6_7AB_Id;
extern void* g_pT6_Bink;

extern "C" void* T6_7D9330(u8* ent);
extern "C" void T6_1055BF0(void* vm, void* ctx, T6_SQObj* args, s32 n, T6_RetVal* out, void* extra);
extern "C" s32 T6_917D30(u8* self, s32 mode, __m128* pLo, __m128* pHi);
extern "C" void T6_912DF0(void* bits, u32 idx);
extern "C" bool T6_854090(u8* self);
extern "C" void T6_86B530(u8* self, T6_Vec3* out, const T6_Vec3* in);
extern "C" void T6_86B1F0(u8* self, T6_Vec3* out, const T6_Vec3* in);
extern "C" void* T6_7D0870(void* owner);
extern "C" s32 T6_7C84E0(void* owner, s32 act, u8* pA, s32 b);
extern "C" void T6_91E360(u8* self, s32 slot, s32 seq, float f0, float f1, bool b, float f2);
extern "C" u16 T6_B1C900(void* mgr);
extern "C" void* T6_B1C8A0(void* mgr, u16 idx);
extern "C" void* T6_903FC0(void* self, void* item, s32 a, s32 b, const T6_Vec3* v, void* p1, bool flag, void* p2);
extern "C" s32 T6_86E990(const char* name, u8* outFlag);
extern "C" void T6_8899D0(u8* ent, const char* name, s32 idx, float* out);
extern "C" void T6_889BA0(const char* name, s32 idx, float* out);
extern "C" u8* T6_FB3E00(void* tbl, const char* name);
extern "C" void T6_Warning(const char* fmt, ...);
extern "C" u8* T6_A23650(u8* self);
extern "C" T6_Vec3* T6_88D090(u8* self, T6_Vec3* out);
extern "C" const char* T6_7BEE60(void* ctx);
extern "C" s32 T6_8894E0(const char* name, const char* key, s32 a, s32 b, void* c);
extern "C" float T6_7F04A0(void* a, void* b);
extern "C" void T6_61F810(u8* self);
extern "C" void T6_620060(u8* self);
extern "C" void T6_86C220(u8* self, T6_Vec3* v, bool flag);
extern "C" void T6_61EF30(u8* self, T6_Vec3* v);
extern "C" void* T6_86BC40(u8* self);
extern "C" void* T6_86BCA0(u8* self);
extern "C" void T6_86BD70(const T6_Vec3* a, void* b, void* c);
extern "C" void T6_1061A50(T6_VM* v, const char* s, s32 len);
extern "C" void T6_1064250(T6_VM* v, s32 idx);
extern "C" T6_Vec3* T6_7715C0(T6_Vec3* out, s32 a, s32 b);
extern "C" void T6_SQThrow(void* err, T6_VM* v);
extern "C" s32 T6_8B42D0(T6_SQObj* obj, s32 val);
extern "C" float T6_2461E0(s32 id);
extern "C" s32 T6_8D4310(const char* a, const char* b);
extern "C" bool T6_88ADF0(const char* name, s32* outIdx);

static inline u8* T6_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T6_EntInfo* e = &g_T6_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T6_PushSQObj(T6_VM* v, const T6_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T6_SQObj* dst = &v->m_pStack[top];
    if (dst->type & 0x8000000u)
    {
        u8* old = (u8*)dst->p;
        *dst = obj;
        if (--(*(s32*)(old + 8)) == 0)
        {
            typedef void (__fastcall* Fn)(void*);
            (*(Fn*)(*(u8**)old + 8))(old);
        }
        return;
    }
    *dst = obj;
}





// @decomp va=0x14091e290 symbol=T6_91E290 status=cleaned name=sub_14091e290 subsys=client_entities
extern "C" DECOMP_NOINLINE void T6_91E290(u8* self, s32 slot, s32 act, float f0, float f1, bool b, float f2)
{
    void* owner = *(void**)(self + 0x1c0);
    if (owner && T6_7D0870(owner))
    {
        if (act == 0x2c || act == 0x2e)
            act = 0xf0;
    }
    if (!self[0x14c])
    {
        s32 seq = T6_7C84E0(*(void**)(self + 0x1c0), act, self + 0xe2, *(s32*)(self + 0x12c));
        if (seq > 0)
        {
            T6_91E360(self, slot, seq, f0, f1, b, f2);
            *(s32*)(self + (s64)slot * 12 + 0x154) = act;
        }
    }
}








// @decomp va=0x14086c5b0 symbol=T6_86C5B0 status=cleaned name=C_Player::vfunc_270 subsys=client_entities
extern "C" DECOMP_NOINLINE void T6_86C5B0(u8* self)
{
    T6_620060(self);
    T6_Vec3 pos = *(T6_Vec3*)(self + 0x140);
    if (self[0x2800])
        T6_86C220(self, &pos, true);
    T6_61EF30(self, &pos);
}

// @decomp va=0x14086be50 symbol=T6_86BE50 status=cleaned name=C_Player::vfunc_274 subsys=client_entities
extern "C" DECOMP_NOINLINE void T6_86BE50(u8* self)
{
    T6_Vec3 up = { 0.0f, 0.0f, 1.0f };
    T6_86BD70(&up, T6_86BCA0(self), T6_86BC40(self));
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 7 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T7_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T7_EntInfo) == 0x20, "T7_EntInfo");

struct T7_Vec3 { float x, y, z; };
struct T7_Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad1[0x30];
    float tickInterval;
};
struct T7_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T7_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T7_VM
{
    u8 pad[0x58];
    T7_SQObj* m_pArgs;
    T7_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T7_SQObj* m_pStack;
};
struct T7_CBEntry
{
    T7_SQObj fn;
    u8 b0;
    u8 b1;
    u8 pad[6];
};
static_assert(sizeof(T7_CBEntry) == 0x18, "T7_CBEntry");

struct T7_Job
{
    s32 kind;
    u32 pad0;
    void* p0;
    void* p1;
    void* p2;
    void* p3;
    float f0;
    float f1;
    s32 i0;
    s32 flag;
};

struct T7_GVarEntry
{
    void* cached;
    void* k0;
    void* k1;
};
static_assert(sizeof(T7_GVarEntry) == 0x18, "T7_GVarEntry");

struct T7_StrRec
{
    u8 pad[0x120];
};
static_assert(sizeof(T7_StrRec) == 0x120, "T7_StrRec");

extern T7_EntInfo g_T7_EntList[];
extern T7_Globals* g_pT7Globals;
extern void* g_pT7_GameUI;
extern void* g_pT7_AppA;
extern void* g_pT7_AppB;
extern u8 g_T7_PanelName[];
extern void* g_pT7_LoadingCfg;
extern u32 g_nT7_LocalPlayerHandle;
extern u8 g_T7_AsyncCS[];
extern u8 g_T7_AsyncPool[];
extern u8 g_T7_AsyncSlots[];
extern s32 g_nT7_TLS_8;
extern s32 g_nT7_TLS_9;
extern s32 g_nT7_JobCount;
extern void* g_pT7_TraceVtbl;
extern __m128 g_T7_TraceMask;
extern void* g_pT7_SQState;
extern T7_GVarEntry g_T7_GVars[];
extern T7_GVarEntry g_T7_GVarsEnd[];
extern void* g_pT7_Alloc;
extern s32 g_nT7_StrCount;
extern T7_StrRec* g_pT7_StrArr;
extern void* g_pT7_NetOwner;
extern void* g_pT7_ParticleMgr;
extern const char g_szT7_Empty[];

extern "C" s32 T7_5F4D40(u8* self, float a, s32 b, void* c, float d);
extern "C" void T7_A16380(u8* self);
extern "C" double T7_466C00(void);
extern "C" bool T7_82D9C0(u32 a, u32 b);
extern "C" T7_Vec3* T7_85F130(u8* ent);
extern "C" __declspec(dllimport) void T7_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T7_LeaveCS(void* cs);
extern "C" s32 T7_4363F0(void* pool);
extern "C" void T7_8AD590(u8* slot);
extern "C" __declspec(dllimport) u32 T7_GetCurrentThreadId(void);
extern "C" void T7_Warning(const char* fmt, ...);
extern "C" void* T7_B34650(void* tbl, const T7_SQObj* obj, void* outA, void* outB, bool flag);
extern "C" void T7_919A50(void* a, void* b, void* c);
extern "C" void T7_9190F0(s32 tid, void* a, void* b, float f0, float f1, s32 i0, bool flag, void* p0);
extern "C" void T7_919E80(s32 tid, void* a, void* b, void* c, void* d);
extern "C" void T7_9176A0(s32 tid, void* a);
extern "C" const char* T7_7DC230(u8* self);
extern "C" float T7_8920A0(u8* self, float t);
extern "C" void T7_8FE730(void* vec);
extern "C" void T7_81F070(u8* self, s32 mode);
extern "C" void T7_716530(void* tr);
extern "C" T7_SQObj* T7_105A930(T7_SQObj* out, void* vm, void* k0, void* k1);
extern "C" void* T7_462930(void);
extern "C" void T7_B34440(void* tbl, T7_SQObj* obj);
extern "C" void T7_8A31B0(void* self);
extern "C" void T7_1061A50(T7_VM* v, const char* s, s32 len);
extern "C" void T7_1064250(T7_VM* v, s32 idx);
extern "C" u8* T7_7861B0(void* obj);
extern "C" s32 T7_11ADE3C(const char* s, char** end, s32 base);
extern "C" void T7_94DD90(void* panel, float val, s32 flag);
extern "C" void T7_9ACD60(u8* menu);
extern "C" bool T7_88ADF0(const char* name, s32* outIdx);
extern "C" void T7_889920(void* owner, const char* name, s32 idx, s32* out);
extern "C" void T7_8899D0(void* owner, const char* name, s32 idx, float* out);
extern "C" const char* T7_7BEE60(void* ctx);
extern "C" s32 T7_8894E0(const char* name, const char* key, s32 a, s32 b, void* c);
extern "C" void T7_1061CD0(T7_VM* v, s32 b);
extern "C" float T7_7F4740(u8* self, float t, s32 a, s32 b);
extern "C" void* T7_B34C60(void* tbl, const char* s, s32 len);
extern "C" void T7_SQThrow(void* err, T7_VM* v);

static inline u8* T7_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T7_EntInfo* e = &g_T7_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T7_PushSQObj(T7_VM* v, const T7_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T7_SQObj* dst = &v->m_pStack[top];
    if (dst->type & 0x8000000u)
    {
        u8* old = (u8*)dst->p;
        *dst = obj;
        if (--(*(s32*)(old + 8)) == 0)
        {
            typedef void (__fastcall* Fn)(void*);
            (*(Fn*)(*(u8**)old + 8))(old);
        }
        return;
    }
    *dst = obj;
}








struct T7_NetVar { u8 pad0[0x0c]; s32 type; s32 offset; u8 pad1[0x24]; };

// @decomp va=0x140890a40 symbol=T7_890A40 status=cleaned name=sub_140890a40 subsys=client_entities
extern "C" DECOMP_NOINLINE float T7_890A40(u8* self)
{
    if (*(s32*)(self + 0x1444) != 4)
    {
        T7_Warning("Mover %s is not moving to a train node\n", T7_7DC230(self));
        return 0.0f;
    }
    if (!T7_LookupEnt(*(u32*)(self + 0x1498)))
    {
        T7_Warning("Mover %s has no train node to move to anymore\n", T7_7DC230(self));
        return 0.0f;
    }
    return (float)fabs((double)(*(float*)(self + 0x14a4) - *(float*)(self + 0x14a0))) / *(float*)(self + 0x14a8);
}

// @decomp va=0x140890ae0 symbol=T7_890AE0 status=cleaned name=sub_140890ae0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T7_890AE0(u8* self)
{
    if (*(s32*)(self + 0x1444) != 4)
    {
        T7_Warning("Mover %s is not moving to a train node\n", T7_7DC230(self));
        return 0.0f;
    }
    if (!T7_LookupEnt(*(u32*)(self + 0x1498)))
    {
        T7_Warning("Mover %s has no train node to move to anymore\n", T7_7DC230(self));
        return 0.0f;
    }
    return T7_8920A0(self, g_pT7Globals->curtime);
}

// @decomp va=0x1408909c0 symbol=T7_8909C0 status=cleaned name=sub_1408909c0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T7_8909C0(u8* self)
{
    if (*(s32*)(self + 0x1444) != 4)
    {
        T7_Warning("Mover %s is not moving to a train node\n", T7_7DC230(self));
        return 0.0f;
    }
    if (!T7_LookupEnt(*(u32*)(self + 0x1498)))
    {
        T7_Warning("Mover %s has no train node to move to anymore\n", T7_7DC230(self));
        return 0.0f;
    }
    return *(float*)(self + 0x14a4);
}







extern T7_NetVar g_T7_NetVars[];

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 8 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T8_Vec3 { float x, y, z; };
struct T8_Quat { float x, y, z, w; };
struct T8_Mat3x4 { float m[3][4]; };
struct T8_Globals
{
    u8 pad0[0x10];
    float curtime;
    u8 pad1[0xc];
    float fraction;
    u8 pad2[4];
    float frametime;
};
struct T8_ConVar { u8 pad[0x68]; float fVal; s32 iVal; };
struct T8_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T8_EntInfo) == 0x20, "T8_EntInfo");

struct T8_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T8_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T8_VM
{
    u8 pad[0x58];
    T8_SQObj* m_pArgs;
    T8_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T8_SQObj* m_pStack;
};

struct T8_DynVar
{
    u32 mask;
    float fallback;
    T8_ConVar* cvar;
};

extern T8_Globals* g_pT8Globals;
extern T8_EntInfo g_T8_EntList[];
extern float g_fT8_889;
extern T8_ConVar* g_pT8_857_Flag;
extern u32 g_nT8_857_Off;
extern T8_Vec3 g_T8_857_Zero;
extern T8_ConVar* g_pT8_857_A;
extern T8_ConVar* g_pT8_857_B;
extern T8_ConVar* g_pT8_857_C;
extern T8_ConVar* g_pT8_857_D;
extern void* g_pT8_90B_Mgr;
extern __m128 g_T8_MaskA;
extern __m128 g_T8_MaskB;
extern __m128 g_T8_MaskC;
extern u8 g_bT8_85F_Flag;
extern void* g_pT8_Engine;
extern u8* g_pT8_Ring;
extern T8_DynVar g_T8_865_Var;

extern "C" void T8_7CA870(u8* owner);
extern "C" float T8_5F99D0(u8* owner, void* mdl, s32 idx);
extern "C" T8_Vec3* T8_856C10(u8* self, T8_Vec3* out);
extern "C" void T8_42C3A0(const T8_Vec3* ang, T8_Vec3* fwd, T8_Vec3* right, T8_Vec3* up);
extern "C" void T8_42C150(const T8_Vec3* ang, T8_Vec3* fwd);
extern "C" float T8_11C57C0(float base, float exp);
extern "C" void T8_856EC0(T8_Vec3* out, u8* self, float t, float b, float c, float d, float e);
extern "C" bool T8_806CF0(u8* self, u8* pA, u8* pB, float r, T8_Vec3* pN);
extern "C" void T8_8161E0(u8* self, const T8_Vec3* delta);
extern "C" T8_Quat* T8_42CFC0(const T8_Vec3* ang, T8_Quat* out);
extern "C" void T8_42B580(const T8_Quat* q, T8_Mat3x4* out);
extern "C" void T8_858710(u8* self, T8_Vec3* out, bool flag);
extern "C" u8* T8_7D8850(u8* ent);
extern "C" void T8_A61020(void* a, void** outEnt, void** outExtra);
extern "C" s32 T8_A5A6A0(void* ent);
extern "C" void T8_SQThrow(void* err, T8_VM* v);
extern "C" void T8_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" float T8_8AF9E0(float t);
extern "C" float T8_865240(u8* self);
extern "C" void T8_A44520(u8* ent, bool a, s32 b);
extern "C" void T8_31B270(const T8_Quat* a, const T8_Vec3* b, const T8_Vec3* c, const T8_Quat* d, const T8_Vec3* e, void* f, float g);
extern "C" void T8_Warning(const char* fmt, ...);
extern "C" void T8_61F810(u8* ent);
extern "C" bool T8_864C40(u8* self, s32 idx);
extern "C" u8* T8_7D0870(u8* self);
extern "C" bool T8_861860(u8* self);
extern "C" float T8_42FF30(float a, float b);
extern "C" float T8_865D90(u8* self);
extern "C" float T8_857880(u8* self, float s, float a, float b, float c, float d, void* p);

static inline u8* T8_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T8_EntInfo* e = &g_T8_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T8_EnsureModel(u8* owner)
{
    if (!*(void**)(owner + 0x10e0))
    {
        typedef void* (__fastcall* Fn)(void*);
        if ((*(Fn*)(*(u8**)(owner + 0x10) + 0x58))(owner + 0x10))
            T8_7CA870(owner);
    }
}

static inline void T8_PushSQObj(T8_VM* v, const T8_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T8_SQObj* dst = &v->m_pStack[top];
    if (dst->type & 0x8000000u)
    {
        u8* old = (u8*)dst->p;
        *dst = obj;
        if (--(*(s32*)(old + 8)) == 0)
        {
            typedef void (__fastcall* Fn)(void*);
            (*(Fn*)(*(u8**)old + 8))(old);
        }
        return;
    }
    *dst = obj;
}

// @decomp va=0x14091fd80 symbol=T8_91FD80 status=cleaned name=sub_14091fd80 subsys=client_entities
extern "C" DECOMP_NOINLINE float T8_91FD80(u8* self)
{
    u8* owner = *(u8**)(self + 0x1c0);
    T8_EnsureModel(owner);
    if (!*(void**)(owner + 0x10e0))
        return 1.0f;
    u8* owner2 = *(u8**)(self + 0x1c0);
    s32 idx = *(s32*)(owner2 + 0xf2c);
    T8_EnsureModel(owner2);
    return T8_5F99D0(owner2, *(void**)(owner2 + 0x10e0), idx);
}

static inline T8_Vec3 T8_GetEyeAng(u8* self)
{
    typedef bool (__fastcall* Fn)(void*);
    if (self && (*(Fn*)(*(u8**)self + 0x4b8))(self) && self[0x3a92] &&
        (*(Fn*)(*(u8**)self + 0x4b8))(self) && self[0x3a93])
    {
        T8_Vec3 tmp;
        T8_856C10(self, &tmp);
        return tmp;
    }
    return *(T8_Vec3*)(self + 0x1ebc);
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 9 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T9_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T9_EntInfo) == 0x20, "T9_EntInfo");

struct T9_Vec3 { float x, y, z; };
struct T9_Item860
{
    T9_Vec3 a;
    u32 h1;
    T9_Vec3 b;
    s32 flags;
    u32 h2;
};
static_assert(sizeof(T9_Item860) == 0x24, "T9_Item860");

struct T9_NetVarEntry
{
    u64 hash;
    s32 type;
    u8 pad[0x2c];
};
static_assert(sizeof(T9_NetVarEntry) == 0x38, "T9_NetVarEntry");

struct T9_Globals
{
    u8 pad[8];
    s32 framecount;
};

struct T9_LinkNode
{
    u32 handle;
    u32 pad;
    T9_LinkNode* next;
    T9_LinkNode* prev;
};
static_assert(sizeof(T9_LinkNode) == 0x18, "T9_LinkNode");

struct T9_Pool24
{
    s32 blockSize;
    s32 blocksPerBlob;
    s32 growMode;
    s32 numAllocated;
    s32 peakAllocated;
    u16 numChunks;
    u8 pad[0x0e];
    void* freeHead;
};

struct T9_EventDesc
{
    u8 pad0[0x04];
    s16 eventId;
    s16 pad06;
    u32 flags;
    u8 pad1[0x100];
    s32 nameOff;
};
static_assert(sizeof(T9_EventDesc) == 0x110, "T9_EventDesc");

struct T9_EventRec
{
    s32 id;
    s32 flags;
    s16 sym;
    s16 ref;
};
static_assert(sizeof(T9_EventRec) == 0x0c, "T9_EventRec");

struct T9_ConVar { u8 pad[0x6c]; s32 iVal; };
struct T9_MemAlloc;
struct T9_UtlNode24 { u16 prev; u16 next; u8 pad[0x14]; };
static_assert(sizeof(T9_UtlNode24) == 0x18, "T9_UtlNode24");

struct T9_UtlNode32 { s32 prev; s32 next; u8 pad[0x18]; };
static_assert(sizeof(T9_UtlNode32) == 0x20, "T9_UtlNode32");

struct T9_UtlNode64
{
    u16 prev;
    u16 next;
    u8 pad0[0x0c];
    u64 f10;
    void* vtbl;
    u64 f20;
    u64 f28;
    u64 f30;
    s32 f38;
    s32 pad3c;
};
static_assert(sizeof(T9_UtlNode64) == 0x40, "T9_UtlNode64");

struct T9_UtlList64
{
    void* cmpFn;
    T9_UtlNode64* memory;
    s64 capacity;
    s64 growSize;
    u16 root;
    u16 pad22;
    u16 firstFree;
    u16 numElements;
    T9_UtlNode64* base;
};

struct T9_SettingSlot
{
    u64 key;
    u64 pad08;
    u8** table;
    u64 pad18;
};
static_assert(sizeof(T9_SettingSlot) == 0x20, "T9_SettingSlot");

struct T9_ListNode28 { u8 pad[0x20]; u8* pItem; };
static_assert(sizeof(T9_ListNode28) == 0x28, "T9_ListNode28");

struct T9_UtlVec28
{
    T9_ListNode28* data;
    u8 pad[0x10];
    s32 count;
    s32 pad1c;
    s32 ownerFrame;
};

struct T9_BufStr
{
    char* buf;
    s64 capacity;
    s64 pad10;
    s64 length;
};

struct T9_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T9_VM { u8 pad[0x58]; T9_SQObj* m_pArgs; };

struct T9_PoolSlot
{
    u8 pad[0x10044];
    s32 waiting;
    volatile long refCount;
    u8 pad2[0x34];
    u8 cs[0x1c2];
    u8 flag;
};

// Globals
extern T9_EntInfo g_T9_EntList[];
extern u8 g_bT9_FlagA;
extern u8 g_bT9_FlagB;
extern T9_ConVar* g_pT9_914_Cvar;
extern u32 g_nT9_914_A;
extern u32 g_nT9_914_B;
extern u32 g_nT9_914_C;
extern u32 g_nT9_914_D;
extern u32 g_nT9_914_E;
extern void* (__fastcall* g_pfnT9_Alloc)(u32 size, u8 tag);
extern T9_NetVarEntry g_T9_NetVarTbl[];
extern const char* g_T9_TypeNames[];
extern u8* g_pT9_List1Head;
extern u8* g_pT9_List2Head;
extern void* g_pT9_EdgeMap;
extern T9_Pool24 g_T9_EdgePool;
extern void* g_T9_EventSymTbl;
extern T9_EventRec* g_pT9_EventData;
extern s32 g_nT9_EventCount;
extern s32 g_nT9_MaxEventId;
extern u8 g_T9_PoolBase[];
extern u32 g_nT9_PoolBump;
extern void* g_pT9_PoolCS;
extern T9_UtlNode24* g_pT9_G24Mem;
extern s64 g_nT9_G24Cap;
extern s64 g_nT9_G24Grow;
extern u16 g_nT9_G24Free;
extern u16 g_nT9_G24Num;
extern T9_UtlNode24* g_pT9_G24Base;
extern T9_MemAlloc* g_pT9_MemAlloc;
extern void* g_pT9_NodeVtbl;
extern T9_UtlNode32* g_pT9_G32Mem;
extern s64 g_nT9_G32Cap;
extern s64 g_nT9_G32Grow;
extern s32 g_nT9_G32Free;
extern s32 g_nT9_G32Num;
extern T9_UtlNode32* g_pT9_G32Base;
extern T9_SettingSlot g_T9_SettingSlots[];
extern const char* g_pszT9_Type67;
extern const char* g_pszT9_Type5;
extern const char* g_pszT9_Empty;
extern void* g_pT9_904_CS;
extern T9_Globals* g_pT9_Globals;
extern u8 g_T9_8AD_Base[];
extern void* g_pT9_8AD_Pool;
extern void* g_pT9_8AD_CS;

// Extern functions
extern "C" void T9_A359D0(void* phys, T9_Vec3* a, T9_Vec3* b, u8* other, s32 flags);
extern "C" void T9_SQErr(const char* fmt, ...);
extern "C" void T9_909850(u8* self, u8* ctx, s32 i);
extern "C" void T9_909240(u8* self, u8* ctx, s32 i);
extern "C" void T9_88E950(u8* self);
extern "C" void T9_88E8E0(u8* self);
extern "C" u32 T9_46CC50(const char* s);
extern "C" u32 T9_46CB70(const char* s);
extern "C" void T9_4795B0(T9_Pool24* pool);
extern "C" s32 T9_C95E10(void* tbl, const char* name);
extern "C" s32 T9_842EA0(T9_EventRec** arr);
extern "C" s16 T9_1B4CB0(void* tbl, const char* name, s32* val);
extern "C" __declspec(dllimport) void T9_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T9_LeaveCS(void* cs);
extern "C" T9_MemAlloc* T9_462930();
extern "C" bool T9_A386C0(u8* ent);
extern "C" void T9_61C930(u8* ent, const char* reason);
extern "C" void T9_85A660(u8* self, s32 slot, u8 a, u8 b);
extern "C" bool T9_86E850(u8* self, s32 slot);
extern "C" bool T9_7CF5E0(u8* self, s32 slot);
extern "C" u64 T9_FB3590(const char* name);
extern "C" u8* T9_FB3E00(void* tbl, const char* key);
extern "C" const char* T9_8FEF80(void* obj, u64 id);
extern "C" s32 T9_466D30(const char* a, const char* b);
extern "C" void T9_90D200(T9_UtlVec28* v, s32 idx);
extern "C" void T9_B18DF0(u8* item, s32 a, bool b, bool c, bool d);
extern "C" void T9_1C8320(T9_BufStr* s, s64 delta);
extern "C" void T9_9A7700(u8* self);
extern "C" void T9_47FA30(T9_BufStr* s, s32 a, s32 b);
extern "C" void T9_436450(void* pool, s32 idx);
extern "C" bool T9_8E71A0(T9_VM* v, s32 idx, void* tbl, s32* out);
extern "C" const char* T9_8839F0(u8* self);
extern "C" bool T9_33D9C0(u8* hdr);
extern "C" s32 T9_33DBC0(u8* hdr, const char* name);
extern "C" s32 T9_7BF4F0(u8* hdr, const char* name);
extern "C" s32 T9_B405D0(u8* a, void* cb, u8* hdr, s32 idx, bool b, void* p, s32 c, s32 d);
extern "C" s32 T9_33DD20(u8* hdr, const char* name);
extern "C" void T9_5A9A30(void);

static inline u8* T9_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T9_EntInfo* e = &g_T9_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}




















// @decomp va=0x1407bf6f0 symbol=T9_7BF6F0 status=cleaned name=sub_1407bf6f0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 T9_7BF6F0(u8* hdr, const char* name)
{
    if (!hdr)
        return -1;
    if (!T9_33D9C0(hdr))
        return -1;
    s32 idx = T9_33DBC0(hdr, name);
    if (idx >= 0)
        return idx;
    s32 seq = T9_7BF4F0(hdr, name);
    if (seq != -1)
        return T9_B405D0(nullptr, (void*)&T9_5A9A30, hdr, seq, false, nullptr, 0, -1);
    s32 alt = T9_33DD20(hdr, name);
    return (alt >= 0) ? alt : -1;
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 11 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T11_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T11_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T11_VM
{
    u8 pad[0x58];
    T11_SQObj* m_pArgs;
    T11_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackBase;
    u8 pad3[0xc];
    T11_SQObj* m_pStack;
};

struct T11_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T11_EntInfo) == 0x20, "T11_EntInfo");

struct T11_Vec3 { float x, y, z; };
struct T11_Globals
{
    u8 pad0[8];
    s32 framecount;
    s32 pad1;
    float curtime;
    u8 pad2[0x14];
    float frametime;
};
struct T11_RetVal
{
    union { u8 b; s32 i; float f; u64 u; };
    u8 pad[0xa];
    s16 type;
};
struct T11_EventDesc
{
    u8 pad0[0x10];
    s32 offset;
    u8 pad1[0xfc];
};
static_assert(sizeof(T11_EventDesc) == 0x110, "T11_EventDesc");

struct T11_ConVar { u8 pad[0x6c]; s32 iVal; };
struct T11_ListNode
{
    u8 pad0[0x20];
    u8* pItem;
};
static_assert(sizeof(T11_ListNode) == 0x28, "T11_ListNode");

struct T11_UtlVec
{
    T11_ListNode* data;
    u8 pad[0x10];
    s32 count;
    u32 pad2;
};

extern u32 g_nT11_Off_820A;
extern u32 g_nT11_Off_820B;
extern void* g_pT11_820_Sys;
extern void* g_pT11_Engine;
extern u8 g_T11_93A_KeyA[];
extern u8 g_T11_93A_KeyB[];
extern u8 g_T11_90B_KeyA[];
extern u8 g_T11_90B_KeyB[];
extern T11_Globals* g_pT11Globals;
extern T11_EntInfo g_T11_EntList[];
extern void* g_pT11_85E_Ctx;
extern void* g_pT11_85E_VM;
extern u32 g_nT11_85E_Off;
extern u32 g_nT11_783_Handle;
extern s32 g_nT11_783_Count;
extern void* g_T11_783_Arr[];
extern s32 g_nT11_8B6_Count;
extern volatile long g_nT11_8B6_Idx;
extern s32 g_nT11_8B6_Mask;
extern s32 g_nT11_8B6_Val;
extern void* g_pT11_8B6_Cfg;
extern T11_Vec3* g_pT11_8B6_End;
extern T11_Vec3* g_pT11_8B6_Start;
extern void* g_pT11_8B6_Vtbl;
extern void* g_pT11_Trace;
extern T11_ConVar* g_pT11_8B6_Dbg;
extern void* g_pT11_8F3_Tbl;
extern s32 g_nT11_8F3_Col;
extern T11_Vec3 g_T11_85F_Out;
extern void* g_pT11_8AD_CS;
extern void* g_pT11_8AD_Pool;
extern u8 g_T11_8AD_Slots[];
extern void* g_pT11_ParticleMgr;
extern void* g_pT11_904_Mgr;
extern u8 g_T11_90C_Tbl[];

extern "C" void T11_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" void T11_11BD6D0(char* dst, const char* src, s64 cap);
extern "C" void T11_Warning(const char* fmt, ...);
extern "C" void T11_1061CD0(T11_VM* v, s32 b);
extern "C" void T11_SQThrow(void* err, T11_VM* v);
extern "C" const char* T11_474AE0(void* kv, const char* key, const char* def);
extern "C" void* T11_4C4E20(void* self, const char* name);
extern "C" void* T11_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" bool T11_8ADE40(u8* self, s32 a);
extern "C" bool T11_8ADDD0(u8* a, u8* b);
extern "C" bool T11_8ADF80(u8* a, u8* b, s32 c, s32 d);
extern "C" void T11_7BF310(u8* seq);
extern "C" void* T11_7D9330(u8* ent);
extern "C" void T11_1055BF0(void* vm, void* ctx, T11_SQObj* args, s32 n, T11_RetVal* out, void* extra);
extern "C" void T11_783A70(T11_VM* v);
extern "C" void T11_1D1EB0(void* ray, T11_Vec3* a, T11_Vec3* b);
extern "C" void T11_5A9CA0(void* tr, T11_Vec3* b);
extern "C" float T11_42FE50(float a);
extern "C" T11_Vec3* T11_8ED2E0(T11_Vec3* out, const char* a, const char* b, const T11_Vec3* def);
extern "C" float T11_872060(void* mgr, float a, float b, float c, float d, void* e, bool f);
extern "C" void T11_872A90(float a, float b, float c, float d, bool e, void* f, void* g);
extern "C" float T11_872630(float a, float b, float c, float d, void* e, bool f);
extern "C" float T11_872960(float a, float b, float c, void* d, bool e);
extern "C" T11_Vec3* T11_856C10(u8* self, T11_Vec3* out);
extern "C" u8* T11_90BE80(u8* ent, s32 mode);
extern "C" void T11_622FF0(u8* ent, u8 a, float b, float c);
extern "C" void T11_631CC0(u8* p, s32 a);
extern "C" __declspec(dllimport) void T11_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T11_LeaveCS(void* cs);
extern "C" s32 T11_4363F0(void* pool);
extern "C" void T11_8AD590(u8* slot);
extern "C" void T11_6450B0(void* desc, s32 a, s32 b);
extern "C" void T11_B18DF0(u8* p, s32 a, bool b, bool c, bool d);
extern "C" void T11_90D200(T11_UtlVec* v, s32 idx);
extern "C" bool T11_7365B0(void* p, s32 a);

static inline u8* T11_LookupEnt(u32 h)
{
    if (h == 0xffffffffu)
        return nullptr;
    T11_EntInfo* e = &g_T11_EntList[(u16)h];
    if (e->m_SerialNumber != (s32)(h >> 16))
        return nullptr;
    return e->m_pEntity;
}

static inline void T11_PushSQObj(T11_VM* v, const T11_SQObj& obj)
{
    s32 top = v->m_nStackBase;
    v->m_nStackBase = top + 1;
    T11_SQObj* dst = &v->m_pStack[top];
    if (dst->type & 0x8000000u)
    {
        u8* old = (u8*)dst->p;
        *dst = obj;
        if (--(*(s32*)(old + 8)) == 0)
        {
            typedef void (__fastcall* Fn)(void*);
            (*(Fn*)(*(u8**)old + 8))(old);
        }
        return;
    }
    *dst = obj;
}

// @decomp va=0x1408206b0 symbol=T11_8206B0 status=cleaned name=sub_1408206b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T11_8206B0(u8* self, const char* suffix, s32 id, char* out)
{
    typedef u8* (__fastcall* GetFn)(void*, s32);
    typedef const char* (__fastcall* NameFn)(void*, u32);
    const char* cls = *(const char**)(*(u8**)(self + 0x2240) + g_nT11_Off_820A);
    u8* info = (*(GetFn*)(*(u8**)g_pT11_820_Sys + 0x30))(g_pT11_820_Sys, id);
    const char* surf = (*(NameFn*)(*(u8**)g_pT11_820_Sys + 0x38))(g_pT11_820_Sys, *(u16*)(info + 0x2c));
    char buf[0x80];
    T11_47CBE0(buf, 0x80, "%s.%s.%s", cls, suffix, surf);
    if (*(u8*)(*(u8**)(self + 0x2240) + g_nT11_Off_820B))
    {
        T11_47CBE0(out, 0x80, "%s.stealth", buf);
    }
    else
    {
        T11_11BD6D0(out, buf, 0x80);
        out[0x7f] = '\0';
    }
}



// @decomp va=0x1408adff0 symbol=T11_8ADFF0 status=cleaned name=sub_1408adff0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool T11_8ADFF0(u8* self, u8* other, u8* target, s32 a, s32 b)
{
    typedef u8* (__fastcall* GetFn)(void*);
    if (!T11_8ADE40(self, a))
        return false;
    u8* ent = (*(GetFn*)(*(u8**)self + 0x30))(self);
    if (target && !(*(u64*)(target + 0x9e8) & *(u64*)(ent + 0x9e8)))
        return false;
    if (other && T11_8ADDD0(ent, (*(GetFn*)(*(u8**)other + 0x30))(other)))
        return false;
    return T11_8ADF80(ent, target, a, b);
}





// @decomp va=0x1408744d0 symbol=T11_8744D0 status=cleaned name=sub_1408744d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T11_8744D0(u8* ent, float a, float b, float c, float d)
{
    typedef u8* (__fastcall* Fn)(void*);
    if (ent)
    {
        u8* pl = (*(Fn*)(*(u8**)ent + 0x550))(ent);
        if (pl)
        {
            T11_872A90(a, b, c, d, *(s32*)(pl + 0x4098) == 2, pl + 0x4068, pl + 0x4074);
            return;
        }
    }
    T11_Warning("First argument was not a player\n");
}

// @decomp va=0x1408743c0 symbol=T11_8743C0 status=cleaned name=sub_1408743c0 subsys=client_entities
extern "C" DECOMP_NOINLINE float T11_8743C0(u8* ent, float a, float b, float c, float d)
{
    typedef u8* (__fastcall* Fn)(void*);
    if (ent)
    {
        u8* pl = (*(Fn*)(*(u8**)ent + 0x550))(ent);
        if (pl)
        {
            void* data = *(void**)(pl + 0x2240);
            bool flag = *(s32*)(pl + 0x4098) == 2;
            return T11_872630(a, b, c, d, data, flag);
        }
    }
    T11_Warning("First argument was not a player\n");
    return a;
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 13 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T13_MemAlloc;
struct T13_EntInfo
{
    u8* m_pEntity;
    s32 m_SerialNumber;
    s32 m_pad0c;
    u8 pad[0x10];
};
static_assert(sizeof(T13_EntInfo) == 0x20, "T13_EntInfo");

struct T13_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T13_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T13_VM
{
    u8 pad[0x54];
    s32 m_nStackBase;
    T13_SQObj* m_pArgs;
    T13_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackTop;
    u8 pad3[0xc];
    T13_SQObj* m_pStack;
};

struct T13_Globals { u8 pad[0x10]; s32 curtime; };
struct T13_EventRec
{
    s32 id;
    s32 flags;
    s16 sym;
    s16 ref;
};
static_assert(sizeof(T13_EventRec) == 0x0c, "T13_EventRec");

struct T13_ConVar { u8 pad[0x6c]; s32 iVal; };
struct T13_KeyVal
{
    u8 pad0[0x03];
    u8 keyHigh;
    u8 pad1[0x04];
    s32 iVal;
    u8 pad2[0x04];
    union { const char* sVal; void* pVal; };
    s32 val;
    u8 pad3[0x0c];
    s8 dataType;
    u8 pad4[0x01];
    u16 keyLow;
    u8 pad5[0x04];
    T13_KeyVal* next;
    T13_KeyVal* sub;
};

struct T13_SlotEntry
{
    u8 pad[0x4a];
    u16 val;
};
static_assert(sizeof(T13_SlotEntry) == 0x4c, "T13_SlotEntry");

struct T13_Dict
{
    void* mem;
    T13_SlotEntry* entries;
    u16 cap;
    u8 pad[0x14];
    u16 maxIdx;
};

struct T13_BufStr
{
    u8* data;
    s64 cap;
    s64 grow;
    s64 get;
    s64 put;
    u8 flags;
    u8 flags2;
    u8 pad[6];
    s64 maxPut;
    s64 offset;
    bool (__fastcall* growFn)(T13_BufStr*, s64);
};

// Globals
extern void* g_pT13_78D_Key;
extern u8 g_T13_78D_Arr[];
extern u32 g_nT13_912_Cnt;
extern void* g_pT13_912_Buf;
extern u32 g_nT13_912_Handle;
extern u8 g_T13_912_Slots[];
extern s32 g_nT13_896_Depth;
extern T13_MemAlloc* g_pT13_MemAlloc;
extern void* g_pT13_788_A;
extern void* g_pT13_788_B;
extern u32 g_nT13_MainThread;
extern s32 g_nT13_TlsIdx[];
extern void* g_pT13_TlsArr[];
extern void* g_pT13_CtxA;
extern void* g_pT13_CtxB;
extern void* g_pT13_Slots[];
extern u8* g_pT13_AiSettings;
extern const char g_szT13_Empty[];
extern T13_Globals* g_pT13_Globals;
extern void* g_pT13_CbA;
extern void* g_pT13_CbB;
extern void* g_pT13_8AE_Vtbl;
extern T13_EntInfo g_T13_EntList[];
extern u8 g_T13_8AE_Global[];
extern void* g_pT13_FS;
extern T13_BufStr g_T13_Buf;
extern void* g_pT13_Trace;
extern T13_ConVar* g_pT13_TraceCvar;
extern s32 g_nT13_TraceType;
extern u8 g_T13_ZeroVec[];
extern u8 g_T13_ZeroAng[];
extern void* g_pT13_UiCb0;
extern void* g_pT13_UiCb1;
extern void* g_pT13_UiCb2;
extern void* g_pT13_UiVM;
extern u8 g_bT13_UiFlag;
extern void* g_pT13_MenuMgr;
extern void* g_pT13_8F4_CS;
extern T13_Dict g_T13_DictA;
extern T13_Dict g_T13_DictB;
extern u8 g_T13_93A_KeyA[];
extern u8 g_T13_93A_KeyB[];
extern void* g_pT13_EvtTbl;
extern T13_EventRec* g_pT13_EvtArr;
extern s32 g_nT13_EvtCnt;
extern s32 g_nT13_MaxEvtId;
extern void* g_pT13_SymTbl;

// Extern functions
extern "C" u64 T13_47C4B0(void* p);
extern "C" s32 T13_31C730(void* a, u64 b, void* key);
extern "C" void T13_912E80(void* buf);
extern "C" void T13_45B310(void);
extern "C" void T13_45BF20(u32 h, s32 a, s64 b);
extern "C" T13_MemAlloc* T13_462930();
extern "C" void* T13_88E6E0(void* obj);
extern "C" void T13_88E9C0(void* obj);
extern "C" void T13_7D57A0(void* obj, void* arg);
extern "C" void* T13_7861B0(void* obj);
extern "C" u8 T13_3684F0(s32 a, s32 b);
extern "C" void T13_948BB0(void* ctrl, const char* s);
extern "C" void T13_9AD2F0(void* obj);
extern "C" const char* T13_7DC230(void* self);
extern "C" void T13_Warning(const char* fmt, ...);
extern "C" void T13_7D91B0(void* self);
extern "C" __declspec(dllimport) u32 T13_GetCurrentThreadId();
extern "C" bool T13_7832D0(s32 id);
extern "C" void T13_7840A0(T13_VM* v, void* list, void* cb, bool flag, const char* fmt, s32 id);
extern "C" s32 T13_9C6CE0(const char* name);
extern "C" T13_KeyVal* T13_4744E0(void* kv, const char* name, bool create);
extern "C" const char* T13_474AE0(void* kv, const char* name, const char* def);
extern "C" void T13_4A70D0(void* self, const char* cmd);
extern "C" void T13_47CBE0(char* dst, s32 cap, const char* fmt, ...);
extern "C" const char* T13_11C1878(const char* s);
extern "C" bool T13_5BDC20(const char* s);
extern "C" void T13_7C31C0(u8* self);
extern "C" void* T13_7D9330(u8* self);
extern "C" void T13_1055BF0(void* vm, void* cb, T13_SQObj* args, s32 n, void* ret, void* extra);
extern "C" void T13_8AE380(u8* self);
extern "C" void T13_8FE730(void* vec);
extern "C" s32 T13_7842F0(T13_VM* v, void* list, void* cb);
extern "C" void T13_4ACF90(u8* self, T13_KeyVal* kv);
extern "C" void T13_474FD0(T13_KeyVal* kv, const char* val);
extern "C" s32 T13_C95E10(void* tbl, const char* name);
extern "C" s32 T13_842EA0(T13_EventRec** arr);
extern "C" s16 T13_1B4CB0(void* tbl, const char* name, s32* slot);
extern "C" void T13_1D1EB0(void* ray, void* a, void* b);
extern "C" void T13_5A9CA0(void* tr, void* b);
extern "C" void T13_1063280(T13_VM* v, s32 id);
extern "C" void T13_8B47C0(T13_VM* v, void* tr);
extern "C" void T13_SQThrow(void* err, T13_VM* v);
extern "C" void T13_61AE90(u8* self, u8* other, s32 a, s32 b);
extern "C" void T13_61F270(u8* self, void* v);
extern "C" void T13_61F2E0(u8* self, void* v);
extern "C" void T13_9247F0(u8* self, const char* a, const char* b);
extern "C" void T13_92B8C0(void* mgr);
extern "C" void T13_92BF40(void* mgr, bool b, void* c, void* d);
extern "C" void T13_924D30(void);
extern "C" bool T13_8CACE0(T13_VM* v, s32 idx, u16* out);
extern "C" __declspec(dllimport) void T13_EnterCS(void* cs);
extern "C" __declspec(dllimport) void T13_LeaveCS(void* cs);
extern "C" u16 T13_2A6480(T13_Dict* d, u16* key);
extern "C" u16* T13_2A6900(T13_Dict* d, u32 idx);
extern "C" void T13_1061C70(T13_VM* v, s32 val);
extern "C" void* T13_4C4E20(u8* self, const char* cmd);
extern "C" void* T13_119FA5C(void* p, s32 a, void* k1, void* k2, s32 b);
extern "C" const char* T13_93D530(void* menu, const char* name);
extern "C" void T13_93BA40(void* menu, void* owner, const char* text);
extern "C" void T13_93BD40(void* menu, void* owner);
extern "C" void T13_93AB20(u8* self, const char* cmd);
extern "C" s32 T13_1064850(T13_VM* v, s32 idx);
extern "C" void T13_1061B50(T13_VM* v, const char* s, s32 len);

static inline void* T13_GetCtx()
{
    u32 tid = T13_GetCurrentThreadId();
    s32 which = (tid != g_nT13_MainThread) ? 1 : 0;
    s32 slot = g_nT13_TlsIdx[which];
    void* ctx = slot ? g_pT13_TlsArr[(which << 9) + slot] : nullptr;
    if (!ctx)
        ctx = which ? g_pT13_CtxB : g_pT13_CtxA;
    return ctx;
}

static inline void T13_WarnMaybe(T13_VM* v, const char* msg)
{
    (void)v;
    T13_Warning(msg);
}

static inline s32 T13_SQRet(T13_VM* v, s32 ok)
{
    T13_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return ok;
    T13_SQThrow(sh->m_pErr, v);
    return -1;
}





// @decomp va=0x1407d9330 symbol=T13_7D9330 status=cleaned name=C_BaseEntity__GetScriptInstance subsys=client_entities
extern "C" DECOMP_NOINLINE void* T13_7D9330(u8* self)
{
    typedef const char* (__fastcall* NameFn)(void*);
    if (!self[0x90])
    {
        s32 idx = *(s32*)(self + 0x38);
        const char* name = (*(NameFn*)(*(u8**)self + 0x450))(self);
        T13_Warning("Ent %i (%s - %s) on the client has no script handle (projectile entity), but something is trying to find it!", idx, T13_7DC230(self), name);
        return nullptr;
    }
    void* inst = *(void**)(self + 0x80);
    if (!inst)
    {
        T13_7D91B0(self);
        inst = *(void**)(self + 0x80);
        if (!inst)
        {
            const char* name = (*(NameFn*)(*(u8**)self + 0x450))(self);
            T13_Warning("Failed to CreateScriptInstance for %s:%s.  Check log for script errors in the class's constructor.\n", T13_7DC230(self), name);
            return *(void**)(self + 0x80);
        }
    }
    return inst;
}


// @decomp va=0x1408b3a50 symbol=T13_8B3A50 status=cleaned name=sub_1408b3a50 subsys=client_entities
extern "C" DECOMP_NOINLINE const char** T13_8B3A50(const char** out, const char* setting, const char* key)
{
    s32 idx = T13_9C6CE0(setting);
    if (idx < 0)
    {
        T13_Warning("Invalid setting '%s'", setting);
        *out = g_szT13_Empty;
        return out;
    }
    void* kv = *(void**)(g_pT13_AiSettings + (s64)idx * 0x1ac8 + 0x1ac0);
    if (!kv)
    {
        T13_Warning("AI setting not loaded for '%s'", setting);
        *out = g_szT13_Empty;
        return out;
    }
    T13_KeyVal* entry = T13_4744E0(kv, key, false);
    if (!entry)
    {
        *out = g_szT13_Empty;
        return out;
    }
    if (entry->dataType != 1)
    {
        T13_Warning("AI settings value not valid asset for key %s for '%s'", key, setting);
        *out = g_szT13_Empty;
        return out;
    }
    *out = T13_474AE0(entry, nullptr, g_szT13_Empty);
    return out;
}







// @decomp va=0x1407bea50 symbol=T13_7BEA50 status=cleaned name=sub_1407bea50 subsys=client_entities
extern "C" DECOMP_NOINLINE const char** T13_7BEA50(u8* self, const char** out, const char* key)
{
    void* kv = *(void**)(g_pT13_AiSettings + (s64)*(s32*)(self + 0x1a34) * 0x1ac8 + 0x1ac0);
    if (!kv)
    {
        s32 idx = *(s32*)(self + 0x38);
        T13_Warning("AI setting not set for '%s' %d", T13_7DC230(self), idx);
        *out = g_szT13_Empty;
        return out;
    }
    T13_KeyVal* entry = T13_4744E0(kv, key, false);
    if (!entry)
    {
        *out = g_szT13_Empty;
        return out;
    }
    if (entry->dataType != 1)
    {
        s32 idx = *(s32*)(self + 0x38);
        T13_Warning("AI settings value not valid asset for key %s for '%s' %d", key, T13_7DC230(self), idx);
        *out = g_szT13_Empty;
        return out;
    }
    *out = T13_474AE0(entry, nullptr, g_szT13_Empty);
    return out;
}




// @decomp va=0x1408710d0 symbol=T13_8710D0 status=cleaned name=sub_1408710d0 subsys=client_entities
extern "C" DECOMP_NOINLINE void T13_8710D0(u8* self, u8* target)
{
    typedef bool (__fastcall* Fn)(void*);
    if (!*(s32*)(self + 0x4098))
    {
        T13_Warning("Player (%s) not currently skydiving", T13_7DC230(self));
        return;
    }
    if (!target)
    {
        T13_Warning("No entity given to follow");
        return;
    }
    if (!(*(Fn*)(*(u8**)target + 0x4b8))(target))
    {
        T13_Warning("Given entity to follow is not a player (%s)", T13_7DC230(target));
        return;
    }
    T13_61AE90(self, target, 0, 0);
    T13_61F270(self, g_T13_ZeroVec);
    T13_61F2E0(self, g_T13_ZeroAng);
    self[0x40d8] = 1;
}

// @decomp va=0x1409245a0 symbol=T13_9245A0 status=cleaned name=CGameUI_OnLevelLoadingFinished subsys=client_entities
extern "C" DECOMP_NOINLINE void T13_9245A0(u8* self, bool bError, void* pA, void* pB)
{
    T13_9247F0(self, g_szT13_Empty, g_szT13_Empty);
    if (g_pT13_UiCb0)
    {
        struct T13_SqVal { union { u8 b; u64 u; }; u32 pad; u32 type; };
        T13_SqVal arg;
        arg.u = 0;
        arg.b = bError;
        arg.type = 0x60000u;
        T13_1055BF0(g_pT13_UiVM, g_pT13_UiCb0, (T13_SQObj*)&arg, 1, nullptr, nullptr);
    }
    if (bError)
    {
        void* mgr = g_pT13_MenuMgr;
        if (!g_bT13_UiFlag)
        {
            if (g_pT13_UiCb1)
                T13_1055BF0(g_pT13_UiVM, g_pT13_UiCb1, nullptr, 0, nullptr, nullptr);
            if (!g_bT13_UiFlag && g_pT13_UiCb2)
                T13_1055BF0(g_pT13_UiVM, g_pT13_UiCb2, nullptr, 0, nullptr, nullptr);
        }
        T13_92B8C0(mgr);
    }
    T13_92BF40(g_pT13_MenuMgr, bError, pA, pB);
    T13_924D30();
    self[0x19c] = 0;
}

static __forceinline s32 T13_DictLookup(T13_VM* v, T13_Dict* dict)
{
    u16 key = 0;
    if (!T13_8CACE0(v, 2, &key))
        return T13_SQRet(v, -1);
    T13_EnterCS(g_pT13_8F4_CS);
    u16 val = 0;
    u16 idx = T13_2A6480(dict, &key);
    if (idx < dict->cap && idx <= dict->maxIdx && *T13_2A6900(dict, idx) != idx)
        val = dict->entries[idx].val;
    T13_1061C70(v, val);
    T13_LeaveCS(g_pT13_8F4_CS);
    return T13_SQRet(v, 1);
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity turbo batch 14 (Wave 8)

// ---------------------------------------------------------------------------
// Shared structs & externs
// ---------------------------------------------------------------------------

struct T14_Shared { u8 pad[0x4428]; void* m_pErr; u8 pad2[8]; s32 m_nError; };
struct T14_SQObj { u32 type; u32 pad; union { s32 i; float f; u64 u; void* p; }; };
struct T14_VM
{
    u8 pad[0x58];
    T14_SQObj* m_pArgs;
    T14_Shared* m_pShared;
    u8 pad2[0x10];
    s32 m_nStackTop;
    u8 pad3[0xc];
    T14_SQObj* m_pStack;
};

struct T14_SettingsBlock
{
    u8 pad0[0x08];
    u8* data;
    void* tbl;
    void* netObj;
    u8 isLocal;
};

struct T14_KeyVal
{
    u8 pad0[0x03];
    u8 keyHigh;
    u8 pad1[0x04];
    const char* sVal;
    void* pVal;
    union { s32 iVal; float fVal; };
    u8 pad2[0x0c];
    s8 dataType;
    u8 pad3[0x01];
    u16 keyLow;
    u8 pad4[0x04];
    T14_KeyVal* next;
    T14_KeyVal* sub;
};

struct T14_StrTable { u8 pad[0x2438]; s16 id; u16 base; u16 count; u16 pad2; };
struct T14_GroupEntry
{
    u8 pad0[0x08];
    s32 type;
};
struct T14_GroupList
{
    s32 count;
    s32 pad;
    T14_GroupEntry* entries;
};

struct T14_SlotRec
{
    s32 flags;
    u32 pad0;
    void* obj;
    u32 pad1;
    u16 flags2;
    s16 type;
};
static_assert(sizeof(T14_SlotRec) == 0x18, "T14_SlotRec");

// Globals
extern const char g_szT14_Empty[];
extern const char* g_pszT14_TypeBool;
extern const char* g_pszT14_TypeStr67;
extern const char* g_pszT14_TypeStr5;
extern T14_GroupList* g_pT14_8F3_List;
extern void* g_pT14_SymTbl;
extern u16 g_T14_8EA_Tbl[];
extern s32 g_nT14_782_Count;
extern u8 g_T14_782_Arr[];
extern void* g_pT14_CtxA;
extern void* g_pT14_MenuType;
extern void* g_pT14_Engine;
extern const char** g_pT14_ModStrs;
extern void* g_pT14_EntMgr;
extern s32 g_nT14_8EF_Count;
extern u8** g_pT14_8EF_Arr;

// Extern functions
extern "C" T14_SettingsBlock* T14_C47410(T14_VM* v);
extern "C" u8* T14_FB3E00(void* tbl, const char* name);
extern "C" void T14_9EF160(void* netObj, u32 off, u32 size, void* buf);
extern "C" void T14_Warning(const char* fmt, ...);
extern "C" void T14_1061CD0(T14_VM* v, s32 val);
extern "C" void T14_1061B50(T14_VM* v, const char* s, s32 len);
extern "C" void T14_1061A50(T14_VM* v, const char* s, s32 len);
extern "C" void T14_1061C70(T14_VM* v, s32 val);
extern "C" void T14_SQThrow(void* err, T14_VM* v);
extern "C" void T14_109AED0(T14_VM* v, u32* type, T14_SQObj* out);
extern "C" void T14_10833A0(T14_VM* v, const char* fmt, ...);
extern "C" s32 T14_841F60(T14_GroupList* list, s32 a, const char* name);
extern "C" void T14_A4DE10(u8* self, const char* name);
extern "C" void T14_4AD440(u8* self, T14_KeyVal* kv);
extern "C" const char* T14_474AE0(T14_KeyVal* kv, const char* name, const char* def);
extern "C" T14_KeyVal* T14_4744E0(T14_KeyVal* kv, const char* name, bool create);
extern "C" void T14_B34440(void* gc, void* obj);
extern "C" void T14_117FCF0(void* p, u64 size);
extern "C" s32 T14_466D30(const char* a, const char* b);
extern "C" const char* T14_47C440(const char* s, const char* sub);
extern "C" void* T14_7861B0(T14_SQObj* obj);
extern "C" void T14_786680(void* menu);
extern "C" void* T14_C44B60(void);
extern "C" void* T14_8E3B70(const char* name);
extern "C" void T14_10570A0(void* vm, T14_SQObj* out, bool flag);
extern "C" void T14_1056C70(void* vm, void* tbl, const char* str);
extern "C" void T14_1062040(T14_VM* v, s32 n);
extern "C" T14_SQObj* T14_7D9330(u8* ent);
extern "C" void T14_1065150(T14_VM* v, T14_SQObj* obj);
extern "C" void T14_10621F0(T14_VM* v, s32 idx);

static __forceinline s32 T14_SQRet(T14_VM* v, s32 ok)
{
    T14_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return ok;
    T14_SQThrow(sh->m_pErr, v);
    return -1;
}


static __forceinline const char* T14_ReadStr(T14_SettingsBlock* blk, const char* name, bool allow67)
{
    u8* desc = T14_FB3E00(blk->tbl, name);
    if (!desc)
    {
        T14_Warning("Setting \"%s\" does not exist in this settings block", name);
        return g_szT14_Empty;
    }
    u16 type = *(u16*)desc;
    u32 off = *(u32*)(desc + 4) & 0xffffffu;
    bool ok = allow67 ? ((u16)(type - 6) <= 1) : (type == 5);
    if (!ok)
    {
        T14_Warning("Setting \"%s\" is not of type %s", name, allow67 ? g_pszT14_TypeStr67 : g_pszT14_TypeStr5);
        return g_szT14_Empty;
    }
    const char** p = (const char**)(blk->data + off);
    if (blk->isLocal)
        return *p;
    const char* tmp = *p;
    T14_9EF160(blk->netObj, off, 8, &tmp);
    return tmp;
}






// @decomp va=0x140926060 symbol=T14_926060 status=cleaned name=URLButton_vfunc95 subsys=client_entities
extern "C" DECOMP_NOINLINE void T14_926060(u8* self, T14_KeyVal* kv)
{
    typedef void (__fastcall* CmdFn)(void*, const char*);
    typedef void (__fastcall* SelFn)(void*, bool);
    T14_4AD440(self, kv);
    const char* cmd = T14_474AE0(kv, "command", g_szT14_Empty);
    if (*cmd)
        (*(CmdFn*)(*(u8**)self + 0x958))(self, cmd);
    T14_KeyVal* entry = T14_4744E0(kv, "selected", false);
    if (entry)
    {
        s32 val;
        switch (entry->dataType)
        {
        case 1: val = atoi(entry->sVal); break;
        case 3: val = (s32)entry->fVal; break;
        case 5: val = (s32)_wtoi((const wchar_t*)entry->pVal); break;
        case 7: val = 0; goto set_sel;
        default: val = entry->iVal; break;
        }
        if (val == -1)
            return;
    set_sel:
        (*(SelFn*)(*(u8**)self + 0x8f0))(self, val != 0);
        self[0x33c] = 1;
    }
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity VGUI, UI panel, and trace filter helpers (Wave 9 turbo 15)


struct T15_BaseObj
{
    void** vtbl;
};

struct T15_Panel3C0
{
    u8 _pad[0x3c0];
    T15_BaseObj* m_pSub;
};

struct T15_ScrollBar : T15_BaseObj
{
    u8 _pad[0x278];
    T15_BaseObj* m_pTarget; // +0x280
};

struct T15_SlotPanel : T15_BaseObj
{
    u8 _pad[0x148];
    T15_BaseObj* m_pKids[2]; // +0x150
};

struct T15_RootPanel
{
    void** vtbl;
    u8 _pad0[0x60];
    u64 m_hPanel;      // +0x68
    u8 _pad1[0x28];
    u32 m_nFlags;      // +0x98
    u8 _pad2[0x1dc];
    u64 m_a278;        // +0x278
    u64 m_a280;        // +0x280
    u64 m_a288;        // +0x288
    u32 m_a290;        // +0x290
};

struct T15_GroupItem
{
    u8 _pad[0x18];
    T15_BaseObj* m_pObj;
    u8 _pad2[8];
}; // sizeof = 0x28

struct T15_GroupList
{
    s32 m_nCount;
    T15_GroupItem m_items[1];
};

struct T15_PingFilter
{
    void** vtbl;
    u8 _pad[8];
    void* m_pIgnore;   // +0x10
    void* m_pExtra;    // +0x18
    s32 m_nGroup;      // +0x20
    u32 _pad24;
    s32 m_nTeam;       // +0x28
};

struct T15_TraceCtx
{
    void** vtbl;
    u8 _pad[0xe0];
    void* m_pSelf; // +0xe8
};

struct T15_EntHandle
{
    s32 m_hEnt;
};

struct T15_ColorPanel
{
    u8 _pad[0x3ce];
    u8 m_color[4];
};

extern "C" {
extern T15_BaseObj* g_t15Surface;
extern T15_BaseObj* g_t15VguiSystem;
extern T15_BaseObj* g_t15Scheme;
extern T15_BaseObj* g_t15Engine;
extern T15_BaseObj* g_t15EngineTrace;
extern T15_BaseObj* g_t15GameUI;
extern T15_BaseObj* g_t15Profiler;
extern T15_BaseObj* g_t15EntList;
extern void* g_t15RootVtbl;
extern void* g_t15TraceVtbl;
extern u8* g_t15ConVarFlag;
extern u8* g_t15ConVarFlag2;
extern u8* g_t15ScriptCtx;
extern void* g_t15RegListA;
extern void* g_t15RegListB;
extern T15_BaseObj* g_t15GlobalSys;
extern u8 g_t15InitByte;
extern const char s_t15SdkRoot[];

void T15_PreparePanel(void* p, s32 a, s32 b);
void T15_TickUI();
void T15_PostRunFrame(void* ui);
void T15_PanelCtor(void* self, void* parent, const char* name);
void T15_PanelInit(void* self, void* parent);
void T15_SetBounds(void* self, s32 x, s32 y, s32 w, s32 h);
void T15_Invalidate(void* self);
void T15_InvalidateLayout(void* self);
void T15_TraceCtor(void* trace, void* owner, s32 group);
u8 T15_TraceCheck(void* self, void* a, void* b, s32 c, void* d, void* e);
void T15_CopyTrace(void* dst, void* src);
void T15_TraceDtor(void* trace);
void T15_GroupPre(void* grp);
u8 T15_ShouldHit(void* ent, void* ignore, void* extra, s32 group, s32 mask);
u8 T15_TeamMatches(s32 a, s32 b);
void T15_NotifyKey(s32 key);
void T15_PreHook();
void* T15_RegEntry(void* fn, s32 a, s32 b);
void T15_GetRegTable(s32 id);
void T15_InitSub1();
void T15_InitSub2();
void T15_InitSub3();
void T15_RegisterList(void* ctx, void* list, s32 count);
void T15_FinalizeReg();
void T15_FinishInit();
void T15_CopyStr(char* dst, const char* src, size_t n);
void T15_MemZero(void* dst, s32 val, size_t n);
void* T15_GetMgr(void* self);
void* T15_FindEntry(void* mgr, const char* name);
void T15_SwapCopy(void* dst, void* src);
void T15_SwapAssign(void* dst, void* src);
void T15_FnA();
void T15_FnB();
}

// @decomp symbol=T15_FindOrCreateFont_92C820 status=cleaned va=0x14092c820
extern "C" s32 T15_FindOrCreateFont_92C820(void* unused, const char* name)
{
    (void)unused;
    typedef s32 (__fastcall *FnFind)(T15_BaseObj*, const char*);
    s32 font = ((FnFind)g_t15VguiSystem->vtbl[0x130 / 8])(g_t15VguiSystem, name);
    if (font == -1)
    {
        typedef s32 (__fastcall *FnCreate)(T15_BaseObj*, s32);
        font = ((FnCreate)g_t15VguiSystem->vtbl[0x1a0 / 8])(g_t15VguiSystem, 0);
        typedef void (__fastcall *FnSet)(T15_BaseObj*, s32, const char*, s32, bool);
        ((FnSet)g_t15VguiSystem->vtbl[0x140 / 8])(g_t15VguiSystem, font, name, 1, false);
    }
    return font;
}

// @decomp symbol=T15_TraceBox_8AEEC0 status=cleaned va=0x1408aeec0
extern "C" void T15_TraceBox_8AEEC0(T15_BaseObj* self, void* a, void* b, s32 mask, void* extra, s32 group, void* outTrace)
{
    u8 filter[0xf0];
    T15_TraceCtor(filter, self, group);
    *(void**)filter = &g_t15TraceVtbl;
    *(void**)(filter + 0xe8) = extra;
    if (!T15_TraceCheck(self, a, b, mask, filter, outTrace))
    {
        typedef void* (__fastcall *FnRay)(T15_BaseObj*);
        void* r1 = ((FnRay)self->vtbl[0x10 / 8])(self);
        void* r2 = ((FnRay)self->vtbl[0x10 / 8])(self);
        u8 localTrace[0x180];
        typedef void (__fastcall *FnTR)(T15_BaseObj*, void*, void*, void*, s32, void*, void*);
        ((FnTR)g_t15EngineTrace->vtbl[0x40 / 8])(g_t15EngineTrace, r2, a, b, mask, filter, localTrace);
        T15_CopyTrace(outTrace, localTrace);
    }
    T15_TraceDtor(filter);
}

// @decomp symbol=T15_ScrollBar_Layout_9396E0 status=cleaned va=0x1409396e0
extern "C" void T15_ScrollBar_Layout_9396E0(T15_ScrollBar* self)
{
    if (self->m_pTarget)
    {
        s32 w, h;
        typedef void (__fastcall *FnSize)(T15_BaseObj*, s32*, s32*);
        ((FnSize)self->vtbl[0x288 / 8])(self, &w, &h);
        typedef bool (__fastcall *FnVert)(T15_BaseObj*);
        if (((FnVert)self->m_pTarget->vtbl[0x788 / 8])(self->m_pTarget))
            T15_SetBounds(self->m_pTarget, 0, 0, w, h + 1);
        else
            T15_SetBounds(self->m_pTarget, h, 0, w + 1, h);
        typedef void (__fastcall *FnInv)(T15_BaseObj*, s32, s32);
        ((FnInv)self->m_pTarget->vtbl[0x240 / 8])(self->m_pTarget, 0, 0);
    }
    T15_InvalidateLayout(self);
}

// @decomp symbol=T15_SlotPanel_TickA_937B30 status=cleaned va=0x140937b30
extern "C" void T15_SlotPanel_TickA_937B30(T15_SlotPanel* self)
{
    typedef s32 (__fastcall *FnCheck)(T15_BaseObj*);
    if (!((FnCheck)self->vtbl[0x8e0 / 8])(self))
        return;
    typedef bool (__fastcall *FnIsVis)(T15_BaseObj*);
    if (((FnIsVis)self->vtbl[0x140 / 8])(self))
    {
        typedef void (__fastcall *FnOn)(T15_BaseObj*);
        ((FnOn)self->vtbl[0x230 / 8])(self);
    }
    for (int i = 0; i < 2; ++i)
    {
        if (self->m_pKids[i])
        {
            typedef void (__fastcall *FnAct)(T15_BaseObj*, s32);
            ((FnAct)self->m_pKids[i]->vtbl[8 / 8])(self->m_pKids[i], 2);
        }
    }
}

// @decomp symbol=T15_SlotPanel_TickB_92DEF0 status=cleaned va=0x14092def0
extern "C" void T15_SlotPanel_TickB_92DEF0(T15_SlotPanel* self)
{
    typedef s32 (__fastcall *FnCheck)(T15_BaseObj*);
    if (!((FnCheck)self->vtbl[0x8e0 / 8])(self))
        return;
    typedef s32 (__fastcall *FnGetKey)(T15_BaseObj*, s32);
    s32 key = ((FnGetKey)self->vtbl[0x8e8 / 8])(self, 0);
    typedef const char* (__fastcall *FnName)(T15_BaseObj*, s32);
    const char* name = ((FnName)g_t15Engine->vtbl[0x360 / 8])(g_t15Engine, key);
    if (!name[0])
        return;
    T15_NotifyKey(key);
    for (int i = 0; i < 2; ++i)
    {
        if (self->m_pKids[i])
        {
            typedef void (__fastcall *FnAct)(T15_BaseObj*, s32);
            ((FnAct)self->m_pKids[i]->vtbl[8 / 8])(self->m_pKids[i], 2);
        }
    }
}

// ===========================================================================
#pragma float_control(precise, on)
// Client entity weapon settings, UI, status effect, and trace helpers (Wave 9 turbo 16)


struct T16_BaseObj
{
    void** vtbl;
};

struct T16_WepInfoEntry
{
    u8 _pad0[0x10];
    u8* m_pSettings; // +0x10
}; // sizeof = 0x18

struct T16_SQVal
{
    u64 m_type;
    u64 m_val;
};

struct T16_SQRefObj
{
    void** vtbl;
    s32 m_nRefCount;
};

struct T16_SQShared
{
    u8 _pad0[0x4428];
    void* m_pErr;
    u8 _pad1[8];
    s32 m_nError;
};

struct T16_SQVM
{
    u8 _pad0[0x60];
    T16_SQShared* m_pShared; // +0x60
    u8 _pad1[0x10];
    s32 m_nTop;              // +0x78
    u8 _pad2[0x0c];
    T16_SQVal* m_pStack;     // +0x88
};

struct T16_RayInfo
{
    u8 _pad0[0x10];
    u8 m_ray[0x20];
    float m_flFraction; // +0x30
    u8 _pad34[0x04];
    u8 m_bAllSolid;     // +0x38
    u8 m_bStartSolid;   // +0x39
};

struct T16_Panel : T16_BaseObj
{
    u8 _pad0[0x368];
    s32 m_nState;       // +0x370
    u8 _pad374[4];
    u8 m_bFlag378;      // +0x378
    u8 m_bFlag379;      // +0x379
    u8 _pad37a[0x5e];
    s32 m_nTick;        // +0x3d8
};

struct T16_Sub22EF0
{
    u8 _pad0[0x28];
    float m_flVal; // +0x28
};

struct T16_Obj22EF0 : T16_BaseObj
{
    u8 _pad0[0x2f8];
    s32 m_n300;
    s32 m_n304;
    s32 m_n308;
    float m_fl30c;
    u8 m_buf310[0x10];
};

extern "C" {
extern void* g_t16WepMgr;
extern u8 g_t16Init0;
extern u8 g_t16Init1;
extern u8 g_t16Init2;
extern u8 g_t16Init3;
extern u8 g_t16Init4;
extern u8 g_t16Init5;
extern T16_WepInfoEntry* g_t16WepInfoArr;
extern const char s_t16CantLoadWep[];

extern u8* g_t16GameUI;
extern T16_BaseObj* g_t16EntList;
extern T16_BaseObj* g_t16EntitySys;
extern u8 g_t16TypeTag;

extern T16_BaseObj* g_t16Engine;
extern s32 g_t16KeyA;
extern s32 g_t16KeyB;
extern s32 g_t16KeyC;

extern T16_BaseObj* g_t16ModelInfo;
extern const char s_t16ScriptMover[];
extern const char s_t16InitFail[];
extern const char s_t16ModelFail[];

extern T16_BaseObj* g_t16EngineTrace;

extern T16_BaseObj* g_t16ConVarMgr;
extern u8 g_t16NullEnt[0x40];
extern u8 g_t16NullSub[];
extern u8 g_t16Flag27D;

extern s32 g_t16MaxStatusEff;
extern const char s_t16StatusAddTimed[];
extern const char s_t16StatusCantAdd[];
extern const char s_t16StatusEnumName[];
extern const char s_t16StatusBadIdx[];

extern u8 g_t16FadeCtx[];
extern const char s_t16FadeTimeErr[];
extern const char s_t16FadeHoldErr[];
extern const char s_t16FadeFlagErr[];
extern const char s_t16FadePlayerErr[];

extern u8* g_t16ConVarFloat;
extern u8 g_t16FlagCB;
extern void* g_t16GlobalStr;
extern void* g_t16ScriptCtx;

void T16_WepPre(const char* name);
bool T16_WepInit0();
void T16_WepInit1();
void T16_WepInit2();
void T16_WepInit3();
void T16_WepInit4();
void T16_WepInit5();
u16 T16_FindWepIndex(const char* name);
void* T16_LoadWepKV(void* mgr, const char* name);
void T16_Fatal(const char* fmt, ...);
void T16_ParseWepSettings(u8* entry, void* kv, const char* name);

s32 T16_UI_GetIndex(u8* ui);
s32 T16_UI_GetMode(u8* ui);

void T16_SQPushKey(T16_SQVM* vm, s32 key);
void T16_SQSetSlot(T16_SQVM* vm, s32 key);
void T16_SQPushStr(T16_SQVM* vm, const char* s, s32 len);
void T16_ThrowError(void* err, T16_SQVM* vm);

T16_BaseObj* T16_EntityFactory();
void T16_Warning(const char* fmt, ...);
void T16_SetName(void* ent, const char* name);
void T16_SetOrigin(void* ent, const float* pos);
void T16_PostSpawn(void* ent);
void T16_SetModelIndex(void* ent, s32 idx);

bool T16_TraceFast(T16_BaseObj* self, void* rayA, void* rayB, s32 mask, void* extra, u8* outTrace);
bool T16_StatusCanCall(const char* fn, T16_BaseObj* ent);
s32 T16_StatusAddImpl(T16_BaseObj* ent, s32 idx, float a, float b, float c);
void T16_SendFade(void* ctx, u8 b1, u8 b2, u8 b3, u8 b4, s32 flags);
void T16_SQCallSimple(void* ctx, void* str, s32 a, s32 b, void* c, void* d);
void T16_PanelRefresh(T16_Panel* self);
}

static __forceinline void T16_AssignSQVal(T16_SQVal* slot, const T16_SQVal& v)
{
    if (slot->m_type & 0x8000000u)
    {
        T16_SQRefObj* ref = (T16_SQRefObj*)slot->m_val;
        *slot = v;
        if (--ref->m_nRefCount == 0)
        {
            typedef void (__fastcall *FnRel)(T16_SQRefObj*);
            ((FnRel)ref->vtbl[1])(ref);
        }
    }
    else
    {
        *slot = v;
    }
}

static __forceinline u8* T16_ResolvePanel(s64 handle)
{
    if (handle != -1)
    {
        typedef void* (__fastcall *FnGet)(T16_BaseObj*, s64);
        void* obj = ((FnGet)g_t16EntList->vtbl[0x98 / 8])(g_t16EntList, handle);
        if (obj)
        {
            typedef u8* (__fastcall *FnCast)(T16_BaseObj*, void*, u8*);
            return ((FnCast)g_t16EntitySys->vtbl[0x270 / 8])(g_t16EntitySys, obj, &g_t16TypeTag);
        }
    }
    return nullptr;
}

// @decomp symbol=T16_StatusEffectAddTimed_89CD60 status=cleaned va=0x14089cd60
extern "C" s32 T16_StatusEffectAddTimed_89CD60(T16_BaseObj* self, s32 idx, float a, float b, float c)
{
    if (!T16_StatusCanCall(s_t16StatusAddTimed, self))
        return -1;
    if (idx < 0 || idx >= g_t16MaxStatusEff)
    {
        T16_Warning(s_t16StatusBadIdx, idx, s_t16StatusEnumName);
        return -1;
    }
    typedef bool (__fastcall *FnBool)(T16_BaseObj*);
    if (!((FnBool)self->vtbl[0x4b8 / 8])(self) &&
        !((FnBool)self->vtbl[0x598 / 8])(self) &&
        !((FnBool)self->vtbl[0x4c8 / 8])(self) &&
        *(void**)((u8*)self + 0x9d0) == nullptr)
    {
        typedef const char* (__fastcall *FnName)(T16_BaseObj*);
        const char* cls = ((FnName)self->vtbl[0x450 / 8])(self);
        T16_Warning(s_t16StatusCantAdd, cls);
        return -1;
    }
    return T16_StatusAddImpl(self, idx, a, b, c);
}

// @decomp symbol=T16_PanelRefresh_92B7D0 status=cleaned va=0x14092b7d0
extern "C" void T16_PanelRefresh_92B7D0(T16_Panel* self)
{
    if (self->m_nState)
        return;
    self->m_nTick++;
    typedef void (__fastcall *FnShow)(T16_BaseObj*, bool);
    ((FnShow)self->vtbl[0x130 / 8])(self, true);
    if (T16_UI_GetMode((u8*)self) == 2)
    {
        if (self->m_bFlag379)
            return;
        if (*(float*)(g_t16ConVarFloat + 0x68) <= 0.0f)
            return;
    }
    typedef bool (__fastcall *FnBool)(T16_BaseObj*);
    if (self->m_bFlag378 || ((FnBool)g_t16Engine->vtbl[0x628 / 8])(g_t16Engine))
    {
        typedef const char* (__fastcall *FnStr)(T16_BaseObj*);
        const char* map = ((FnStr)g_t16Engine->vtbl[0x690 / 8])(g_t16Engine);
        if (!map || !map[0] || !((FnBool)g_t16Engine->vtbl[0x818 / 8])(g_t16Engine))
        {
            T16_PanelRefresh(self);
            return;
        }
    }
    if (!g_t16FlagCB && g_t16GlobalStr)
        T16_SQCallSimple(g_t16ScriptCtx, g_t16GlobalStr, 0, 0, nullptr, nullptr);
    T16_PanelRefresh(self);
    T16_PanelRefresh(self);
}
