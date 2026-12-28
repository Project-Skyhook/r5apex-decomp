#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine HUD script elements, layout accessors, and auto-text cleanup
// ---------------------------------------------------------------------------

class IMemAllocHud
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

class IVGuiPanelBase
{
public:
    virtual void* GetVPanel() = 0; // +0x00
};

class IVGuiStub
{
public:
    virtual void vf00() = 0; virtual void vf08() = 0; virtual void vf10() = 0;
    virtual void GetSize(void* vpanel, int& wide, int& tall) = 0; // +0x18
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0;
    virtual void vf38() = 0; virtual void vf40() = 0; virtual void vf48() = 0;
    virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void GetPos(void* vpanel, int& x, int& y) = 0; // +0x60
};

struct HudElementObj
{
    u8 pad_00[0x28];
    IVGuiPanelBase* m_pPanel; // +0x28
};

template <int kBufOff, int kGrowOff, int kSizeOff, int kDeleteSize>
struct HudAutoTextObj
{
    u8 pad[kBufOff];
    void* m_pMemory;        // +kBufOff
    s64 m_nAllocationCount; // +kBufOff + 8
    s64 m_nGrowSize;        // +kGrowOff
};

struct SQTypeTagHud
{
    u8 pad_00[0x18];
    SQTypeTagHud* m_pBase; // +0x18
};

struct SQClassHud
{
    u8 pad_00[0xa8];
    SQTypeTagHud* m_pTypeTag; // +0xa8
};

struct SQInstanceHud
{
    u8 pad_00[0x48];
    SQClassHud* m_pClass; // +0x48
    void* m_pUserPointer; // +0x50
};

struct SQStringHud
{
    u8 pad_00[0x40];
    char m_szVal[1]; // +0x40
};

struct SQObjectHud
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
        SQStringHud* pString;
        SQInstanceHud* pInstance;
    } m_Val;
};

struct SQSharedStateHud
{
    u8 pad_0000[0x4428];
    void* m_pLastError; // +0x4428
    u8 pad_4430[8];
    int m_nHasError;    // +0x4438
};

struct SQVMHud
{
    u8 pad_00[0x54];
    int m_nStackBase;             // +0x54
    SQObjectHud* m_pStack;        // +0x58
    SQSharedStateHud* m_pShared;  // +0x60
    u8 pad_68[0x10];
    int m_nTop;                   // +0x78
};

struct C_BaseEntityHud
{
    u8 pad_00[0x38];
    int m_nEntIndex; // +0x38
};

extern "C" {
extern IMemAllocHud* g_pMemAllocHud;
extern IMemAllocHud* CreateGlobalMemAllocHud();
extern IVGuiStub* g_pVGuiPanel;
extern SQTypeTagHud g_HudElementClassDesc;
extern SQTypeTagHud g_EntityClassDescHud;
extern s32 g_nNullUserDataWarnCountHud;
extern int g_nSomEventType;
extern int g_nSomEventEntIdx;

void DevWarning_Hud(const char* fmt, ...);
void HudAutoText_BaseDtor(void* self);
void operator_delete_Sized_Hud(void* pMem, u64 size);
void SQVM_PrintObjVal_Hud(SQVMHud* vm, const SQObjectHud* pSrc, SQObjectHud* pDst);
void SQVM_RaiseError_Hud(SQVMHud* vm, const char* fmt, ...);
void sq_throwerror_Hud(void* pErr, SQVMHud* vm);
const char* CBaseEntity_GetDebugName_Hud(C_BaseEntityHud* pEnt);
void CSOM_AddEventToQueue_Hud();
void CSOM_SendSoundEvent_Hud(int op);

void Panel_DispatchOp0(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
void Panel_DispatchOp1(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
void Panel_DispatchOp2(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
void Panel_DispatchOp3(IVGuiPanelBase* pDst, IVGuiPanelBase* pSrc);
}

static DECOMP_NOINLINE void* Hud_CastType(void* pUnused, const SQObjectHud* pObj, const SQTypeTagHud* pTargetType)
{
    if (!pObj)
    {
        if (g_nNullUserDataWarnCountHud < 1)
            g_nNullUserDataWarnCountHud++;
        return nullptr;
    }
    if ((pObj->m_nType & 0x00408000U) == 0)
        return nullptr;
    SQInstanceHud* pInst = pObj->m_Val.pInstance;
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (!pTargetType)
        return pUserPtr;
    SQTypeTagHud* pTag = pInst->m_pClass->m_pTypeTag;
    if (pTag == pTargetType)
        return pUserPtr;
    if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
        return nullptr;
    for (SQTypeTagHud* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
    {
        if (pBase == pTargetType)
            return pUserPtr;
    }
    return nullptr;
}

static inline IMemAllocHud* GetMemAllocHud()
{
    IMemAllocHud* p = g_pMemAllocHud;
    if (!p)
    {
        p = CreateGlobalMemAllocHud();
        g_pMemAllocHud = p;
    }
    return p;
}

template <int kBufOff, int kDeleteSize>
static inline void* DeleteHudAutoText(void* self, int flags)
{
    u8* base = reinterpret_cast<u8*>(self);
    void** ppMem = reinterpret_cast<void**>(base + kBufOff);
    s64* pAlloc = reinterpret_cast<s64*>(base + kBufOff + 8);
    s64* pGrow = reinterpret_cast<s64*>(base + kBufOff + 0x10);
    s64* pLen = reinterpret_cast<s64*>(base + kBufOff + 0x18);

    *pLen = 0;
    if (*pGrow >= 0)
    {
        if (*ppMem)
        {
            if (!g_pMemAllocHud)
                g_pMemAllocHud = CreateGlobalMemAllocHud();
            g_pMemAllocHud->Free(*ppMem);
            *ppMem = nullptr;
        }
        *pAlloc = 0;
    }

    HudAutoText_BaseDtor(self);
    if (flags & 1)
    {
        operator_delete_Sized_Hud(self, kDeleteSize);
    }
    return self;
}

// @decomp va=0x14097ef50 symbol=HudElement_GetPosX status=cleaned name=HudElement_GetPosX subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetPosX(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int x, y;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetPos(pElem->m_pPanel->GetVPanel(), x, y);
            return x;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f010 symbol=HudElement_GetPosY status=cleaned name=HudElement_GetPosY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetPosY(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int x, y;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetPos(pElem->m_pPanel->GetVPanel(), x, y);
            return y;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f1b0 symbol=HudElement_GetWidth status=cleaned name=HudElement_GetWidth subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetWidth(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int w, h;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetSize(pElem->m_pPanel->GetVPanel(), w, h);
            return w;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

// @decomp va=0x14097f270 symbol=HudElement_GetHeight status=cleaned name=HudElement_GetHeight subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElement_GetHeight(const SQObjectHud* pObj)
{
    if (pObj)
    {
        HudElementObj* pElem = reinterpret_cast<HudElementObj*>(Hud_CastType(const_cast<SQObjectHud*>(pObj), pObj, &g_HudElementClassDesc));
        if (pElem)
        {
            int w, h;
            IVGuiStub* pPanel = g_pVGuiPanel;
            pPanel->GetSize(pElem->m_pPanel->GetVPanel(), w, h);
            return h;
        }
    }
    DevWarning_Hud("First parameter is not a hud element");
    return 0;
}

