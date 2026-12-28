// Client entity, VGUI MatSystemSurface, CHLClient, MaterialProxy, and ColorCorrection helpers (physics module range)

#include "tier0/platform.h"
#include <stdarg.h>

// ---------------------------------------------------------------------------
// Structures & interfaces
// ---------------------------------------------------------------------------

struct Vector
{
    f32 x;
    f32 y;
    f32 z;
};

struct CEntInfo
{
    void* m_pEntity;
    u32 m_SerialNumber;
    u32 _pad0C;
    u64 _pad10;
    u64 _pad18;
};

class IClientDLLSharedSystems
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void RegisterSystem(void* sys, s32 flags) = 0;
};

struct CEngineConVarRef
{
    u8 _pad00[0x58];
    const char* m_pszString;
};

struct CEngineStateFlags
{
    u8 _pad00[0x6C];
    s32 m_nFlag;
};

class IEngineClientVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void* GetLocalPlayerData(s32 slot, s32 idx) = 0; // +0x48
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void* GetViewEntity(s32 slot, s32 idx) = 0; // +0x90
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual const char* Key_LookupBinding(s32 idx, s32 mode) = 0; // +0x1A8
};

struct CEngineViewEntity
{
    u8 _pad00[0x08];
    u8 m_Flags;
};

struct CEnginePlayerData
{
    u8 _pad00[0x278];
    s64 m_nUserId;
};

class IClientStringTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual s32 AddString(bool bIsServer, const char* value, s32 length, const void* userdata) = 0; // +0x40
    virtual s32 FindStringIndex(const char* str) = 0; // +0x48
};

class IClientViewSetup
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual u8* GetViewInfo(s32 slot) = 0; // +0x70
};

class ICommandLineVTable
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual s32 FindParm(const char* psz) = 0; // +0x58
};

class IMatSurfaceDrawSingleton
{
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void DrawQuad(s32 a, s32 b, s32 c, s32 d, s32 e, s32 mode) = 0; // +0x58
};

struct CMatTextureEntry
{
    void* m_pWrapper;
    u8 _pad08[0x10];
    s32 m_nLoaded;
    u8 _pad1C[0x14];
};

struct CMatSurfaceClipRect
{
    s32 pad00;
    s32 pad04;
    s32 originX;
    s32 originY;
    s32 left;
    s32 top;
    s32 right;
    s32 bottom;
};

struct CMatSurfacePaintRecord
{
    u8 _pad00[0x28];
    s32 m_nFlags;
    u8 _pad2C[0x04];
};

struct CMatSystemSurfaceState
{
    u8 _pad00[0x18];
    s32 m_nOriginX;
    s32 m_nOriginY;
    u8 _pad20[0x1F];
    bool m_bInPaint;
    u8 _pad40[0x08];
    s32 m_nClipHeight;
    u8 _pad4C[0xA4];
    CMatSurfaceClipRect* m_pClipStack; // +0xF0
    u8 _padF8[0x10];
    s32 m_nClipStackDepth; // +0x108
    u8 _pad10C[0x08];
    s32 m_nRenderMode; // +0x114
    u8 _pad118[0x08];
    bool m_bForceMode; // +0x120
};

class IClientRenderShutdown
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void Slot96() = 0; virtual void Slot97() = 0; virtual void Slot98() = 0; virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0; virtual void Slot107() = 0;
    virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0; virtual void Slot115() = 0;
    virtual void Slot116() = 0; virtual void Slot117() = 0; virtual void Slot118() = 0; virtual void Slot119() = 0;
    virtual void Slot120() = 0; virtual void Slot121() = 0; virtual void Slot122() = 0; virtual void Slot123() = 0;
    virtual void Slot124() = 0; virtual void Slot125() = 0; virtual void Slot126() = 0; virtual void Slot127() = 0;
    virtual void Slot128() = 0; virtual void Slot129() = 0; virtual void Slot130() = 0; virtual void Slot131() = 0;
    virtual void Slot132() = 0; virtual void Slot133() = 0; virtual void Slot134() = 0; virtual void Slot135() = 0;
    virtual void Slot136() = 0; virtual void Slot137() = 0; virtual void Slot138() = 0; virtual void Slot139() = 0;
    virtual void Slot140() = 0; virtual void Slot141() = 0; virtual void Slot142() = 0; virtual void Slot143() = 0;
    virtual void Slot144() = 0; virtual void Slot145() = 0; virtual void Slot146() = 0; virtual void Slot147() = 0;
    virtual void Slot148() = 0; virtual void Slot149() = 0; virtual void Slot150() = 0; virtual void Slot151() = 0;
    virtual void Slot152() = 0; virtual void Slot153() = 0; virtual void Slot154() = 0; virtual void Slot155() = 0;
    virtual void Slot156() = 0; virtual void Slot157() = 0; virtual void Slot158() = 0; virtual void Slot159() = 0;
    virtual void Slot160() = 0; virtual void Slot161() = 0; virtual void Slot162() = 0; virtual void Slot163() = 0;
    virtual void Slot164() = 0; virtual void Slot165() = 0; virtual void Slot166() = 0; virtual void Slot167() = 0;
    virtual void Slot168() = 0; virtual void Slot169() = 0; virtual void Slot170() = 0; virtual void Slot171() = 0;
    virtual void Slot172() = 0; virtual void Slot173() = 0; virtual void Slot174() = 0; virtual void Slot175() = 0;
    virtual void Slot176() = 0; virtual void Slot177() = 0; virtual void Slot178() = 0; virtual void Slot179() = 0;
    virtual void Slot180() = 0; virtual void Slot181() = 0; virtual void Slot182() = 0; virtual void Slot183() = 0;
    virtual void Slot184() = 0; virtual void Slot185() = 0; virtual void Slot186() = 0; virtual void Slot187() = 0;
    virtual void Slot188() = 0; virtual void Slot189() = 0; virtual void Slot190() = 0; virtual void Slot191() = 0;
    virtual void Slot192() = 0; virtual void Slot193() = 0; virtual void Slot194() = 0; virtual void Slot195() = 0;
    virtual void Slot196() = 0; virtual void Slot197() = 0; virtual void Slot198() = 0; virtual void Slot199() = 0;
    virtual void Slot200() = 0; virtual void Slot201() = 0; virtual void Slot202() = 0; virtual void Slot203() = 0;
    virtual void Slot204() = 0; virtual void Slot205() = 0; virtual void Slot206() = 0; virtual void Slot207() = 0;
    virtual void Slot208() = 0; virtual void Slot209() = 0; virtual void Slot210() = 0; virtual void Slot211() = 0;
    virtual void Slot212() = 0; virtual void Slot213() = 0; virtual void Slot214() = 0; virtual void Slot215() = 0;
    virtual void Slot216() = 0; virtual void Slot217() = 0; virtual void Slot218() = 0; virtual void Slot219() = 0;
    virtual void Slot220() = 0; virtual void Slot221() = 0;
    virtual void FinishRender() = 0; // +0x6F0
};

