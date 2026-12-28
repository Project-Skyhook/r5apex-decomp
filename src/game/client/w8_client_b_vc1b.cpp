// Client entity vcall batch 1b (Wave 8)
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client menu, console, Squirrel, trace & UI helpers
// ---------------------------------------------------------------------------

struct VC1B_Shared
{
    u8    pad_00[0x4428];
    void* m_pErr;
    u8    pad_4430[8];
    s32   m_nError;
};

struct VC1B_VM
{
    u8           pad_00[0x60];
    VC1B_Shared* m_pShared;
};

struct VC1B_AllocVtbl
{
    u8    pad_00[0x08];
    void* (*Alloc)(void*, s64);
};

struct VC1B_Alloc
{
    VC1B_AllocVtbl* vtbl;
};

struct VC1B_ConVar
{
    u8  pad_00[0x6c];
    s32 m_nValue;
};

struct VC1B_BtnKey
{
    u16 a;
    u16 b;
    u16 c;
};

extern VC1B_Alloc* g_pVc1bAlloc;
extern void*       g_pVc1bEngine;
extern void*       g_pVc1bEngine2;
extern void*       g_pVc1bEngineTrace;
extern void*       g_pVc1bMenuType;
extern void*       g_pVc1bCvarA;
extern void*       g_pVc1bPanelMgr;
extern void*       g_pVc1bFileSys;
extern VC1B_ConVar* g_pVc1bTraceCvar;
extern s32         g_nVc1bWidth;
extern s32         g_nVc1bHeight;
extern u8          g_bVc1bFlagA;
extern u8          g_bVc1bFlagB;
extern void*       g_pVc1bTraceFilterVtbl;
extern void*       g_pVc1bRuiMgr;

extern "C" void  VC1B_Warning(const char* fmt, ...);
extern "C" void* VC1B_GetPanel(void* obj);
extern "C" void  VC1B_CloseMenu(void* panel);
extern "C" s32   VC1B_Snprintf(char* buf, s32 len, const char* fmt, ...);
extern "C" void  VC1B_PrecacheLevel(const char* path, const char* map, s32 zero);
extern "C" bool  VC1B_CanExec(const char* file);
extern "C" void  VC1B_Call_8DF6F0(void* p, void* a, void* b, void* c);
extern "C" void  VC1B_Call_487110(void* p, s32 zero);
extern "C" void  VC1B_Call_4A6F70(void* p);
extern "C" void  VC1B_Call_92B380(void* mgr, s32 a, s32 b);
extern "C" VC1B_Alloc* VC1B_CreateAlloc(void);
extern "C" void  VC1B_InitRuiBtn(void* p, s32 a, s32 b, const char* name);
extern "C" void  VC1B_RayInit(void* ray, const void* a, const void* b);
extern "C" void  VC1B_PostTrace(void* tr, const void* end);
extern "C" u16   VC1B_Call_8E3230(void* a, const char* b);
extern "C" void  VC1B_Call_8AEEC0(void* self, void* a, void* b, s32 c, void* d, s32 e, void* f);
extern "C" void  VC1B_SQThrow(void* err, VC1B_VM* v);

// @decomp va=0x140789010 symbol=VC1B_789010 status=cleaned name=sub_140789010 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_789010(void* obj)
{
    if (!VC1B_GetPanel(obj))
        return;
    s32 w = g_nVc1bWidth;
    if (w < 0)
        return;
    s32 h = g_nVc1bHeight;
    if (h < 0)
        return;
    char cmd[256];
    VC1B_Snprintf(cmd, 0x100, "mat_setvideomode %d %d %d %d; mat_savechanges\n", h, w, g_bVc1bFlagB != 0, g_bVc1bFlagA != 0);
    typedef void (__fastcall* Fn)(void*, const char*);
    (*(Fn*)(*(u8**)g_pVc1bEngine + 0xb8))(g_pVc1bEngine, cmd);
}





// @decomp va=0x1407ac6e0 symbol=VC1B_7AC6E0 status=cleaned name=sub_1407ac6e0 subsys=client_entities
extern "C" DECOMP_NOINLINE s32 VC1B_7AC6E0(VC1B_VM* v)
{
    typedef void* (__fastcall* Fn)(void*);
    void* p = (*(Fn*)(*(u8**)g_pVc1bCvarA + 0x58))(g_pVc1bCvarA);
    VC1B_Call_487110(p, 0);
    VC1B_Shared* sh = v->m_pShared;
    if (!sh->m_nError)
        return 0;
    VC1B_SQThrow(sh->m_pErr, v);
    return -1;
}

// @decomp va=0x1409284b0 symbol=VC1B_9284B0 status=cleaned name=shared_vfunc_9284b0 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_9284B0(u8* self)
{
    typedef void (__fastcall* Fn)(u8*);
    (*(Fn*)(*(u8**)self + 0x9b8))(self);
    s32 a = *(s32*)(self + 0x41c);
    s32 b = *(s32*)(self + 0x418);
    VC1B_Call_4A6F70(self);
    VC1B_Call_92B380(g_pVc1bPanelMgr, a, b);
}


// @decomp va=0x140788cd0 symbol=VC1B_788CD0 status=cleaned name=sub_140788cd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_788CD0(const char* name)
{
    if (!VC1B_CanExec(name))
        return;
    char cmd[128];
    VC1B_Snprintf(cmd, 0x80, "exec %s", name);
    typedef void (__fastcall* Fn)(void*, const char*);
    (*(Fn*)(*(u8**)g_pVc1bEngine + 0xb8))(g_pVc1bEngine, cmd);
}



// @decomp va=0x1408e5020 symbol=VC1B_8E5020 status=cleaned name=sub_1408e5020 subsys=client_entities
extern "C" DECOMP_NOINLINE void VC1B_8E5020(u8* self, void* ctx, u16 id, const char* name, VC1B_BtnKey* out)
{
    out->a = id;
    out->b = 1;
    if (self[0x11] & 2)
    {
        char buf[0x400];
        typedef bool (__fastcall* Fn)(void*, const char*, s32, s32, char*, s32, void*);
        bool ok = (*(Fn*)(*(u8**)g_pVc1bFileSys + 0xa18))(g_pVc1bFileSys, name, 0, 0, buf, 0x400, nullptr);
        name = ok ? buf : name;
    }
    out->c = VC1B_Call_8E3230(ctx, name);
}

