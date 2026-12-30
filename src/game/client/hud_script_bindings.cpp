#include "tier0/platform.h"
#include "vscript/script_cast.h"
#include "vscript/script_diagnostics.h"
#include "vscript/native_calls.h"

// ---------------------------------------------------------------------------
// Source Engine Squirrel HUD element native bindings, entity-bound HUD
// script methods, visgroup visibility controls, and remote function registration
// ---------------------------------------------------------------------------

class IHudAutoTextBind
{
public:
    virtual void Destroy(int flags) = 0; // +0x00
    bool m_bEnabled;                     // +0x08
};

class IVGuiBindPanel
{
public:
    virtual void* GetVPanel() = 0; // +0x00
    virtual void vf08() = 0; virtual void vf10() = 0; virtual void vf18() = 0; virtual void vf20() = 0;
    virtual void vf28() = 0; virtual void vf30() = 0; virtual void vf38() = 0; virtual void vf40() = 0;
    virtual void vf48() = 0; virtual void vf50() = 0; virtual void vf58() = 0; virtual void vf60() = 0;
    virtual void vf68() = 0; virtual void vf70() = 0; virtual void vf78() = 0; virtual void vf80() = 0;
    virtual void vf88() = 0; virtual void vf90() = 0; virtual void vf98() = 0; virtual void vfa0() = 0;
    virtual void vfa8() = 0; virtual void vfb0() = 0; virtual void vfb8() = 0;
    virtual const char* GetName() = 0; // +0xc0
    virtual void vfc8() = 0; virtual void vfd0() = 0; virtual void vfd8() = 0; virtual void vfe0() = 0;
    virtual void vfe8() = 0; virtual void vff0() = 0; virtual void vff8() = 0; virtual void vf100() = 0;
    virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0; virtual void vf120() = 0;
    virtual void vf128() = 0; virtual void vf130() = 0;
    virtual bool IsVisible() = 0; // +0x138
    virtual void vf140() = 0;
    virtual bool IsMouseInputEnabled() = 0; // +0x148
    virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0; virtual void vf168() = 0;
    virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0; virtual void vf188() = 0;
    virtual void vf190() = 0; virtual void vf198() = 0; virtual void vf1a0() = 0; virtual void vf1a8() = 0;
    virtual void vf1b0() = 0; virtual void vf1b8() = 0; virtual void vf1c0() = 0; virtual void vf1c8() = 0;
    virtual void vf1d0() = 0; virtual void vf1d8() = 0; virtual void vf1e0() = 0; virtual void vf1e8() = 0;
    virtual void vf1f0() = 0;
    virtual bool IsEnabled() = 0; // +0x1f8
    virtual void vf200() = 0; virtual void vf208() = 0; virtual void vf210() = 0; virtual void vf218() = 0;
    virtual void vf220() = 0; virtual void vf228() = 0;
    virtual bool HasFocus() = 0; // +0x230
    virtual void vf238() = 0; virtual void vf240() = 0; virtual void vf248() = 0; virtual void vf250() = 0;
    virtual void vf258() = 0; virtual void vf260() = 0; virtual void vf268() = 0; virtual void vf270() = 0;
    virtual void vf278() = 0; virtual void vf280() = 0; virtual void vf288() = 0; virtual void vf290() = 0;
    virtual void vf298() = 0; virtual void vf2a0() = 0; virtual void vf2a8() = 0; virtual void vf2b0() = 0;
    virtual void vf2b8() = 0; virtual void vf2c0() = 0; virtual void vf2c8() = 0; virtual void vf2d0() = 0;
    virtual void vf2d8() = 0; virtual void vf2e0() = 0; virtual void vf2e8() = 0; virtual void vf2f0() = 0;
    virtual void vf2f8() = 0; virtual void vf300() = 0; virtual void vf308() = 0; virtual void vf310() = 0;
    virtual void vf318() = 0; virtual void vf320() = 0; virtual void vf328() = 0; virtual void vf330() = 0;
    virtual void vf338() = 0; virtual void vf340() = 0; virtual void vf348() = 0; virtual void vf350() = 0;
    virtual void vf358() = 0; virtual void vf360() = 0; virtual void vf368() = 0; virtual void vf370() = 0;
    virtual void vf378() = 0; virtual void vf380() = 0; virtual void vf388() = 0; virtual void vf390() = 0;
    virtual void vf398() = 0; virtual void vf3a0() = 0; virtual void vf3a8() = 0; virtual void vf3b0() = 0;
    virtual void vf3b8() = 0; virtual void vf3c0() = 0; virtual void vf3c8() = 0; virtual void vf3d0() = 0;
    virtual void vf3d8() = 0; virtual void vf3e0() = 0; virtual void vf3e8() = 0; virtual void vf3f0() = 0;
    virtual void vf3f8() = 0; virtual void vf400() = 0; virtual void vf408() = 0; virtual void vf410() = 0;
    virtual void vf418() = 0; virtual void vf420() = 0; virtual void vf428() = 0; virtual void vf430() = 0;
    virtual void vf438() = 0; virtual void vf440() = 0; virtual void vf448() = 0; virtual void vf450() = 0;
    virtual void vf458() = 0; virtual void vf460() = 0; virtual void vf468() = 0; virtual void vf470() = 0;
    virtual void vf478() = 0; virtual void vf480() = 0; virtual void vf488() = 0; virtual void vf490() = 0;
    virtual void vf498() = 0; virtual void vf4a0() = 0; virtual void vf4a8() = 0; virtual void vf4b0() = 0;
    virtual void vf4b8() = 0; virtual void vf4c0() = 0; virtual void vf4c8() = 0; virtual void vf4d0() = 0;
    virtual void vf4d8() = 0; virtual void vf4e0() = 0; virtual void vf4e8() = 0; virtual void vf4f0() = 0;
    virtual void vf4f8() = 0; virtual void vf500() = 0; virtual void vf508() = 0; virtual void vf510() = 0;
    virtual void vf518() = 0; virtual void vf520() = 0; virtual void vf528() = 0; virtual void vf530() = 0;
    virtual void vf538() = 0; virtual void vf540() = 0; virtual void vf548() = 0; virtual void vf550() = 0;
    virtual void vf558() = 0; virtual void vf560() = 0; virtual void vf568() = 0; virtual void vf570() = 0;
    virtual void vf578() = 0; virtual void vf580() = 0; virtual void vf588() = 0; virtual void vf590() = 0;
    virtual void vf598() = 0; virtual void vf5a0() = 0; virtual void vf5a8() = 0; virtual void vf5b0() = 0;
    virtual void vf5b8() = 0; virtual void vf5c0() = 0; virtual void vf5c8() = 0; virtual void vf5d0() = 0;
    virtual void vf5d8() = 0; virtual void vf5e0() = 0; virtual void vf5e8() = 0; virtual void vf5f0() = 0;
    virtual void vf5f8() = 0; virtual void vf600() = 0;
    virtual bool IsLabel() = 0; // +0x608
    virtual void vf610() = 0; virtual void vf618() = 0; virtual void vf620() = 0; virtual void vf628() = 0;
    virtual void vf630() = 0; virtual void vf638() = 0; virtual void vf640() = 0; virtual void vf648() = 0;
    virtual void vf650() = 0;
    virtual bool IsImagePanel() = 0; // +0x658