class IClientPostRender
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void Slot96() = 0; virtual void Slot97() = 0; virtual void Slot98() = 0; virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0; virtual void Slot107() = 0;
    virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0; virtual void Slot111() = 0;
    virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0; virtual void Slot115() = 0;
    virtual void Slot116() = 0; virtual void Slot117() = 0; virtual void Slot118() = 0; virtual void Slot119() = 0;
    virtual void Slot120() = 0; virtual void Slot121() = 0; virtual void Slot122() = 0; virtual void Slot123() = 0;
    virtual void Slot124() = 0; virtual void Slot125() = 0; virtual void Slot126() = 0; virtual void Slot127() = 0;
    virtual void Slot128() = 0; virtual void Slot129() = 0; virtual void Slot130() = 0; virtual void Slot131() = 0;
    virtual void Slot132() = 0; virtual void Slot133() = 0; virtual void Slot134() = 0; virtual void Slot135() = 0;
    virtual void Slot136() = 0; virtual void Slot137() = 0; virtual void Slot138() = 0; virtual void Slot139() = 0;
    virtual void Slot140() = 0; virtual void Slot141() = 0; virtual void Slot142() = 0; virtual void Slot143() = 0;
    virtual void Slot144() = 0; virtual void Slot145() = 0; virtual void Slot146() = 0; virtual void Slot147() = 0;
    virtual void Slot148() = 0; virtual void Slot149() = 0; virtual void Slot150() = 0; virtual void Slot151() = 0;
    virtual void Slot152() = 0; virtual void Slot153() = 0; virtual void Slot154() = 0; virtual void Slot155() = 0;
    virtual void Slot156() = 0; virtual void Slot157() = 0; virtual void Slot158() = 0; virtual void Slot159() = 0;
    virtual void Slot160() = 0; virtual void Slot161() = 0; virtual void Slot162() = 0; virtual void Slot163() = 0;
    virtual void Slot164() = 0; virtual void Slot165() = 0; virtual void Slot166() = 0; virtual void Slot167() = 0;
    virtual void Slot168() = 0; virtual void Slot169() = 0; virtual void Slot170() = 0; virtual void Slot171() = 0;
    virtual void Slot172() = 0; virtual void Slot173() = 0; virtual void Slot174() = 0; virtual void Slot175() = 0;
    virtual void Slot176() = 0; virtual void Slot177() = 0; virtual void Slot178() = 0; virtual void Slot179() = 0;
    virtual void Slot180() = 0; virtual void Slot181() = 0; virtual void Slot182() = 0; virtual void Slot183() = 0;
    virtual void Slot184() = 0; virtual void Slot185() = 0; virtual void Slot186() = 0; virtual void Slot187() = 0;
    virtual void Slot188() = 0; virtual void Slot189() = 0; virtual void Slot190() = 0; virtual void Slot191() = 0;
    virtual void Slot192() = 0; virtual void Slot193() = 0; virtual void Slot194() = 0; virtual void Slot195() = 0;
    virtual void Slot196() = 0; virtual void Slot197() = 0; virtual void Slot198() = 0;
    virtual Vector* GetAbsOrigin(Vector* out) = 0; // +0x638
};

class IBaseEntityVectors
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0;
    virtual void GetVectors(Vector* pForward, Vector* pRight, Vector* pUp) = 0; // +0x288
};

class IRenderableSub
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0;
    virtual void* GetModel() = 0; // +0x58
};

