#include "tier0/platform.h"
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
