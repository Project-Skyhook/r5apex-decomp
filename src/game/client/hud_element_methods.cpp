#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client HUD element methods: trampolines, link helpers, and native bindings.
// ---------------------------------------------------------------------------

struct SQTypeTag
{
    u8 _pad00[0x18];
    SQTypeTag* m_pBase;          // +0x18
};

struct SQClassEx
{
    u8 _pad00[0xa8];
    SQTypeTag* m_pTypeTag;       // +0xa8
};

struct SQInstanceEx
{
    u8 _pad00[0x48];
    SQClassEx* m_pClass;         // +0x48
    void* m_pUserPointer;        // +0x50
};

struct SQStringMiles
{
    u8 _pad00[0x40];
    char m_szVal[1];             // +0x40
};

struct SQObjectEx
{
    u32 m_nType;                 // +0x00
    u32 m_nPad;                  // +0x04
    union
    {
        void* pPtr;
        s32 nInt;
        f32 flFloat;
        SQStringMiles* pString;
        SQInstanceEx* pInstance;
    } m_Val;                     // +0x08
};

extern s32 g_nNullUserDataWarnCount;
extern "C" u8 g_HudElementTypeTag_142337A70[];
extern "C" void Script_RaiseError_1408DDB70(const char*, ...); // 0x1408ddb70

// Local copy of SQUserData_CastType (0x141056980) so the compiler can
// preserve HUD arguments in volatile registers across the type check.
static DECOMP_NOINLINE void* Hud_CastType_141056980(void* pUnused, const SQObjectEx* pObj, const SQTypeTag* pTargetType)
{
    if (!pObj)
    {
        if (g_nNullUserDataWarnCount < 1)
            g_nNullUserDataWarnCount++;
        return nullptr;
    }
    if ((pObj->m_nType & 0x00408000U) == 0)
        return nullptr;
    SQInstanceEx* pInst = pObj->m_Val.pInstance;
    void* pUserPtr = pInst->m_pUserPointer;
    if (!pUserPtr)
        return nullptr;
    if (!pTargetType)
        return pUserPtr;
    SQTypeTag* pTag = pInst->m_pClass->m_pTypeTag;
    if (pTag == pTargetType)
        return pUserPtr;
    if (((u64)pTag & 0xFFFFFFFF00000000ULL) == 0xFFF7FFF700000000ULL)
        return nullptr;
    for (SQTypeTag* pBase = pTag->m_pBase; pBase; pBase = pBase->m_pBase)
    {
        if (pBase == pTargetType)
            return pUserPtr;
    }
    return nullptr;
}

struct CHudScriptElem;
struct CClientScriptHudElement;

struct CSquirrelVMEx;
struct SQSharedStateMiles;
struct SQVMMiles
{
    u8 _pad00[0x58];
    SQObjectEx* m_pStackBase;
    SQSharedStateMiles* m_pShared;
};

extern "C" bool CSquirrelVM_PopPendingError(CSquirrelVMEx*, SQVMMiles*); // 0x141055b50

static FORCEINLINE int Hud_FinishCall(SQVMMiles* vm)
{
    byte* state = reinterpret_cast<byte*>(vm->m_pShared);
    if (!*reinterpret_cast<int*>(state + 0x4438))
        return 0;
    CSquirrelVM_PopPendingError(*reinterpret_cast<CSquirrelVMEx**>(state + 0x4428), vm);
    return -1;
}

struct HudPanelFlags
{
    virtual void vf0() = 0; virtual void vf8() = 0; virtual void vf10() = 0; virtual void vf18() = 0;
    virtual void vf20() = 0; virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0;
    virtual void vf40() = 0; virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0;
    virtual void vf60() = 0; virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0;
    virtual void vf80() = 0; virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0;
    virtual void vfa0() = 0; virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual void vfc0() = 0; virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0;
    virtual void vfe0() = 0; virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0; virtual void vf130() = 0; virtual void vf138() = 0;
    virtual void vf140() = 0; virtual void vf148() = 0; virtual void vf150(bool enabled) = 0; virtual void vf158() = 0;
    virtual void vf160() = 0; virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0;
    virtual void vf180() = 0; virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual void vf1a0() = 0; virtual void vf1a8() = 0; virtual void vf1b0() = 0; virtual void vf1b8() = 0;
    virtual void vf1c0() = 0; virtual void vf1c8() = 0; virtual void vf1d0() = 0; virtual void vf1d8() = 0;
    virtual void vf1e0() = 0; virtual void vf1e8() = 0; virtual void vf1f0(bool enabled) = 0; virtual void vf1f8() = 0;
};