struct CBaseAnimatingLazy
{
    u8 _pad00[0x10];
    void* m_RenderableVTable;
    u8 _pad18[0x10C8];
    void* m_pStudioHdr;
};

struct CClientVec16
{
    struct Elem16 { u64 lo; u64 hi; };
    Elem16* m_pElements;
    u8 _pad08[0x10];
    s32 m_nCount;
};

struct CClientEntityNode
{
    u8 _pad00[0x40];
    u32 m_Flags0;
    u32 m_Flags1;
    u8 _pad48[0x120];
    CClientEntityNode* m_pNextSibling; // +0x168
    u8 _pad170[0x30];
    CClientEntityNode* m_pFirstChild; // +0x1A0
};

struct CHudMessageObj
{
    u8 _pad00[0x2D8];
    u8 m_Slots[0x180];
    u8 _pad458[0x58];
    s32 m_nCount;
    u32 _pad4B4;
    u64 m_pCur;
    bool m_bActive;
};

struct CColorCorrectionMgr
{
    u8 _pad00[0x08];
    u8 m_Entries[0x200];
    u8 _pad208[0x20];
    void* m_pDefaultHandle;
};

struct CScriptCCEntry
{
    void* m_pHandle;
    u8 _pad08[0x06];
    bool m_bLoaded;
    u8 _pad0F;
};

class IMatVarName
{
public:
    virtual const char* GetName() = 0;
};

class IMaterialParamLookup
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0; virtual void Slot31() = 0;
    virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0; virtual void Slot35() = 0;
    virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0; virtual void Slot39() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0; virtual void Slot51() = 0;
    virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0; virtual void Slot55() = 0;
    virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0; virtual void Slot59() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot70() = 0; virtual void Slot71() = 0;
    virtual void Slot72() = 0; virtual void Slot73() = 0; virtual void Slot74() = 0; virtual void Slot75() = 0;
    virtual void Slot76() = 0; virtual void Slot77() = 0; virtual void Slot78() = 0; virtual void Slot79() = 0;
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0; virtual void Slot83() = 0;
    virtual void Slot84() = 0; virtual void Slot85() = 0; virtual void Slot86() = 0; virtual void Slot87() = 0;
    virtual void Slot88() = 0; virtual void Slot89() = 0; virtual void Slot90() = 0; virtual void Slot91() = 0;
    virtual void Slot92() = 0; virtual void Slot93() = 0; virtual void Slot94() = 0; virtual void Slot95() = 0;
    virtual void Slot96() = 0; virtual void Slot97() = 0; virtual void Slot98() = 0; virtual void Slot99() = 0;
    virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0; virtual void Slot103() = 0;
    virtual void Slot104() = 0; virtual void Slot105() = 0;
    virtual IMatVarName* GetTextureParam(u16 idx) = 0; // +0x350
};

struct CAnimateSpecificTextureObj
{
    void* vftable;
    IMaterialParamLookup* m_pMaterial;
    u16 m_nParamIdx;
    u8 _pad12[0x0E];
    const char* m_pTargetName;
    u8 _pad28[0x10];
    u64 m_nNameLen;
};

struct CClientBoundsBox
{
    u8 _pad00[0x10];
    Vector mins;
    Vector maxs;
};

struct CBaseEntityFields
{
    u8 _pad00[0x08];
    u32 m_hSelf;         // +0x08
    u8 _pad0C[0x8C];
    u8 m_nTeamBits;      // +0x98
    u8 _pad99[0xA7];
    u8 m_Vec140[0x10];   // +0x140
    u8 _pad150[0x28C];
    u32 m_hOwner;        // +0x3DC
    s32 m_nHealth;       // +0x3E0
    u8 _pad3E4[0x5C];
    bool m_bFlag440;     // +0x440
    u8 _pad441[0x11];
    u8 m_nMoveType;      // +0x452
    u8 _pad453[0x2EE];
    bool m_bHasSlot;     // +0x741
    u16 m_nSlotId;       // +0x742
    u8 _pad744[0x2BC];
    u32 m_hTitan;        // +0xA00
    u8 _padA04[0x36C];
    u64 m_uHashKey;      // +0xD70
    u8 _padD78[0x5A8];
    u32 m_hTarget1320;   // +0x1320
    u8 _pad1324[0x710];
    s32 m_nPlayerSlot;   // +0x1A34
    u8 _pad1A38[0x1D4];
    u32 m_hHandle1C0C;   // +0x1C0C
    u8 _pad1C10[0x630];
    u8* m_pDataTable;    // +0x2240
    u8 _pad2248[0x4A4];
    s32 m_nState26EC;    // +0x26EC
    u8 _pad26F0[0xC8];
    bool m_bFlag27B8;    // +0x27B8
    bool m_bFlag27B9;    // +0x27B9
    u8 _pad27BA[0x46];
    bool m_bFlag2800;    // +0x2800
    u8 _pad2801[0x93F];
    u32 m_hHandle3140;   // +0x3140
};

struct CPlayerSlotData
{
    u8 _pad00[0x14AC];
    f32 m_flValue14AC;
    u8 _pad14B0[0x54];
    u8 m_Buf1504[0x50];
    u8 m_Buf1554[0x50];
    u8 m_Buf15A4[0x50];
    u8 m_Buf15F4[0x4D4];
};