    u8 pad08[0x100];
    u8 m_nPanelFlags; // +0x108
    u8 pad109[0xfb];
    float m_flAlpha;  // +0x204
};

struct CHudElemBind
{
    u8 pad00[0x28];
    IVGuiBindPanel* m_pPanel; // +0x28
    void* m_pScriptObject;    // +0x30
    void* m_pHud;             // +0x38
    u8 pad40[0x68];
    u32 m_nElementFlags;      // +0xa8
    u8 pad_ac[0x08];
    float m_flClampX;         // +0xb4
    float m_flClampY;         // +0xb8
    u8 pad_bc;
    bool m_bFlagBD;           // +0xbd
    u8 pad_be[0x5e];
    bool m_bHasEntity;        // +0x11c
    u8 pad11d[0x3b];
    IHudAutoTextBind* m_pAutoText; // +0x158
    float m_flAutoTextScale;  // +0x160
};

struct SQStrBind_t
{
    u8 pad00[0x40];
    char m_szText[1]; // +0x40
};

struct SQObjBind_t
{
    u32 m_nType;  // +0x00
    u32 m_nFlags; // +0x04
    union {
        u64 m_uVal;
        int m_nInt;
        float m_flFloat;
        SQStrBind_t* m_pStr;
    };            // +0x08
};

struct SQSharedBind_t
{
    u8 pad00[0x4428];
    void* m_pErrorCtx; // +0x4428
    u8 pad4430[0x08];
    int m_nErrorFlag;  // +0x4438
};