static FORCEINLINE HudPanelFlags* Hud_GetPanelFlags(void* elem)
{
    return *reinterpret_cast<HudPanelFlags**>(static_cast<byte*>(elem) + 0x28);
}

extern "C" void CClientScriptHudElement_InitGridButtonsDetailed(CClientScriptHudElement* self, int nCount, int nRows, int nCols); // 0x140987ce0
extern "C" void CClientScriptHudElement_SetBarFillDirection(CHudScriptElem* self, u32 nDir); // 0x14097ffd0
extern "C" void CClientScriptHudElement_SetBarOrientation(CHudScriptElem* self, u32 nDir); // 0x140980070
extern "C" void HudElem_AnimateScale_140985CB0(void* elem, float x, float y, float duration, int mode); // 0x140985cb0
extern "C" void HudElem_Impl_14097fd60(void* elem, int x, int y); // 0x14097fd60
extern "C" void HudElem_Impl_14097fe10(void* elem, int value); // 0x14097fe10
extern "C" void HudElem_Impl_14097fef0(void* elem, int value); // 0x14097fef0
extern "C" void HudElem_Impl_140980110(void* elem, int value); // 0x140980110
extern "C" void HudElem_Impl_140980230(void* elem, void* value); // 0x140980230
extern "C" void HudElem_Impl_1409802f0(void* elem, float a, float b, float c, float d); // 0x1409802f0
extern "C" void HudElem_Impl_140981270(void* elem, void* value); // 0x140981270
extern "C" void HudElem_Impl_140981580(void* elem, int x, int y); // 0x140981580
extern "C" void HudElem_Impl_1409818d0(void* elem, int value); // 0x1409818d0
extern "C" void HudElem_Impl_1409819b0(void* elem, int value); // 0x1409819b0
extern "C" void HudElem_Impl_140981a90(void* elem, int value); // 0x140981a90
extern "C" void HudElem_Impl_140981c40(void* elem, int value); // 0x140981c40
extern "C" void HudElem_Impl_140982a60(void* elem, int value); // 0x140982a60
extern "C" void HudElem_Impl_140982da0(void* elem, int x, int y); // 0x140982da0
extern "C" void HudElem_Impl_140984620(void* elem, bool enabled); // 0x140984620
extern "C" void HudElem_Impl_1409846d0(void* elem, bool enabled); // 0x1409846d0
extern "C" void HudElem_Impl_140984790(void* elem, bool enabled); // 0x140984790
extern "C" void HudElem_Impl_1409866b0(void* elem, const char* text); // 0x1409866b0
extern "C" void HudElem_Impl_1409867d0(void* elem, const char* property, float value, float delay, float duration, int interpolator, float extra); // 0x1409867d0
extern "C" void HudElem_Impl_140986990(void* elem, void* data, bool enabled); // 0x140986990
extern "C" void HudElem_Impl_140986d10(void* elem, int index, void* data); // 0x140986d10
extern "C" void HudElem_Impl_140986e20(void* elem, int index, void* data); // 0x140986e20
extern "C" void HudElem_Impl_140986f40(void* elem, void* value); // 0x140986f40
extern "C" void HudElem_Impl_140987790(void* elem, const char* resource); // 0x140987790
extern "C" void HudElem_SetAutoText_1409736D0(void* elem, const char* text, const char* prefix, const char* suffix, int mode, float value); // 0x1409736d0
extern "C" void HudPanel_Link_1404d3730(void* panel, void* other); // 0x1404d3730
extern "C" void HudPanel_Link_1404d37b0(void* panel, void* other); // 0x1404d37b0
extern "C" void HudPanel_Link_1404d3830(void* panel, void* other); // 0x1404d3830
extern "C" void HudPanel_Link_1404d38b0(void* panel, void* other); // 0x1404d38b0
extern "C" void HudPanel_SetText_1404c95f0(void* panel, const char* text, u8 a, u8 b); // 0x1404c95f0
void HudElem_AnimSetAlphaHud2_140980790(CClientScriptHudElement* self, float a, float b, float c, float d); // 0x140980790
void HudElem_InitGridButtons_140987C30(CClientScriptHudElement* self, int nCount); // 0x140987c30
void HudElem_SetAnimParam4_140980850(CClientScriptHudElement* self, float a, float b, float c, float d); // 0x140980850
void HudElem_SetAnimParam8_140980910(CClientScriptHudElement* self, float a, float b, float c, float d); // 0x140980910
void HudElem_SetProgressBarMode_140980400(CClientScriptHudElement* self, u32 nMode); // 0x140980400
void HudElem_SetProgressBarStyle_140980540(CClientScriptHudElement* self, u32 nStyle); // 0x140980540
void HudElem_SetWorldPos_140983FD0(CClientScriptHudElement* self, const float* pPos); // 0x140983fd0