struct CStringViewState
{
    const char* m_pStr;
    u64 m_nLen;
    u64 m_f10;
    u64 m_f18;
    u64 m_f20;
    u32 m_f28;
};

struct CClientSortEntry
{
    u32 _pad00;
    bool m_bPrimary;
    u8 _pad05[3];
    f32 m_flScore;
};

class IBlurEffectPanel
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual bool WantsBlur() = 0; // +0x70
};

class IClientModeVTable
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0;
    virtual IBlurEffectPanel* GetViewport() = 0; // +0x30
};

class IFlaggedInterface
{
public:
    virtual void Slot0() = 0; virtual void Slot1() = 0; virtual void Slot2() = 0; virtual void Slot3() = 0;
    virtual void Slot4() = 0; virtual void Slot5() = 0; virtual void Slot6() = 0; virtual void Slot7() = 0;
    virtual void Slot8() = 0; virtual void Slot9() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void SetFlags(u16 flags) = 0; // +0x88
    virtual u16 GetFlags() = 0; // +0x90
};

struct CClientVariant
{
    void* m_pData;
    u32 _pad08;
    s16 m_Flags;
    s16 m_Type;
};

struct CClientHashBucket
{
    u64 m_Key;
    u64 _pad08;
    u8* m_pEntry;
    u64 _pad18;
};

struct CClientHashTable
{
    u8 _pad00[0x1000];
    CClientHashBucket m_Buckets[0x40000];
};

struct CWeaponNameSlot
{
    char m_szName[0x3EF8];
};

struct CClientGlobalsTime
{
    u8 _pad00[0x2C];
    f32 m_flCurTime;
};

struct CClientFloatOffset
{
    u8 _pad00[0x20];
    f32 m_flOffset;
};

// ---------------------------------------------------------------------------
// External runtime / engine symbols
// ---------------------------------------------------------------------------

extern "C" {
    IClientDLLSharedSystems* g_pClientSharedSystems;
    u8 g_ClientSystemDesc[8];
    bool g_bClientSystemsRegistered;
    u8 g_EngineClientSingleton[8];
    u8 g_MatDrawSingleton[8];
    IClientStringTable* g_pClientStringTable;
    u32 g_MatConVarFlags;
    CEngineConVarRef* g_pMatConVarRef;
    void (__fastcall* g_pfnConVarHandler)(const char* a, const char* b);
    void (__fastcall* g_pfnWideTextDraw)(const char* text, void* a, void* b);
    bool g_bRenderStateFlag;
    CEngineStateFlags* g_pEngineStateFlags;
    IClientRenderShutdown* g_pClientRenderShutdown;
    IClientViewSetup* g_pClientViewSetup;
    Vector g_vecCachedAbsOrigin;
    Vector g_vecDefaultOrigin;
    Vector g_vecCachedForward;
    Vector g_vecCachedRight;
    Vector g_vecCachedUp;
    bool g_bCommandLineInit;
    ICommandLineVTable* g_CommandLineObj;
    CMatTextureEntry* g_pMatTextureTable;
    u8 g_ColorCorrectionMgr[8];
    CScriptCCEntry g_ScriptCCEntries[64];
    u8 g_HudSingleton[8];
    CEntInfo g_EntityList[65536];
    CPlayerSlotData* g_pPlayerSlotArray;
    CClientGlobalsTime* g_pClientGlobals;
    IClientModeVTable* g_pClientMode;
    s32 g_nClipRectOut[4];
    s32 g_nClientResetListCount;
    void** g_pClientResetList;
    CClientHashTable g_ClientHashTable;
    CWeaponNameSlot g_WeaponNameSlots[64];
    s32 g_nDataTableOffset;
    s32 g_nDataTableStride;

    void* g_pClientSys0;
    void* g_pClientSys1;
    void* g_pClientSys2;
    void* g_pClientSys3;
    void* g_pClientSys4;
    void* g_pClientSys5;
    void* g_pClientSys6;
    void* g_pClientSys7;
    void* g_pClientSys8;
    void* g_pClientSys9;

    bool CMatSystemSurface_BeginPaintRecord(CMatSystemSurfaceState* self, u64 panel, CMatSurfacePaintRecord* rec);
    void CMatSystemSurface_EndPaintRecord(CMatSystemSurfaceState* self, CMatSurfacePaintRecord* rec);
    void Client_WarnMissingString(const char* fmt, const char* name);
    void Client_LoadStudioHdr(CBaseAnimatingLazy* self);
    void Client_Vec16_Grow(CClientVec16* vec, s32 delta);
    void Client_ConvertWideToUTF8(char* dst, const void* src, s32 maxBytes);
    void* Client_memset(void* dst, s32 val, size_t count);
    void* CColorCorrectionMgr_AddLookup(CColorCorrectionMgr* self, const char* name, const char* path, s32 flags);
    s32 CColorCorrectionMgr_PollLookup3(void* mgr, void* handle, bool bSync);
    s32 CColorCorrectionMgr_PollLookup2(void* mgr, void* handle);
    void Client_Warning(const char* msg);
    s32 Client_stricmp(const char* a, const char* b);
    void CAnimatedEntityTextureProxy_OnBind(void* self, void* pEnt);
    void* CHud_FindElement(void* hud, const char* name);
    void CHudMessage_Reset(CHudMessageObj* msg, void* arg);
    void CHud_ResetAll(void* hud);
    void Client_TransformBounds(const CClientBoundsBox* box, const Vector* center, Vector* pOut);
    void Client_OnEntityEvent(void* ent, void* arg);
    void Client_DeregisterSubObj(void* obj);
    void Client_LoadConfigFile(void* self, const char* path);
    void Client_UpdateBounds140(CBaseEntityFields* self);
    f32 C_Player_GetAirSlowMoFactor(void* self);
    void Client_NotifySlotChange(CBaseEntityFields* self, u16 slot, bool bEnable);
    bool Client_ReadWeaponDataFile(const char* name, u8* outBuf);
    void Client_Error(const char* fmt, const char* arg);
    void Client_ResetListItem(void* item);
    void** COM_GetPrintMessageBuffer();
    void Speex_VPrintf(void* stream, const char* fmt, const char* extra, s32 zero, va_list args);
    void Client_FreeSized(void* ptr, size_t size);
    void* Client_HashLookupAligned(const char* name);
    void* Client_HashLookupUnaligned(const char* name);
    void* Client_ResolveAsset(void* handle);
    void Client_UpdateWeaponSlot(s32 idx, const char* name);
    void CMatSystemSurface_DrawColoredTextInternal(
        void* self, u64 a1, u64 a2, u64 a3,
        s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, f32 p9, const char* fmt, va_list args);
}

