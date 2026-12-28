#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client vgui/BaseModUI/CGameUI & VM-checked virtual methods
// ---------------------------------------------------------------------------

struct CL6_VObj { void* vtbl; };

extern CL6_VObj*  g_pCL6Engine;
extern CL6_VObj*  g_pCL6Scheme;
extern CL6_VObj*  g_pCL6Panel;
extern CL6_VObj*  g_pCL6Surface;
extern CL6_VObj*  g_pCL6Sound;
extern CL6_VObj*  g_pCL6Input;
extern CL6_VObj*  g_pCL6Particles;
extern CL6_VObj   g_CL6MatSys;
extern CL6_VObj   g_CL6KVPool;
extern u8*        g_pCL6ActiveDlg;
extern void*      g_pCL6PanelTypeInfo;
extern void*      g_pCL6ExpectedVM;
extern int        g_nCL6MainThread;
extern void*      g_CL6TLSTable[2][512];
extern void*      g_pCL6VM_A;
extern void*      g_pCL6VM_B;
extern const char g_szCL6WarnA[], g_szCL6WarnB[], g_szCL6WarnC[], g_szCL6WarnD[], g_szCL6WarnE[];
extern const char g_szCL6SndA[], g_szCL6SndB[];
extern u8*        g_pCL6Arr_8CE;

extern "C" __declspec(dllimport) int CL6_GetCurThreadSlot(void);
extern "C" void CL6_Warning(const char* fmt, ...);
extern "C" void CL6_Call_2475D0(const char* name);
extern "C" void CL6_Call_94AC10(u8* pObj);
extern "C" void CL6_Call_4D3670(u8* self, void* arg);
extern "C" void CL6_Call_78E990(u8 a, u64 b);
extern "C" void CL6_Call_4C72B0(u8* self, int key);

static __forceinline void* CL6_GetCurVM(void)
{
    int slot = (CL6_GetCurThreadSlot() != g_nCL6MainThread);
    s64 idx = ((int*)g_CL6TLSTable)[slot];
    if (idx)
    {
        void* pVM = g_CL6TLSTable[slot][idx];
        if (pVM)
            return pVM;
    }
    return slot ? g_pCL6VM_B : g_pCL6VM_A;
}

static __forceinline u8* CL6_FindPanel(s64 hPanel)
{
    if (hPanel == -1)
        return nullptr;
    typedef void* (__fastcall* GetPanelFn)(CL6_VObj*, s64);
    void* vp = (*(GetPanelFn*)((u8*)g_pCL6Scheme->vtbl + 0x98))(g_pCL6Scheme, hPanel);
    if (!vp)
        return nullptr;
    typedef u8* (__fastcall* GetObjFn)(CL6_VObj*, void*, void*);
    return (*(GetObjFn*)((u8*)g_pCL6Panel->vtbl + 0x270))(g_pCL6Panel, vp, &g_pCL6PanelTypeInfo);
}








// @decomp va=0x14093aab0 symbol=DropDownMenu_vfunc189 status=cleaned name=BaseModUI::DropDownMenu::vfunc_189 subsys=client_entities
extern "C" DECOMP_NOINLINE void DropDownMenu_vfunc189(u8* self, void* arg)
{
    if (arg == *(void**)(self + 0x2d8))
    {
        typedef u8* (__fastcall* GetParentFn)(u8*);
        if ((*(GetParentFn*)(*(u8**)self + 0x170))(self))
        {
            u8* pParent = (*(GetParentFn*)(*(u8**)self + 0x170))(self);
            typedef void (__fastcall* NotifyFn)(u8*, u8*);
            (*(NotifyFn*)(*(u8**)pParent + 0x5e8))(pParent, self);
            return;
        }
    }
    CL6_Call_4D3670(self, arg);
}


