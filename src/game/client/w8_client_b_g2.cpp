#include "tier0/platform.h"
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