// ---------------------------------------------------------------------------
// MatSystemSurface wrappers & helpers
// ---------------------------------------------------------------------------

// @decomp va=0x140548860 symbol=CMatSystemSurface_IsModeEnabled status=cleaned name=CMatSystemSurface::vfunc_68 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_IsModeEnabled(CMatSystemSurfaceState* self)
{
    return self->m_bForceMode || self->m_nRenderMode != 1;
}

// @decomp va=0x140544d30 symbol=CMatSystemSurface_PaintPanel status=cleaned name=CMatSystemSurface::vfunc_35 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_PaintPanel(CMatSystemSurfaceState* self, u64 panel)
{
    if (self->m_bInPaint)
    {
        CMatSurfacePaintRecord rec;
        rec.m_nFlags = 0;
        if (CMatSystemSurface_BeginPaintRecord(self, panel, &rec))
        {
            CMatSystemSurface_EndPaintRecord(self, &rec);
        }
    }
}

// @decomp va=0x140544470 symbol=CMatSystemSurface_GetConVarValueArg status=cleaned name=CMatSystemSurface::vfunc_160 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetConVarValueArg(void* self, const char* dst)
{
    (void)self;
    if (g_MatConVarFlags & 0x1000u)
    {
        g_pfnConVarHandler(dst, "FCVAR_NEVER_AS_STRING");
        return;
    }
    const char* val = g_pMatConVarRef->m_pszString;
    g_pfnConVarHandler(dst, val ? val : "");
}

// @decomp va=0x140545860 symbol=CMatSystemSurface_DrawPrintTextWide status=cleaned name=CMatSystemSurface::vfunc_34 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_DrawPrintTextWide(void* self, void* a, const void* wideStr, void* b)
{
    (void)self;
    char buf[0x800];
    Client_ConvertWideToUTF8(buf, wideStr, 0x800);
    g_pfnWideTextDraw(buf, a, b);
}

// @decomp va=0x140549df0 symbol=CMatSystemSurface_IsTextureIDValid status=cleaned name=CMatSystemSurface::vfunc_100 subsys=physics
extern "C" DECOMP_NOINLINE bool CMatSystemSurface_IsTextureIDValid(void* self, s32 id)
{
    (void)self;
    ICommandLineVTable* cmdLine = reinterpret_cast<ICommandLineVTable*>(&g_CommandLineObj);
    if (!g_bCommandLineInit)
    {
        cmdLine = nullptr;
    }
    if (cmdLine->FindParm("-tools"))
    {
        return g_pMatTextureTable[id].m_nLoaded > 0;
    }
    return true;
}

// @decomp va=0x140547890 symbol=CMatSystemSurface_DrawColoredTextRui status=cleaned name=CMatSystemSurface::DrawColoredTextRui subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_DrawColoredTextRui(
    void* self, u64 a1, u64 a2, u64 a3,
    s32 p4, s32 p5, s32 p6, s32 p7, s32 p8, f32 p9, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    CMatSystemSurface_DrawColoredTextInternal(self, a1, a2, a3, p4, p5, p6, p7, p8, p9, fmt, args);
    va_end(args);
}

// ---------------------------------------------------------------------------
// CHLClient & client system helpers
// ---------------------------------------------------------------------------

// @decomp va=0x1405bd410 symbol=CHLClient_DispatchEntityEvent status=cleaned name=CHLClient::vfunc_45 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_DispatchEntityEvent(void* self, void* ent, void* arg)
{
    (void)self;
    if (ent)
    {
        Client_OnEntityEvent(ent, arg);
    }
}