// @decomp va=0x140936400 symbol=ChatRoomList_vfunc108 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_108 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc108(u8* self)
{
    typedef bool (__fastcall* BoolFn)(u8*);
    typedef void (__fastcall* IntFn)(u8*, int);
    if (!(*(BoolFn*)(*(u8**)self + 0x230))(self))
        (*(IntFn*)(*(u8**)self + 0x78))(self, 0);
    self[0x35d] = 1;
    if (self[0x360])
        CL6_Call_78E990(self[0x3cc], *(u64*)(self + 0x400));
    else
        CL6_Call_78E990(8, 0);
}

// @decomp va=0x14083fef0 symbol=PSQ_vfunc45 status=cleaned name=C_ParticleSystemQuery::vfunc_45 subsys=client_entities
extern "C" DECOMP_NOINLINE void PSQ_vfunc45(void* self, void* pEnt, u32 flags, void* a, void* b)
{
    (void)self;
    if (!pEnt || (flags & 0x28000000u))
        return;
    typedef bool (__fastcall* BoolFn)(CL6_VObj*);
    if ((*(BoolFn*)((u8*)g_CL6MatSys.vtbl + 0x80))(&g_CL6MatSys))
    {
        typedef void (__fastcall* Fn)(CL6_VObj*, void*, void*);
        (*(Fn*)((u8*)g_CL6MatSys.vtbl + 0x60))(&g_CL6MatSys, b, a);
    }
}


// @decomp va=0x14091d210 symbol=CL6_91D210 status=cleaned name=sub_14091d210 subsys=client_entities
extern "C" DECOMP_NOINLINE void CL6_91D210(const char* key)
{
    char buf[0x800];
    typedef void (__fastcall* LocalizeFn)(CL6_VObj*, const char*, char*, int);
    (*(LocalizeFn*)((u8*)g_pCL6Surface->vtbl + 0x68))(g_pCL6Surface, key, buf, 0x800);
    typedef void (__fastcall* PrintFn)(CL6_VObj*, const char*, int, int);
    (*(PrintFn*)((u8*)g_pCL6Input->vtbl + 0xa0))(g_pCL6Input, buf, 1, 0);
}



// @decomp va=0x140936490 symbol=ChatRoomList_vfunc110 status=cleaned name=CHorizontalCommunityChatRoomList::vfunc_110 subsys=client_entities
extern "C" DECOMP_NOINLINE void ChatRoomList_vfunc110(u8* self, int key)
{
    if (!self[0x360])
        return;
    typedef void (__fastcall* PlaySndFn)(CL6_VObj*, const char*);
    typedef void (__fastcall* ActionFn)(CL6_VObj*, u64);
    if (key == 0x6d)
    {
        (*(PlaySndFn*)((u8*)g_pCL6Sound->vtbl + 0x338))(g_pCL6Sound, g_szCL6SndA);
        (*(ActionFn*)((u8*)g_pCL6Engine->vtbl + 0xc20))(g_pCL6Engine, *(u64*)(self + 0x400));
    }
    else if (key == 0x6c)
    {
        (*(PlaySndFn*)((u8*)g_pCL6Sound->vtbl + 0x338))(g_pCL6Sound, g_szCL6SndB);
        (*(ActionFn*)((u8*)g_pCL6Engine->vtbl + 0x5e8))(g_pCL6Engine, *(u64*)(self + 0x400));
        CL6_Call_78E990(self[0x3cc], *(u64*)(self + 0x400));
    }
}



// @decomp va=0x14092b0e0 symbol=CL6_92B0E0 status=cleaned name=sub_14092b0e0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool CL6_92B0E0(u8* self)
{
    for (s64 i = 0; i < 4; ++i)
    {
        u8* pObj = CL6_FindPanel(*(s64*)(self + i * 8 + 0x308));
        if (pObj)
        {
            typedef bool (__fastcall* BoolFn)(u8*);
            if ((*(BoolFn*)(*(u8**)pObj + 0x138))(pObj))
                return true;
        }
    }
    return false;
}

