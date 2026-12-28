#include "tier0/platform.h"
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