// @decomp va=0x1405b9cf0 symbol=Client_DeregisterSubObjAdjusted status=cleaned name=Client_DeregisterSubObjAdjusted subsys=physics
extern "C" DECOMP_NOINLINE void Client_DeregisterSubObjAdjusted(u8* obj)
{
    Client_DeregisterSubObj(obj ? (obj - 0x10) : nullptr);
}

// @decomp va=0x1405bd4c0 symbol=Client_LoadConfigAndMark status=cleaned name=Client_LoadConfigAndMark subsys=physics
extern "C" DECOMP_NOINLINE void Client_LoadConfigAndMark(void* self, u64 a1, u64 a2, const char* path)
{
    (void)a1;
    (void)a2;
    Client_LoadConfigFile(self, path);
    g_bClientSystemsRegistered = true;
}

// @decomp va=0x1405ba960 symbol=CHLClient_ResetHud status=cleaned name=CHLClient::vfunc_13 subsys=physics
extern "C" DECOMP_NOINLINE s32 CHLClient_ResetHud()
{
    CHud_ResetAll(g_HudSingleton);
    return 1;
}

// @decomp va=0x1405bd530 symbol=Client_RegisterSharedSystem status=cleaned name=Client_RegisterSharedSystem subsys=physics
extern "C" DECOMP_NOINLINE void Client_RegisterSharedSystem()
{
    g_pClientSharedSystems->RegisterSystem(g_ClientSystemDesc, 2);
    g_bClientSystemsRegistered = true;
}

// @decomp va=0x1405b94d0 symbol=Client_FindStringInTable status=cleaned name=Client_FindStringInTable subsys=physics
extern "C" DECOMP_NOINLINE s32 Client_FindStringInTable(const char* str)
{
    if (!str || !*str)
    {
        return 0;
    }
    s32 idx = g_pClientStringTable->FindStringIndex(str);
    if (idx == 0xFFFF)
    {
        Client_WarnMissingString("Client: Missing precache for particle system \"%s\"!\n", str);
        return 0;
    }
    return idx;
}

// @decomp va=0x1405bad20 symbol=CHLClient_GetViewEntityFlag status=cleaned name=CHLClient::vfunc_21 subsys=physics
extern "C" DECOMP_NOINLINE bool CHLClient_GetViewEntityFlag(void* self, s32 slot, u8* pOut)
{
    (void)self;
    CEngineViewEntity* ent = static_cast<CEngineViewEntity*>(
        reinterpret_cast<IEngineClientVTable*>(g_EngineClientSingleton)->GetViewEntity(slot, static_cast<s32>(reinterpret_cast<uintptr_t>(pOut))));
    if (!ent)
    {
        return false;
    }
    *pOut = ent->m_Flags & 1;
    return true;
}

// @decomp va=0x1405bb020 symbol=CHLClient_GetLocalPlayerUserId status=cleaned name=CHLClient::vfunc_28 subsys=physics
extern "C" DECOMP_NOINLINE s64 CHLClient_GetLocalPlayerUserId(void* self, s32 idx)
{
    (void)self;
    CEnginePlayerData* data = static_cast<CEnginePlayerData*>(
        reinterpret_cast<IEngineClientVTable*>(g_EngineClientSingleton)->GetLocalPlayerData(-1, idx));
    if (data)
    {
        return data->m_nUserId;
    }
    return -1;
}

// @decomp va=0x1405bb2b0 symbol=CHLClient_GetViewOrigin status=cleaned name=CHLClient::vfunc_72 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_GetViewOrigin(void* self, Vector* pOut)
{
    (void)self;
    u8* info = g_pClientViewSetup->GetViewInfo(-1);
    pOut->x = *reinterpret_cast<f32*>(info + 0xD0);
    pOut->y = *reinterpret_cast<f32*>(info + 0xD4);
    pOut->z = *reinterpret_cast<f32*>(info + 0xD8);
}

// @decomp va=0x1405beaf0 symbol=CHLClient_FinishRenderFrame status=cleaned name=CHLClient::vfunc_110 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_FinishRenderFrame()
{
    g_bRenderStateFlag = (g_pEngineStateFlags->m_nFlag != 0) ? true : g_bRenderStateFlag;
    g_pClientRenderShutdown->FinishRender();
    g_bRenderStateFlag = false;
}

// @decomp va=0x1405bc7e0 symbol=CHLClient_ClearInterfaces status=cleaned name=CHLClient::vfunc_162 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_ClearInterfaces()
{
    g_pClientSys0 = nullptr;
    g_pClientSys1 = nullptr;
    g_pClientSys2 = nullptr;
    g_pClientSys3 = nullptr;
    g_pClientSys4 = nullptr;
    g_pClientSys5 = nullptr;
    g_pClientSys6 = nullptr;
    g_pClientSys7 = nullptr;
    g_pClientSys8 = nullptr;
    g_pClientSys9 = nullptr;
}

// @decomp va=0x1405bac00 symbol=CHLClient_HudMessageReset status=cleaned name=CHLClient::vfunc_16 subsys=physics
extern "C" DECOMP_NOINLINE void CHLClient_HudMessageReset(void* self, void* arg)
{
    (void)self;
    CHudMessageObj* hudMsg = static_cast<CHudMessageObj*>(CHud_FindElement(g_HudSingleton, "CHudMessage"));
    if (!arg)
    {
        Client_memset(hudMsg->m_Slots, 0, 0x180);
        hudMsg->m_nCount = 0;
        hudMsg->m_pCur = 0;
        hudMsg->m_bActive = false;
        return;
    }
    CHudMessage_Reset(hudMsg, arg);
}

