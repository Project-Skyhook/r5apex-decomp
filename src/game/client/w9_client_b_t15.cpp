// Client entity VGUI, UI panel, and trace filter helpers (Wave 9 turbo 15)
#include <stdint.h>
#pragma float_control(precise, on)

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int32_t  s32;
typedef int64_t  s64;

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

// @decomp symbol=T15_FindOrCreateFont_92C820 va=0x14092c820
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

// @decomp symbol=T15_TraceBox_8AEEC0 va=0x1408aeec0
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

// @decomp symbol=T15_ScrollBar_Layout_9396E0 va=0x1409396e0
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

// @decomp symbol=T15_SlotPanel_TickA_937B30 va=0x140937b30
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

// @decomp symbol=T15_SlotPanel_TickB_92DEF0 va=0x14092def0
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