struct SQVMBind_t
{
    u8 pad00[0x58];
    SQObjBind_t* m_pStackBase;  // +0x58
    SQSharedBind_t* m_pShared;  // +0x60
};

extern "C" {
extern u8 g_HudBindTypeTag[];
extern const char g_szBindEnableAutoTextErr[];
extern const char g_szBindDisableAutoTextErr[];
extern int g_nRemoteRegStage;
extern u32 g_uRemoteRegChecksumBase;
extern u32 g_uRemoteRegChecksum;
extern u32 g_uRemoteRegSaltA;
extern u32 g_uRemoteRegSaltB;
extern u64 g_uRemoteRegLevelSlot;
extern int g_nHudVisGroupCount;
extern bool g_bHudVisGroupVisible[];

void sq_pushstring_bind(SQVMBind_t* sqvm, const char* pszStr, int nLen);
void sq_pushhudobj_bind(SQVMBind_t* sqvm, void* pObj);

// Hud element impl targets
void Bind_PanelClearRui(IVGuiBindPanel* pPanel);
void Bind_PanelSetRuiA(IVGuiBindPanel* pPanel, int nA, bool bB);
const char* Bind_GetTextEntryStr(CHudElemBind* pElem);
void Bind_Impl_986c40(void* pElem);
const char* Bind_Impl_983550(SQObjBind_t* pObj);
const char* Bind_Impl_984ad0(CHudElemBind* pElem);
void* Bind_Impl_984a20(void* pElem);
bool Bind_Impl_9844f0(void* pElem);
bool Bind_Impl_984580(void* pElem);
bool Bind_Impl_9843e0(SQObjBind_t* pObj);
void Bind_Impl_981760(void* pElem);
void Bind_Impl_9816a0(void* pElem);
const char* Bind_Impl_97e020(SQObjBind_t* pObj);
void Bind_Impl_97ddc0(CHudElemBind* pElem);
void Bind_DestroyHudElem(void* pHud, CHudElemBind* pElem);
void Bind_RemoteRegFuncName(SQVMBind_t* sqvm, const char* pszName);
void Bind_RemoteBeginReg();

void Bind_Impl_987c30(void* pEnt, int nArg);
void Bind_Impl_987980(void* pEnt);
void Bind_Impl_987790(void* pEnt, const char* pszStr);
void Bind_Impl_987280(void* pEnt);
void Bind_Impl_987230(void* pEnt);
bool Bind_Impl_9871b0(void* pEnt);
bool Bind_Impl_987140(void* pEnt);
void Bind_Impl_9870e0(void* pEnt, bool bVal);
bool Bind_Impl_987080(void* pEnt);
void* Bind_Impl_98e0f0(void* pEnt);
bool Bind_Impl_98dfb0(void* pEnt, const char* pszStr);
void* Bind_Impl_98de40(void* pEnt, const char* pszStr);
void Bind_Impl_982ff0(void* pEnt, float flVal);
void Bind_Impl_982f70(void* pEnt, int nVal);
void Bind_Impl_982ec0(void* pEnt, int nVal);
void Bind_Impl_982da0(void* pEnt, int nA, int nB);
void Bind_Impl_981bb0(void* pEnt, int nVal);
void Bind_Impl_981580(void* pEnt, int nX, int nY);
void Bind_Impl_986990(void* pEnt, const char* pszStr, bool bFlag);
void Bind_Impl_981270(void* pEnt, const char* pszStr);
void Bind_Impl_9868f0(void* pEnt, const char* pszStr);
void Bind_Impl_985b30(void* pEnt, float flDuration, int nInterp);
void Bind_Impl_9854d0(void* pEnt, float flDuration, int nInterp);
void Bind_Impl_984d00(void* pEnt, const char* pszStr);
void* Bind_Impl_984920(void* pEnt, int nIndex);
void Bind_Impl_9846d0(void* pEnt, bool bFlag);
void Bind_Impl_984790(void* pEnt, bool bFlag);
void Bind_Impl_984620(void* pEnt, bool bFlag);
bool Bind_Impl_984460(void* pEnt);
void Bind_Impl_985030(CHudElemBind* pElem, float flScaleY);
void Bind_Impl_984ee0(CHudElemBind* pElem, float flScaleX);
void Bind_Impl_984d60(CHudElemBind* pElem, float flScaleX, float flScaleY);
void Bind_Impl_9804a0(CHudElemBind* pElem, float flVal);
void Bind_Impl_97fb70(CHudElemBind* pElem, float a1, float a2, float a3);
void Bind_Impl_97fa60(CHudElemBind* pElem, float a1, float a2);
void Bind_Impl_97f9b0(CHudElemBind* pElem, float flProgress);
void Bind_Impl_9809d0(CHudElemBind* pElem, float a1, float a2, float a3);
}