// @decomp va=0x1405bd840 symbol=Client_VerifyAssetLoaded status=cleaned name=Client_VerifyAssetLoaded subsys=physics
extern "C" DECOMP_NOINLINE void Client_VerifyAssetLoaded(void* a0, void* a1, void* a2, const char* name)
{
    (void)a0;
    (void)a1;
    (void)a2;
    if (*name != '\0')
    {
        void* (*lookup)(const char*) = (reinterpret_cast<uintptr_t>(name) & 3) ? Client_HashLookupUnaligned : Client_HashLookupAligned;
        void* h = lookup(name);
        if (!h || !Client_ResolveAsset(h))
        {
            Client_Error("Failed to load \"%s\"", name);
        }
    }
}

// ---------------------------------------------------------------------------
// C_BaseEntity / C_Player / C_TitanSoul / CClientEntityList helpers
// ---------------------------------------------------------------------------

// @decomp va=0x1405aa070 symbol=CBaseEntity_IsMoveType12Idle status=cleaned name=CBaseEntity_IsMoveType12Idle subsys=physics
extern "C" DECOMP_NOINLINE bool CBaseEntity_IsMoveType12Idle(const CBaseEntityFields* self)
{
    return self->m_nMoveType == 12 && self->m_nState26EC == 0;
}

// @decomp va=0x1405aa240 symbol=C_Player_HasFlag27B8 status=cleaned name=C_Player_HasFlag27B8 subsys=physics
extern "C" DECOMP_NOINLINE bool C_Player_HasFlag27B8(const CBaseEntityFields* self)
{
    return self->m_bFlag2800 && self->m_bFlag27B8;
}

// @decomp va=0x1405aa260 symbol=C_Player_HasFlag27B9 status=cleaned name=C_Player_HasFlag27B9 subsys=physics
extern "C" DECOMP_NOINLINE bool C_Player_HasFlag27B9(const CBaseEntityFields* self)
{
    return self->m_bFlag2800 && self->m_bFlag27B9;
}

// @decomp va=0x1405b8fd0 symbol=CBaseEntity_SetTargetHandle1320 status=cleaned name=CBaseEntity_SetTargetHandle1320 subsys=physics
extern "C" DECOMP_NOINLINE void CBaseEntity_SetTargetHandle1320(CBaseEntityFields* self, const CBaseEntityFields* target)
{
    if (target)
    {
        self->m_hTarget1320 = target->m_hSelf;
    }
    else
    {
        self->m_hTarget1320 = 0xFFFFFFFFu;
    }
}

// @decomp va=0x1405a9910 symbol=CBaseEntity_GetUpdatedBounds140 status=cleaned name=CBaseEntity_GetUpdatedBounds140 subsys=physics
extern "C" DECOMP_NOINLINE u8* CBaseEntity_GetUpdatedBounds140(CBaseEntityFields* self)
{
    Client_UpdateBounds140(self);
    return self->m_Vec140;
}

// @decomp va=0x1405acd40 symbol=C_Player_GetSlotFloat14AC status=cleaned name=C_Player_GetSlotFloat14AC subsys=physics
extern "C" DECOMP_NOINLINE f32 C_Player_GetSlotFloat14AC(const CBaseEntityFields* self)
{
    return g_pPlayerSlotArray[self->m_nPlayerSlot].m_flValue14AC;
}

// @decomp va=0x1405acd60 symbol=C_Player_GetSlotBuf1504 status=cleaned name=C_Player_GetSlotBuf1504 subsys=physics
extern "C" DECOMP_NOINLINE u8* C_Player_GetSlotBuf1504(const CBaseEntityFields* self)
{
    return g_pPlayerSlotArray[self->m_nPlayerSlot].m_Buf1504;
}

// @decomp va=0x1405acd80 symbol=C_Player_GetSlotBuf1554 status=cleaned name=C_Player_GetSlotBuf1554 subsys=physics
extern "C" DECOMP_NOINLINE u8* C_Player_GetSlotBuf1554(const CBaseEntityFields* self)
{
    return g_pPlayerSlotArray[self->m_nPlayerSlot].m_Buf1554;
}

// @decomp va=0x1405acda0 symbol=C_Player_GetSlotBuf15A4 status=cleaned name=C_Player_GetSlotBuf15A4 subsys=physics
extern "C" DECOMP_NOINLINE u8* C_Player_GetSlotBuf15A4(const CBaseEntityFields* self)
{
    return g_pPlayerSlotArray[self->m_nPlayerSlot].m_Buf15A4;
}

// @decomp va=0x1405acdc0 symbol=C_Player_GetSlotBuf15F4 status=cleaned name=C_Player_GetSlotBuf15F4 subsys=physics
extern "C" DECOMP_NOINLINE u8* C_Player_GetSlotBuf15F4(const CBaseEntityFields* self)
{
    return g_pPlayerSlotArray[self->m_nPlayerSlot].m_Buf15F4;
}

