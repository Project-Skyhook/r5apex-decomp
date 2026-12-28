#include "tier0/platform.h"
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