static DECOMP_FORCEINLINE int SQ_ReturnVoidOrErr(SQVMBind_t* sqvm)
{
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 0;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}

static DECOMP_FORCEINLINE int SQ_ReturnOneOrErr(SQVMBind_t* sqvm)
{
    if (!sqvm->m_pShared->m_nErrorFlag)
    {
        return 1;
    }
    ScriptNative::PopPendingError(sqvm->m_pShared->m_pErrorCtx, sqvm);
    return -1;
}

// @decomp va=0x1409b6e70 symbol=SQ_HudNative_9b6e70 status=cleaned name=sub_1409b6e70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b6e70(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            Bind_PanelClearRui(pElem->m_pPanel);
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409b6ef0 symbol=SQ_HudNative_9b6ef0 status=cleaned name=sub_1409b6ef0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b6ef0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            Bind_PanelSetRuiA(pElem->m_pPanel, 1, true);
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409b7380 symbol=SQ_HudNative_9b7380 status=cleaned name=sub_1409b7380 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b7380(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    const char* pszRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pszRes = Bind_GetTextEntryStr(pElem);
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pszRes = "";
push_res:
    sq_pushstring_bind(sqvm, pszRes, -1);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b7420 symbol=SQ_HudNative_9b7420 status=cleaned name=sub_1409b7420 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b7420(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pElem->m_pPanel->m_nPanelFlags &= 0xEF;
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409b74a0 symbol=SQ_HudNative_9b74a0 status=cleaned name=sub_1409b74a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b74a0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pElem->m_pPanel->m_nPanelFlags |= 0x10;
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409b7590 symbol=SQ_HudNative_9b7590 status=cleaned name=sub_1409b7590 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b7590(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = pElem->m_pPanel->HasFocus();
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b76c0 symbol=SQ_HudNative_9b76c0 status=cleaned name=sub_1409b76c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b76c0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = pElem->m_pPanel->IsEnabled();
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b7890 symbol=SQ_HudNative_9b7890 status=cleaned name=sub_1409b7890 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b7890(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            Bind_Impl_986c40(pElem);
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409b80e0 symbol=SQ_HudNative_9b80e0 status=cleaned name=sub_1409b80e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b80e0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    SQObjBind_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    const char* pszRes = Bind_Impl_983550(pObj);
    sq_pushstring_bind(sqvm, pszRes, -1);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b94f0 symbol=SQ_HudNative_9b94f0 status=cleaned name=sub_1409b94f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b94f0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    const char* pszRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pszRes = Bind_Impl_984ad0(pElem);
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pszRes = nullptr;
push_res:
    sq_pushstring_bind(sqvm, pszRes, -1);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b9590 symbol=SQ_HudNative_9b9590 status=cleaned name=sub_1409b9590 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b9590(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    void* pRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pRes = Bind_Impl_984a20(pElem);
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pRes = nullptr;
push_res:
    sq_pushhudobj_bind(sqvm, pRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b9930 symbol=SQ_HudNative_9b9930 status=cleaned name=sub_1409b9930 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b9930(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = Bind_Impl_9844f0(pElem);
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b99c0 symbol=SQ_HudNative_9b99c0 status=cleaned name=sub_1409b99c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b99c0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = Bind_Impl_984580(pElem);
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b9a50 symbol=SQ_HudNative_9b9a50 status=cleaned name=sub_1409b9a50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b9a50(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    SQObjBind_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    bool bRes = Bind_Impl_9843e0(pObj);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409b9ac0 symbol=SQ_HudNative_9b9ac0 status=cleaned name=sub_1409b9ac0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b9ac0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            Bind_Impl_981760(pElem);
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409b9b40 symbol=SQ_HudNative_9b9b40 status=cleaned name=sub_1409b9b40 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9b9b40(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            Bind_Impl_9816a0(pElem);
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409ba030 symbol=SQ_HudNative_9ba030 status=cleaned name=sub_1409ba030 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9ba030(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pElem->m_nElementFlags &= ~1u;
            pElem->m_bHasEntity = false;
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bbf80 symbol=SQ_HudNative_9bbf80 status=cleaned name=sub_1409bbf80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9bbf80(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = pElem->m_pPanel->IsImagePanel();
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bc020 symbol=SQ_HudNative_9bc020 status=cleaned name=sub_1409bc020 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9bc020(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = pElem->m_pPanel->IsLabel();
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bc1e0 symbol=SQ_HudNative_9bc1e0 status=cleaned name=sub_1409bc1e0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9bc1e0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pElem->m_pPanel->m_flAlpha = 255.0f;
            pElem->m_nElementFlags &= ~0x10u;
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bd900 symbol=SQ_HudNative_9bd900 status=cleaned name=sub_1409bd900 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9bd900(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            if (!pElem->m_pAutoText)
            {
                DevWarning_8ddb70(g_szBindDisableAutoTextErr);
            }
            else
            {
                pElem->m_pAutoText->m_bEnabled = false;
            }
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bd990 symbol=SQ_HudNative_9bd990 status=cleaned name=sub_1409bd990 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9bd990(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            if (!pElem->m_pAutoText)
            {
                DevWarning_8ddb70(g_szBindEnableAutoTextErr);
            }
            else
            {
                pElem->m_pAutoText->m_bEnabled = true;
            }
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bddf0 symbol=SQ_HudNative_9bddf0 status=cleaned name=sub_1409bddf0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9bddf0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    SQObjBind_t* pObj = (obj.m_nType == 0x1000001u) ? nullptr : &obj;
    const char* pszRes = Bind_Impl_97e020(pObj);
    sq_pushstring_bind(sqvm, pszRes, -1);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bde70 symbol=SQ_HudNative_9bde70 status=cleaned name=sub_1409bde70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9bde70(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    const char* pszRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            pszRes = pElem->m_pPanel->GetName();
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    pszRes = "";
push_res:
    sq_pushstring_bind(sqvm, pszRes, -1);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409be100 symbol=SQ_HudNative_9be100 status=cleaned name=sub_1409be100 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9be100(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = pElem->m_pPanel->IsMouseInputEnabled();
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409be1a0 symbol=SQ_HudNative_9be1a0 status=cleaned name=sub_1409be1a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9be1a0(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    bool bRes;
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            bRes = pElem->m_pPanel->IsVisible();
            goto push_res;
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    bRes = false;
push_res:
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409be240 symbol=SQ_HudNative_9be240 status=cleaned name=sub_1409be240 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9be240(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            Bind_Impl_97ddc0(pElem);
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409be420 symbol=SQ_HudNative_9be420 status=cleaned name=sub_1409be420 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudNative_9be420(SQVMBind_t* sqvm)
{
    SQObjBind_t obj = sqvm->m_pStackBase[1];
    if (obj.m_nType != 0x1000001u)
    {
        CHudElemBind* pElem = ScriptNative::Cast<CHudElemBind>(sqvm, &obj, g_HudBindTypeTag);
        if (pElem)
        {
            Bind_DestroyHudElem(pElem->m_pHud, pElem);
            return SQ_ReturnVoidOrErr(sqvm);
        }
    }
    DevWarning_8ddb70("First parameter is not a hud element");
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409be5c0 symbol=SQ_Remote_RegisterFunction status=cleaned name=sub_1409be5c0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_Remote_RegisterFunction(SQVMBind_t* sqvm)
{
    Bind_RemoteRegFuncName(sqvm, sqvm->m_pStackBase[1].m_pStr->m_szText);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409be6a0 symbol=SQ_Remote_BeginRegisteringFunctions status=cleaned name=sub_1409be6a0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_Remote_BeginRegisteringFunctions(SQVMBind_t* sqvm)
{
    Bind_RemoteBeginReg();
    return SQ_ReturnVoidOrErr(sqvm);
}

// ---------------------------------------------------------------------------
// Entity-bound Squirrel HUD element method wrappers (0x1409bea10..0x1409bffe0)
// ---------------------------------------------------------------------------

// @decomp va=0x1409bea10 symbol=SQ_HudEnt_9bea10 status=cleaned name=sub_1409bea10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bea10(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nArg = (base[1].m_nType == 0x5000002u) ? base[1].m_nInt : (int)base[1].m_flFloat;
    Bind_Impl_987c30(pEnt, nArg);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bea80 symbol=SQ_HudEnt_9bea80 status=cleaned name=sub_1409bea80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bea80(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_987980(pEnt);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bead0 symbol=SQ_HudEnt_9bead0 status=cleaned name=sub_1409bead0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bead0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_987790(pEnt, sqvm->m_pStackBase[1].m_pStr->m_szText);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bebc0 symbol=SQ_HudEnt_9bebc0 status=cleaned name=sub_1409bebc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bebc0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_987280(pEnt);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bec10 symbol=SQ_HudEnt_9bec10 status=cleaned name=sub_1409bec10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bec10(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_987230(pEnt);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bec60 symbol=SQ_HudEnt_9bec60 status=cleaned name=sub_1409bec60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bec60(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    bool bRes = Bind_Impl_9871b0(pEnt);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409becc0 symbol=SQ_HudEnt_9becc0 status=cleaned name=sub_1409becc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9becc0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    bool bRes = Bind_Impl_987140(pEnt);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bed20 symbol=SQ_HudEnt_9bed20 status=cleaned name=sub_1409bed20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bed20(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_9870e0(pEnt, sqvm->m_pStackBase[1].m_nInt != 0);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bed80 symbol=SQ_HudEnt_9bed80 status=cleaned name=sub_1409bed80 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bed80(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    bool bRes = Bind_Impl_987080(pEnt);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bee60 symbol=SQ_HudEnt_9bee60 status=cleaned name=sub_1409bee60 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bee60(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_986c40(pEnt);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf070 symbol=SQ_HudEnt_9bf070 status=cleaned name=sub_1409bf070 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf070(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    void* pRes = Bind_Impl_98e0f0(pEnt);
    sq_pushhudobj_bind(sqvm, pRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bf0d0 symbol=SQ_HudEnt_9bf0d0 status=cleaned name=sub_1409bf0d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf0d0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    bool bRes = Bind_Impl_98dfb0(pEnt, sqvm->m_pStackBase[1].m_pStr->m_szText);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bf140 symbol=SQ_HudEnt_9bf140 status=cleaned name=sub_1409bf140 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf140(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    void* pRes = Bind_Impl_98de40(pEnt, sqvm->m_pStackBase[1].m_pStr->m_szText);
    sq_pushhudobj_bind(sqvm, pRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bf1b0 symbol=SQ_HudEnt_9bf1b0 status=cleaned name=sub_1409bf1b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf1b0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    float flVal = (base[1].m_nType == 0x5000004u) ? base[1].m_flFloat : (float)base[1].m_nInt;
    Bind_Impl_982ff0(pEnt, flVal);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf2d0 symbol=SQ_HudEnt_9bf2d0 status=cleaned name=sub_1409bf2d0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf2d0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nArg = (base[1].m_nType == 0x5000002u) ? base[1].m_nInt : (int)base[1].m_flFloat;
    Bind_Impl_982f70(pEnt, nArg);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf340 symbol=SQ_HudEnt_9bf340 status=cleaned name=sub_1409bf340 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf340(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nArg = (base[1].m_nType == 0x5000002u) ? base[1].m_nInt : (int)base[1].m_flFloat;
    Bind_Impl_982ec0(pEnt, nArg);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf3b0 symbol=SQ_HudEnt_9bf3b0 status=cleaned name=sub_1409bf3b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf3b0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nB = (base[2].m_nType == 0x5000002u) ? base[2].m_nInt : (int)base[2].m_flFloat;
    int nA = (base[1].m_nType == 0x5000002u) ? base[1].m_nInt : (int)base[1].m_flFloat;
    Bind_Impl_982da0(pEnt, nA, nB);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf500 symbol=SQ_HudEnt_9bf500 status=cleaned name=sub_1409bf500 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf500(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nArg = (base[1].m_nType == 0x5000002u) ? base[1].m_nInt : (int)base[1].m_flFloat;
    Bind_Impl_981bb0(pEnt, nArg);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf570 symbol=SQ_HudEnt_9bf570 status=cleaned name=sub_1409bf570 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf570(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nY = (base[2].m_nType == 0x5000002u) ? base[2].m_nInt : (int)base[2].m_flFloat;
    int nX = (base[1].m_nType == 0x5000002u) ? base[1].m_nInt : (int)base[1].m_flFloat;
    Bind_Impl_981580(pEnt, nX, nY);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf880 symbol=SQ_HudEnt_9bf880 status=cleaned name=sub_1409bf880 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf880(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    Bind_Impl_986990(pEnt, base[1].m_pStr->m_szText, base[2].m_nInt != 0);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf8f0 symbol=SQ_HudEnt_9bf8f0 status=cleaned name=sub_1409bf8f0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf8f0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_981270(pEnt, sqvm->m_pStackBase[1].m_pStr->m_szText);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf950 symbol=SQ_HudEnt_9bf950 status=cleaned name=sub_1409bf950 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf950(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_9868f0(pEnt, sqvm->m_pStackBase[1].m_pStr->m_szText);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bf9b0 symbol=SQ_HudEnt_9bf9b0 status=cleaned name=sub_1409bf9b0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bf9b0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nInterp = (base[2].m_nType == 0x5000002u) ? base[2].m_nInt : (int)base[2].m_flFloat;
    float flDur = (base[1].m_nType == 0x5000004u) ? base[1].m_flFloat : (float)base[1].m_nInt;
    Bind_Impl_985b30(pEnt, flDur, nInterp);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bfa40 symbol=SQ_HudEnt_9bfa40 status=cleaned name=sub_1409bfa40 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfa40(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nInterp = (base[2].m_nType == 0x5000002u) ? base[2].m_nInt : (int)base[2].m_flFloat;
    float flDur = (base[1].m_nType == 0x5000004u) ? base[1].m_flFloat : (float)base[1].m_nInt;
    Bind_Impl_9854d0(pEnt, flDur, nInterp);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bfad0 symbol=SQ_HudEnt_9bfad0 status=cleaned name=sub_1409bfad0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfad0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_984d00(pEnt, sqvm->m_pStackBase[1].m_pStr->m_szText);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bfbc0 symbol=SQ_HudEnt_9bfbc0 status=cleaned name=sub_1409bfbc0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfbc0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    void* pRes = Bind_Impl_984a20(pEnt);
    sq_pushhudobj_bind(sqvm, pRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bfc20 symbol=SQ_HudEnt_9bfc20 status=cleaned name=sub_1409bfc20 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfc20(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    SQObjBind_t* base = sqvm->m_pStackBase;
    int nIndex = (base[1].m_nType == 0x5000002u) ? base[1].m_nInt : (int)base[1].m_flFloat;
    void* pRes = Bind_Impl_984920(pEnt, nIndex);
    sq_pushhudobj_bind(sqvm, pRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bfd50 symbol=SQ_HudEnt_9bfd50 status=cleaned name=sub_1409bfd50 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfd50(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_9846d0(pEnt, sqvm->m_pStackBase[1].m_nInt != 0);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bfdb0 symbol=SQ_HudEnt_9bfdb0 status=cleaned name=sub_1409bfdb0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfdb0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_984790(pEnt, sqvm->m_pStackBase[1].m_nInt != 0);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bfe10 symbol=SQ_HudEnt_9bfe10 status=cleaned name=sub_1409bfe10 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfe10(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_984620(pEnt, sqvm->m_pStackBase[1].m_nInt != 0);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bfe70 symbol=SQ_HudEnt_9bfe70 status=cleaned name=sub_1409bfe70 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfe70(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    bool bRes = Bind_Impl_9844f0(pEnt);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bfed0 symbol=SQ_HudEnt_9bfed0 status=cleaned name=sub_1409bfed0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bfed0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    bool bRes = Bind_Impl_984580(pEnt);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bff30 symbol=SQ_HudEnt_9bff30 status=cleaned name=sub_1409bff30 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bff30(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    bool bRes = Bind_Impl_984460(pEnt);
    ScriptNative::PushBool(sqvm, bRes);
    return SQ_ReturnOneOrErr(sqvm);
}

// @decomp va=0x1409bff90 symbol=SQ_HudEnt_9bff90 status=cleaned name=sub_1409bff90 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bff90(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_981760(pEnt);
    return SQ_ReturnVoidOrErr(sqvm);
}

// @decomp va=0x1409bffe0 symbol=SQ_HudEnt_9bffe0 status=cleaned name=sub_1409bffe0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int SQ_HudEnt_9bffe0(SQVMBind_t* sqvm)
{
    void* pEnt;
    if (!ScriptNative::GetReceiver(sqvm, &pEnt))
        return -1;
    Bind_Impl_9816a0(pEnt);
    return SQ_ReturnVoidOrErr(sqvm);
}