// @decomp va=0x1405a9430 symbol=CBaseEntity_EnableFlag440 status=cleaned name=CBaseEntity_EnableFlag440 subsys=physics
extern "C" DECOMP_NOINLINE void CBaseEntity_EnableFlag440(CBaseEntityFields* self)
{
    self->m_bFlag440 = true;
    if (self->m_bHasSlot)
    {
        Client_NotifySlotChange(self, self->m_nSlotId, true);
    }
}

// @decomp va=0x1405a9450 symbol=CBaseEntity_DisableFlag440 status=cleaned name=CBaseEntity_DisableFlag440 subsys=physics
extern "C" DECOMP_NOINLINE void CBaseEntity_DisableFlag440(CBaseEntityFields* self)
{
    self->m_bFlag440 = false;
    if (self->m_bHasSlot)
    {
        Client_NotifySlotChange(self, self->m_nSlotId, false);
    }
}

// @decomp va=0x1405a7b90 symbol=Client_AddCurTimeIfPositive status=cleaned name=Client_AddCurTimeIfPositive subsys=physics
extern "C" DECOMP_NOINLINE void Client_AddCurTimeIfPositive(const CClientFloatOffset* self, void* unused, f32* pOut)
{
    (void)unused;
    *reinterpret_cast<u32*>(pOut) = *reinterpret_cast<const u32*>(&self->m_flOffset);
    if (*pOut > 0.0f)
    {
        *pOut += g_pClientGlobals->m_flCurTime;
    }
}

// @decomp va=0x1405a93d0 symbol=CBaseEntity_GetCachedAbsOrigin status=cleaned name=CBaseEntity::GetCachedAbsOrigin subsys=physics
extern "C" DECOMP_NOINLINE const Vector* CBaseEntity_GetCachedAbsOrigin(IClientPostRender* self)
{
    Vector tmp;
    Vector* res = self->GetAbsOrigin(&tmp);
    g_vecCachedAbsOrigin.x = res->x;
    g_vecCachedAbsOrigin.y = res->y;
    g_vecCachedAbsOrigin.z = res->z;
    return &g_vecCachedAbsOrigin;
}

// @decomp va=0x1405a7500 symbol=CBaseAnimating_GetModelPtr status=cleaned name=CBaseAnimating::GetModelPtr subsys=physics
extern "C" DECOMP_NOINLINE void* CBaseAnimating_GetModelPtr(CBaseAnimatingLazy* self)
{
    if (!self->m_pStudioHdr)
    {
        IRenderableSub* renderable = reinterpret_cast<IRenderableSub*>(&self->m_RenderableVTable);
        if (renderable->GetModel())
        {
            Client_LoadStudioHdr(self);
        }
    }
    return self->m_pStudioHdr;
}

// @decomp va=0x1405a6e50 symbol=Client_Vec16_AddToTail status=cleaned name=Client_Vec16_AddToTail subsys=physics
extern "C" DECOMP_NOINLINE s32 Client_Vec16_AddToTail(CClientVec16* self, const CClientVec16::Elem16* elem)
{
    s32 idx = self->m_nCount;
    Client_Vec16_Grow(self, 1);
    self->m_pElements[idx] = *elem;
    return idx;
}

// @decomp va=0x1405a8e60 symbol=Client_FreeVariantData status=cleaned name=Client_FreeVariantData subsys=physics
extern "C" DECOMP_NOINLINE void Client_FreeVariantData(CClientVariant* self)
{
    if (self->m_Flags & 1)
    {
        switch (self->m_Type)
        {
        case 0x22:
        case 0x29:
            Client_FreeSized(self->m_pData, 1);
            break;
        case 0x23:
            Client_FreeSized(self->m_pData, 8);
            break;
        default:
            break;
        }
        self->m_Flags &= -2;
        self->m_pData = nullptr;
    }
}

// @decomp va=0x1405a8aa0 symbol=Client_PropagateEntityFlag status=cleaned name=Client_PropagateEntityFlag subsys=physics
extern "C" DECOMP_NOINLINE void Client_PropagateEntityFlag(CClientEntityNode* self, bool enable)
{
    u32 f0 = self->m_Flags0;
    u32 f1 = self->m_Flags1;
    CClientEntityNode* child = self->m_pFirstChild;
    self->m_Flags0 = enable ? (f0 | 0x02000000u) : (f0 & ~0x02000000u);
    self->m_Flags1 = enable ? (f1 | 0x02000000u) : (f1 & ~0x02000000u);
    while (child)
    {
        Client_PropagateEntityFlag(child, enable);
        child = child->m_pNextSibling;
    }
}

// @decomp va=0x1405aa720 symbol=CColorCorrectionMgr_LevelInitPreEntity status=cleaned name=CColorCorrectionMgr::LevelInitPreEntity subsys=physics
extern "C" DECOMP_NOINLINE void CColorCorrectionMgr_LevelInitPreEntity(CColorCorrectionMgr* self)
{
    Client_memset(self->m_Entries, 0, 0x200);
    void* handle = CColorCorrectionMgr_AddLookup(self, "Default Color Grade", "materials\\correction\\__master_color_grade.raw_hdr", 0);
    s32 res = CColorCorrectionMgr_PollLookup3(self, handle, true);
    self->m_pDefaultHandle = (res == 1) ? handle : nullptr;
}