// @decomp va=0x14097de20 symbol=HudElem_Trampoline_97de20 status=cleaned name=HudElem_Trampoline_97de20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97de20(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            *reinterpret_cast<int*>(static_cast<byte*>(elem) + 0xa4) = value;
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097df70 symbol=HudElem_Trampoline_97df70 status=cleaned name=HudElem_Trampoline_97df70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97df70(SQObjectEx* obj, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            Hud_GetPanelFlags(elem)->vf150(enabled);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097e110 symbol=HudElem_Trampoline_97e110 status=cleaned name=HudElem_Trampoline_97e110 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97e110(SQObjectEx* obj, const char* text, int mode, float value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_SetAutoText_1409736D0(elem, text, "", "", mode, value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097e1a0 symbol=HudElem_Trampoline_97e1a0 status=cleaned name=HudElem_Trampoline_97e1a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97e1a0(SQObjectEx* obj, const char* text, const char* prefix, const char* suffix, int mode, float value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_SetAutoText_1409736D0(elem, text, prefix, suffix, mode, value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097ee50 symbol=HudElem_Trampoline_97ee50 status=cleaned name=HudElem_Trampoline_97ee50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97ee50(SQObjectEx* obj, float value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            *reinterpret_cast<float*>(static_cast<byte*>(elem) + 0x160) = value;
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097fd10 symbol=HudElem_Trampoline_97fd10 status=cleaned name=HudElem_Trampoline_97fd10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97fd10(SQObjectEx* obj, int x, int y)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_14097fd60(static_cast<void*>(elem), x, y);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097fdd0 symbol=HudElem_Trampoline_97fdd0 status=cleaned name=HudElem_Trampoline_97fdd0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97fdd0(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_14097fe10(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097feb0 symbol=HudElem_Trampoline_97feb0 status=cleaned name=HudElem_Trampoline_97feb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97feb0(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_14097fef0(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x14097ff90 symbol=HudElem_Trampoline_97ff90 status=cleaned name=HudElem_Trampoline_97ff90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_97ff90(SQObjectEx* obj, u32 nDir)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            CClientScriptHudElement_SetBarFillDirection(static_cast<CHudScriptElem*>(elem), nDir);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140980030 symbol=HudElem_Trampoline_980030 status=cleaned name=HudElem_Trampoline_980030 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980030(SQObjectEx* obj, u32 nDir)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            CClientScriptHudElement_SetBarOrientation(static_cast<CHudScriptElem*>(elem), nDir);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409800d0 symbol=HudElem_Trampoline_9800d0 status=cleaned name=HudElem_Trampoline_9800d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9800d0(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140980110(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409801f0 symbol=HudElem_Trampoline_9801f0 status=cleaned name=HudElem_Trampoline_9801f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9801f0(SQObjectEx* obj, void* value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140980230(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409802b0 symbol=HudElem_Trampoline_9802b0 status=cleaned name=HudElem_Trampoline_9802b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9802b0(SQObjectEx* obj, float a, float b, float c, float d)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_1409802f0(static_cast<void*>(elem), a, b, c, d);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409803c0 symbol=HudElem_Trampoline_9803c0 status=cleaned name=HudElem_Trampoline_9803c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9803c0(SQObjectEx* obj, u32 nMode)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_SetProgressBarMode_140980400(static_cast<CClientScriptHudElement*>(elem), nMode);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140980500 symbol=HudElem_Trampoline_980500 status=cleaned name=HudElem_Trampoline_980500 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980500(SQObjectEx* obj, u32 nStyle)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_SetProgressBarStyle_140980540(static_cast<CClientScriptHudElement*>(elem), nStyle);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140980640 symbol=HudElem_Trampoline_980640 status=cleaned name=HudElem_Trampoline_980640 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980640(SQObjectEx* obj, u32 mode)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            if (mode <= 2)
                *reinterpret_cast<u32*>(static_cast<byte*>(elem) + 0xb0) = mode;
            else
                Script_RaiseError_1408DDB70("Invalid screen clamp type (%d).", mode);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409806c0 symbol=HudElem_Trampoline_9806c0 status=cleaned name=HudElem_Trampoline_9806c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9806c0(SQObjectEx* obj, float x, float y, float z, float w)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            *reinterpret_cast<float*>(static_cast<byte*>(elem) + 0x100) = x;
            *reinterpret_cast<float*>(static_cast<byte*>(elem) + 0x104) = y;
            *reinterpret_cast<float*>(static_cast<byte*>(elem) + 0x108) = z;
            *reinterpret_cast<float*>(static_cast<byte*>(elem) + 0x10c) = w;
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140980750 symbol=HudElem_Trampoline_980750 status=cleaned name=HudElem_Trampoline_980750 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980750(SQObjectEx* obj, float a, float b, float c, float d)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_AnimSetAlphaHud2_140980790(static_cast<CClientScriptHudElement*>(elem), a, b, c, d);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140980810 symbol=HudElem_Trampoline_980810 status=cleaned name=HudElem_Trampoline_980810 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980810(SQObjectEx* obj, float a, float b, float c, float d)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_SetAnimParam4_140980850(static_cast<CClientScriptHudElement*>(elem), a, b, c, d);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409808d0 symbol=HudElem_Trampoline_9808d0 status=cleaned name=HudElem_Trampoline_9808d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9808d0(SQObjectEx* obj, float a, float b, float c, float d)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_SetAnimParam8_140980910(static_cast<CClientScriptHudElement*>(elem), a, b, c, d);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140980b50 symbol=HudElem_Trampoline_980b50 status=cleaned name=HudElem_Trampoline_980b50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980b50(SQObjectEx* obj, float x, float y)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            *reinterpret_cast<float*>(static_cast<byte*>(elem) + 0xb4) = x;
            *reinterpret_cast<float*>(static_cast<byte*>(elem) + 0xb8) = y;
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140980bc0 symbol=HudElem_Trampoline_980bc0 status=cleaned name=HudElem_Trampoline_980bc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_980bc0(SQObjectEx* obj, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            *reinterpret_cast<bool*>(static_cast<byte*>(elem) + 0xbc) = enabled;
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981230 symbol=HudElem_Trampoline_981230 status=cleaned name=HudElem_Trampoline_981230 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981230(SQObjectEx* obj, void* value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140981270(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981320 symbol=HudElem_Trampoline_981320 status=cleaned name=HudElem_Trampoline_981320 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981320(SQObjectEx* obj, int x, int y)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            byte** panel = reinterpret_cast<byte**>(static_cast<byte*>(elem) + 0x28);
            *reinterpret_cast<int*>(*panel + 0x13c) = x;
            *reinterpret_cast<int*>(*panel + 0x140) = y;
            HudElem_Impl_140981580(static_cast<void*>(elem), x, y);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409813a0 symbol=HudElem_Trampoline_9813a0 status=cleaned name=HudElem_Trampoline_9813a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9813a0(SQObjectEx* obj, int x, int y)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            byte** panel = reinterpret_cast<byte**>(static_cast<byte*>(elem) + 0x28);
            *reinterpret_cast<int*>(*panel + 0x144) = x;
            *reinterpret_cast<int*>(*panel + 0x148) = y;
            HudElem_Impl_140982da0(static_cast<void*>(elem), x, y);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981530 symbol=HudElem_Trampoline_981530 status=cleaned name=HudElem_Trampoline_981530 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981530(SQObjectEx* obj, int x, int y)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140981580(static_cast<void*>(elem), x, y);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981890 symbol=HudElem_Trampoline_981890 status=cleaned name=HudElem_Trampoline_981890 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981890(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_1409818d0(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981970 symbol=HudElem_Trampoline_981970 status=cleaned name=HudElem_Trampoline_981970 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981970(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_1409819b0(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981a50 symbol=HudElem_Trampoline_981a50 status=cleaned name=HudElem_Trampoline_981a50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981a50(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140981a90(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981c00 symbol=HudElem_Trampoline_981c00 status=cleaned name=HudElem_Trampoline_981c00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981c00(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140981c40(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981e60 symbol=HudElem_Trampoline_981e60 status=cleaned name=HudElem_Trampoline_981e60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_981e60(SQObjectEx* obj, int r, int g, int b, int a)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            byte* color = static_cast<byte*>(elem) + 0x134;
            color[0] = static_cast<byte>(r);
            color[1] = static_cast<byte>(g);
            color[2] = static_cast<byte>(b);
            color[3] = static_cast<byte>(a);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140981fd0 symbol=HudElem_SetAlpha_981fd0 status=cleaned name=HudElem_SetAlpha_981fd0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_SetAlpha_981fd0(SQObjectEx* obj, int a)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            volatile byte* color = static_cast<byte*>(elem) + 0x134;
            int b = color[2];
            int g = color[1];
            int r = color[0];
            color[0] = static_cast<byte>(r);
            color[1] = static_cast<byte>(g);
            color[2] = static_cast<byte>(b);
            color[3] = static_cast<byte>(a);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140982140 symbol=HudElem_Link_982140 status=cleaned name=HudElem_Link_982140 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Link_982140(byte* self, SQObjectEx* other)
{
    if (other)
    {
        if (void* elem = Hud_CastType_141056980(self, other, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudPanel_Link_1404d3730(*reinterpret_cast<void**>(self + 0x28), *reinterpret_cast<void**>(static_cast<byte*>(elem) + 0x28));
            return;
        }
    }
    HudPanel_Link_1404d3730(*reinterpret_cast<void**>(self + 0x28), nullptr);
}

// @decomp va=0x1409821f0 symbol=HudElem_Link_9821f0 status=cleaned name=HudElem_Link_9821f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Link_9821f0(byte* self, SQObjectEx* other)
{
    if (other)
    {
        if (void* elem = Hud_CastType_141056980(self, other, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudPanel_Link_1404d37b0(*reinterpret_cast<void**>(self + 0x28), *reinterpret_cast<void**>(static_cast<byte*>(elem) + 0x28));
            return;
        }
    }
    HudPanel_Link_1404d37b0(*reinterpret_cast<void**>(self + 0x28), nullptr);
}

// @decomp va=0x1409822a0 symbol=HudElem_Link_9822a0 status=cleaned name=HudElem_Link_9822a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Link_9822a0(byte* self, SQObjectEx* other)
{
    if (other)
    {
        if (void* elem = Hud_CastType_141056980(self, other, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudPanel_Link_1404d3830(*reinterpret_cast<void**>(self + 0x28), *reinterpret_cast<void**>(static_cast<byte*>(elem) + 0x28));
            return;
        }
    }
    HudPanel_Link_1404d3830(*reinterpret_cast<void**>(self + 0x28), nullptr);
}

// @decomp va=0x140982350 symbol=HudElem_Link_982350 status=cleaned name=HudElem_Link_982350 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Link_982350(byte* self, SQObjectEx* other)
{
    if (other)
    {
        if (void* elem = Hud_CastType_141056980(self, other, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudPanel_Link_1404d38b0(*reinterpret_cast<void**>(self + 0x28), *reinterpret_cast<void**>(static_cast<byte*>(elem) + 0x28));
            return;
        }
    }
    HudPanel_Link_1404d38b0(*reinterpret_cast<void**>(self + 0x28), nullptr);
}

// @decomp va=0x140982a20 symbol=HudElem_Trampoline_982a20 status=cleaned name=HudElem_Trampoline_982a20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_982a20(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140982a60(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140982ae0 symbol=HudElem_Trampoline_982ae0 status=cleaned name=HudElem_Trampoline_982ae0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_982ae0(SQObjectEx* obj, int value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            byte* panel = *reinterpret_cast<byte**>(static_cast<byte*>(elem) + 0x28);
            *reinterpret_cast<float*>(panel + 0x204) = static_cast<float>(value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140982d50 symbol=HudElem_Trampoline_982d50 status=cleaned name=HudElem_Trampoline_982d50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_982d50(SQObjectEx* obj, int x, int y)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140982da0(static_cast<void*>(elem), x, y);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140983d70 symbol=HudElem_Trampoline_983d70 status=cleaned name=HudElem_Trampoline_983d70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_983d70(SQObjectEx* obj, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            *reinterpret_cast<bool*>(static_cast<byte*>(elem) + 0x11d) = enabled;
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140983f90 symbol=HudElem_Trampoline_983f90 status=cleaned name=HudElem_Trampoline_983f90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_983f90(SQObjectEx* obj, const float* pPos)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_SetWorldPos_140983FD0(static_cast<CClientScriptHudElement*>(elem), pPos);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409845d0 symbol=HudElem_Trampoline_9845d0 status=cleaned name=HudElem_Trampoline_9845d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_9845d0(SQObjectEx* obj, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140984620(static_cast<void*>(elem), enabled);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140984680 symbol=HudElem_Trampoline_984680 status=cleaned name=HudElem_Trampoline_984680 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_984680(SQObjectEx* obj, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_1409846d0(static_cast<void*>(elem), enabled);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140984740 symbol=HudElem_Trampoline_984740 status=cleaned name=HudElem_Trampoline_984740 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_984740(SQObjectEx* obj, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140984790(static_cast<void*>(elem), enabled);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140984cb0 symbol=HudElem_Trampoline_984cb0 status=cleaned name=HudElem_Trampoline_984cb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_984cb0(SQObjectEx* obj, const char* text)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            byte* panel = *reinterpret_cast<byte**>(static_cast<byte*>(elem) + 0x28);
            HudPanel_SetText_1404c95f0(panel, text, panel[0x119], panel[0x118]);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140985ae0 symbol=HudElem_Trampoline_985ae0 status=cleaned name=HudElem_Trampoline_985ae0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_985ae0(SQObjectEx* obj, float duration, int mode)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_AnimateScale_140985CB0(elem, 1.0f, 1.0f, duration, mode);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140986670 symbol=HudElem_Trampoline_986670 status=cleaned name=HudElem_Trampoline_986670 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_986670(SQObjectEx* obj, const char* text)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_1409866b0(static_cast<void*>(elem), text);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140986790 symbol=HudElem_Trampoline_986790 status=cleaned name=HudElem_Trampoline_986790 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_986790(SQObjectEx* obj, const char* property, float value, float delay, float duration, int interpolator, float extra)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_1409867d0(static_cast<void*>(elem), property, value, delay, duration, interpolator, extra);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140986940 symbol=HudElem_Trampoline_986940 status=cleaned name=HudElem_Trampoline_986940 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_986940(SQObjectEx* obj, void* data, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140986990(static_cast<void*>(elem), data, enabled);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140986cc0 symbol=HudElem_Trampoline_986cc0 status=cleaned name=HudElem_Trampoline_986cc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_986cc0(SQObjectEx* obj, int index, void* data)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140986d10(static_cast<void*>(elem), index, data);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140986dd0 symbol=HudElem_Trampoline_986dd0 status=cleaned name=HudElem_Trampoline_986dd0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_986dd0(SQObjectEx* obj, int index, void* data)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140986e20(static_cast<void*>(elem), index, data);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140986f00 symbol=HudElem_Trampoline_986f00 status=cleaned name=HudElem_Trampoline_986f00 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_986f00(SQObjectEx* obj, void* value)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140986f40(static_cast<void*>(elem), value);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140987090 symbol=HudElem_Trampoline_987090 status=cleaned name=HudElem_Trampoline_987090 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_987090(SQObjectEx* obj, bool enabled)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            Hud_GetPanelFlags(elem)->vf1f0(enabled);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140987750 symbol=HudElem_Trampoline_987750 status=cleaned name=HudElem_Trampoline_987750 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_987750(SQObjectEx* obj, const char* resource)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140987790(static_cast<void*>(elem), resource);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140987bf0 symbol=HudElem_Trampoline_987bf0 status=cleaned name=HudElem_Trampoline_987bf0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_987bf0(SQObjectEx* obj, int nCount)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_InitGridButtons_140987C30(static_cast<CClientScriptHudElement*>(elem), nCount);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x140987c90 symbol=HudElem_Trampoline_987c90 status=cleaned name=HudElem_Trampoline_987c90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Trampoline_987c90(SQObjectEx* obj, int nCount, int nRows, int nCols)
{
    if (obj)
    {
        if (void* elem = Hud_CastType_141056980(obj, obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            CClientScriptHudElement_InitGridButtonsDetailed(static_cast<CClientScriptHudElement*>(elem), nCount, nRows, nCols);
            return;
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
}

// @decomp va=0x1409b7630 symbol=HudElem_Native_9b7630 status=cleaned name=HudElem_Native_9b7630 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_Native_9b7630(SQVMMiles* vm)
{
    const SQObjectEx* stack = vm->m_pStackBase;
    SQObjectEx obj = stack[1];
    const int value = stack[2].m_Val.nInt;
    if (obj.m_nType != 0x01000001)
    {
        if (void* elem = Hud_CastType_141056980(vm, &obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            Hud_GetPanelFlags(elem)->vf1f0(value != 0);
            return Hud_FinishCall(vm);
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
    return Hud_FinishCall(vm);
}

// @decomp va=0x1409b9780 symbol=HudElem_Native_9b9780 status=cleaned name=HudElem_Native_9b9780 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_Native_9b9780(SQVMMiles* vm)
{
    const SQObjectEx* stack = vm->m_pStackBase;
    SQObjectEx obj = stack[1];
    const int value = stack[2].m_Val.nInt;
    if (obj.m_nType != 0x01000001)
    {
        if (void* elem = Hud_CastType_141056980(vm, &obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_1409846d0(static_cast<void*>(elem), value != 0);
            return Hud_FinishCall(vm);
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
    return Hud_FinishCall(vm);
}

// @decomp va=0x1409b9810 symbol=HudElem_Native_9b9810 status=cleaned name=HudElem_Native_9b9810 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_Native_9b9810(SQVMMiles* vm)
{
    const SQObjectEx* stack = vm->m_pStackBase;
    SQObjectEx obj = stack[1];
    const int value = stack[2].m_Val.nInt;
    if (obj.m_nType != 0x01000001)
    {
        if (void* elem = Hud_CastType_141056980(vm, &obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140984790(static_cast<void*>(elem), value != 0);
            return Hud_FinishCall(vm);
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
    return Hud_FinishCall(vm);
}

// @decomp va=0x1409b98a0 symbol=HudElem_Native_9b98a0 status=cleaned name=HudElem_Native_9b98a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_Native_9b98a0(SQVMMiles* vm)
{
    const SQObjectEx* stack = vm->m_pStackBase;
    SQObjectEx obj = stack[1];
    const int value = stack[2].m_Val.nInt;
    if (obj.m_nType != 0x01000001)
    {
        if (void* elem = Hud_CastType_141056980(vm, &obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            HudElem_Impl_140984620(static_cast<void*>(elem), value != 0);
            return Hud_FinishCall(vm);
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
    return Hud_FinishCall(vm);
}

// @decomp va=0x1409ba150 symbol=HudElem_Native_9ba150 status=cleaned name=HudElem_Native_9ba150 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_Native_9ba150(SQVMMiles* vm)
{
    const SQObjectEx* stack = vm->m_pStackBase;
    SQObjectEx obj = stack[1];
    const int value = stack[2].m_Val.nInt;
    if (obj.m_nType != 0x01000001)
    {
        if (void* elem = Hud_CastType_141056980(vm, &obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            static_cast<byte*>(elem)[0x11d] = value != 0;
            return Hud_FinishCall(vm);
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
    return Hud_FinishCall(vm);
}

// @decomp va=0x1409bc150 symbol=HudElem_Native_9bc150 status=cleaned name=HudElem_Native_9bc150 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_Native_9bc150(SQVMMiles* vm)
{
    const SQObjectEx* stack = vm->m_pStackBase;
    SQObjectEx obj = stack[1];
    const int value = stack[2].m_Val.nInt;
    if (obj.m_nType != 0x01000001)
    {
        if (void* elem = Hud_CastType_141056980(vm, &obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            static_cast<byte*>(elem)[0xbc] = value != 0;
            return Hud_FinishCall(vm);
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
    return Hud_FinishCall(vm);
}

// @decomp va=0x1409be070 symbol=HudElem_Native_9be070 status=cleaned name=HudElem_Native_9be070 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int HudElem_Native_9be070(SQVMMiles* vm)
{
    const SQObjectEx* stack = vm->m_pStackBase;
    SQObjectEx obj = stack[1];
    const int value = stack[2].m_Val.nInt;
    if (obj.m_nType != 0x01000001)
    {
        if (void* elem = Hud_CastType_141056980(vm, &obj, reinterpret_cast<SQTypeTag*>(g_HudElementTypeTag_142337A70)))
        {
            Hud_GetPanelFlags(elem)->vf150(value != 0);
            return Hud_FinishCall(vm);
        }
    }
    Script_RaiseError_1408DDB70("First parameter is not a hud element");
    return Hud_FinishCall(vm);
}
