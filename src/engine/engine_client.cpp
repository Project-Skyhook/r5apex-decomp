// Source Engine: EngineClient, EngineVGui, RandomStream, SaveRestoreFileSystem, ResListGenerator,
// DebugOverlay, Cbuf, CAvi, MaterialSystem init, Engine lifecycle, MDLCache & MixerControls

#include "tier0/platform.h"
#include "mathlib/vector.h"
#include <cstring>

// ============================================================================
// Interfaces & Types
// ============================================================================

struct IUniformRandomStream
{
    virtual void  SetSeed(int iSeed) = 0;                                          // +0x00
    virtual int   GetSeed() = 0;                                                   // +0x08
    virtual float RandomFloat(float flMinVal, float flMaxVal) = 0;                 // +0x10
    virtual int   RandomInt(int iMinVal, int iMaxVal) = 0;                         // +0x18
    virtual float RandomFloatExp(float flMinVal, float flMaxVal, float flExp) = 0; // +0x20
};

struct IBaseFileSystem
{
    virtual int   Read(void* pOutput, int size, void* file) = 0;                             // +0x00
    virtual int   Write(const void* pInput, int size, void* file) = 0;                       // +0x08
    virtual void* Open(const char* pFileName, const char* pOptions, const char* pathID) = 0; // +0x10
    virtual void  Close(void* file) = 0;                                                     // +0x18
    virtual void  Seek(void* file, int pos, int seekType) = 0;                               // +0x20
    virtual uint  Tell(void* file) = 0;                                                      // +0x28
    virtual uint  Size(void* file) = 0;                                                      // +0x30
    virtual uint  SizeByName(const char* pFileName, const char* pPathID) = 0;                // +0x38
    virtual void  Slot08() = 0;                                                              // +0x40
    virtual void  Slot09() = 0;                                                              // +0x48
    virtual bool  FileExists(const char* pFileName, const char* pPathID) = 0;                // +0x50
};

struct IFileSystem
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void RemoveFile(const char* pRelativePath, const char* pathID) = 0;                  // +0x0a0
    virtual bool RenameFile(const char* pOldPath, const char* pNewPath, const char* pathID) = 0; // +0x0a8
    virtual void CreateDirHierarchy(const char* path, const char* pathID) = 0;                   // +0x0b0
    virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0;
    virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0;
    virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0; virtual void Slot34() = 0;
    virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0; virtual void Slot38() = 0;
    virtual void Slot39() = 0; virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0;
    virtual void Slot43() = 0; virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0;
    virtual void Slot47() = 0; virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot50() = 0;
    virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0; virtual void Slot54() = 0;
    virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0; virtual void Slot58() = 0;
    virtual void* OpenEx(const char* pFileName, const char* pOptions, u32 flags, const char* pathID, char** ppszResolvedFilename) = 0; // +0x1d8
};

struct IGameUI
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0;
    virtual bool IsLoadscreenVisible() = 0;                // +0x0b8
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual bool IsDevErrorScreenShowing() = 0;            // +0x0e8
    virtual bool IsDevErrorScreenInLockout() = 0;          // +0x0f0
    virtual bool IsLoadingProgressScreenShowing() = 0;     // +0x0f8
    virtual bool IsGenericConfirmationScreenShowing() = 0; // +0x100
};

struct IEngineAppSystem
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual int  Run() = 0; // +0x48
};

struct IClientDLL
{
    virtual void Slot00() = 0;
    virtual void Shutdown() = 0; // +0x008
    virtual void Slot02() = 0; virtual void Slot03() = 0; virtual void Slot04() = 0; virtual void Slot05() = 0;
    virtual void Slot06() = 0; virtual void Slot07() = 0; virtual void Slot08() = 0; virtual void Slot09() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot20() = 0; virtual void Slot21() = 0;
    virtual void Slot22() = 0; virtual void Slot23() = 0; virtual void Slot24() = 0; virtual void Slot25() = 0;
    virtual void Slot26() = 0; virtual void Slot27() = 0; virtual void Slot28() = 0; virtual void Slot29() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot40() = 0; virtual void Slot41() = 0;
    virtual void SetCrosshairAngle(const QAngle* angle) = 0; // +0x150
};

struct ICvarEngine
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0;
    virtual void UnregisterConCommands(int id) = 0; // +0x58
};

struct ITexture
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Download(void* pRect, int nAdditionalCreationFlags, int nFlags) = 0; // +0x88
};

struct IMaterialSystem
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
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
    virtual void Slot76() = 0;
    virtual void AddReleaseFunc(void* fn) = 0; // +0x268
    virtual void Slot78() = 0;
    virtual void AddRestoreFunc(void* fn) = 0; // +0x278
};

struct IStudioRender
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0; virtual void Slot17() = 0; virtual void Slot18() = 0; virtual void Slot19() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot30() = 0;
    virtual bool IsForcedMaterialOverride() = 0; // +0x0f8
};

struct IConVarIntSetter
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void SetValue(int value) = 0; // +0x80
};

struct IClientMaterialInit
{
    virtual void InitMaterials(IMaterialSystem* pMatSys, IStudioRender* pStudioRender) = 0;
};

struct IPakFileSystem
{
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0; virtual void Slot11() = 0;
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
    virtual void Slot80() = 0; virtual void Slot81() = 0; virtual void Slot82() = 0;
    virtual void UnmountVPK(void* pHandle) = 0; // +0x298
};

struct IEngineClientReparse
{
    virtual void Slot000() = 0; virtual void Slot001() = 0; virtual void Slot002() = 0; virtual void Slot003() = 0;
    virtual void Slot004() = 0; virtual void Slot005() = 0; virtual void Slot006() = 0; virtual void Slot007() = 0;
    virtual void Slot008() = 0; virtual void Slot009() = 0; virtual void Slot010() = 0; virtual void Slot011() = 0;
    virtual void Slot012() = 0; virtual void Slot013() = 0; virtual void Slot014() = 0; virtual void Slot015() = 0;
    virtual void Slot016() = 0; virtual void Slot017() = 0; virtual void Slot018() = 0; virtual void Slot019() = 0;
    virtual void Slot020() = 0; virtual void Slot021() = 0;
    virtual void ServerCmd(const char* szCmdString, bool bReliable) = 0; // +0x0b0
    virtual void Slot023() = 0; virtual void Slot024() = 0; virtual void Slot025() = 0; virtual void Slot026() = 0;
    virtual void Slot027() = 0; virtual void Slot028() = 0; virtual void Slot029() = 0; virtual void Slot030() = 0;
    virtual void Slot031() = 0; virtual void Slot032() = 0; virtual void Slot033() = 0; virtual void Slot034() = 0;
    virtual void Slot035() = 0; virtual void Slot036() = 0; virtual void Slot037() = 0; virtual void Slot038() = 0;
    virtual void Slot039() = 0; virtual void Slot040() = 0; virtual void Slot041() = 0; virtual void Slot042() = 0;
    virtual void Slot043() = 0; virtual void Slot044() = 0; virtual void Slot045() = 0; virtual void Slot046() = 0;
    virtual void Slot047() = 0; virtual void Slot048() = 0; virtual void Slot049() = 0; virtual void Slot050() = 0;
    virtual void Slot051() = 0; virtual void Slot052() = 0; virtual void Slot053() = 0; virtual void Slot054() = 0;
    virtual void Slot055() = 0; virtual void Slot056() = 0; virtual void Slot057() = 0; virtual void Slot058() = 0;
    virtual void Slot059() = 0; virtual void Slot060() = 0; virtual void Slot061() = 0; virtual void Slot062() = 0;
    virtual void Slot063() = 0; virtual void Slot064() = 0; virtual void Slot065() = 0; virtual void Slot066() = 0;
    virtual void Slot067() = 0; virtual void Slot068() = 0; virtual void Slot069() = 0; virtual void Slot070() = 0;
    virtual void Slot071() = 0; virtual void Slot072() = 0; virtual void Slot073() = 0; virtual void Slot074() = 0;
    virtual void Slot075() = 0; virtual void Slot076() = 0; virtual void Slot077() = 0; virtual void Slot078() = 0;
    virtual void Slot079() = 0; virtual void Slot080() = 0; virtual void Slot081() = 0; virtual void Slot082() = 0;
    virtual void Slot083() = 0; virtual void Slot084() = 0; virtual void Slot085() = 0; virtual void Slot086() = 0;
    virtual void Slot087() = 0; virtual void Slot088() = 0; virtual void Slot089() = 0; virtual void Slot090() = 0;
    virtual void Slot091() = 0; virtual void Slot092() = 0; virtual void Slot093() = 0; virtual void Slot094() = 0;
    virtual void Slot095() = 0; virtual void Slot096() = 0; virtual void Slot097() = 0; virtual void Slot098() = 0;
    virtual void Slot099() = 0; virtual void Slot100() = 0; virtual void Slot101() = 0; virtual void Slot102() = 0;
    virtual void Slot103() = 0; virtual void Slot104() = 0; virtual void Slot105() = 0; virtual void Slot106() = 0;
    virtual void Slot107() = 0; virtual void Slot108() = 0; virtual void Slot109() = 0; virtual void Slot110() = 0;
    virtual void Slot111() = 0; virtual void Slot112() = 0; virtual void Slot113() = 0; virtual void Slot114() = 0;
    virtual void Slot115() = 0; virtual void Slot116() = 0; virtual void Slot117() = 0; virtual void Slot118() = 0;
    virtual void Slot119() = 0; virtual void Slot120() = 0; virtual void Slot121() = 0; virtual void Slot122() = 0;
    virtual void Slot123() = 0; virtual void Slot124() = 0; virtual void Slot125() = 0; virtual void Slot126() = 0;
    virtual void Slot127() = 0; virtual void Slot128() = 0; virtual void Slot129() = 0; virtual void Slot130() = 0;
    virtual void Slot131() = 0; virtual void Slot132() = 0; virtual void Slot133() = 0; virtual void Slot134() = 0;
    virtual void Slot135() = 0; virtual void Slot136() = 0; virtual void Slot137() = 0; virtual void Slot138() = 0;
    virtual void Slot139() = 0; virtual void Slot140() = 0; virtual void Slot141() = 0; virtual void Slot142() = 0;
    virtual void Slot143() = 0; virtual void Slot144() = 0; virtual void Slot145() = 0; virtual void Slot146() = 0;
    virtual void Slot147() = 0; virtual void Slot148() = 0; virtual void Slot149() = 0; virtual void Slot150() = 0;
    virtual void Slot151() = 0; virtual void Slot152() = 0; virtual void Slot153() = 0; virtual void Slot154() = 0;
    virtual void Slot155() = 0; virtual void Slot156() = 0; virtual void Slot157() = 0; virtual void Slot158() = 0;
    virtual void Slot159() = 0; virtual void Slot160() = 0; virtual void Slot161() = 0; virtual void Slot162() = 0;
    virtual void Slot163() = 0; virtual void Slot164() = 0; virtual void Slot165() = 0; virtual void Slot166() = 0;
    virtual void Slot167() = 0; virtual void Slot168() = 0; virtual void Slot169() = 0; virtual void Slot170() = 0;
    virtual void Slot171() = 0; virtual void Slot172() = 0; virtual void Slot173() = 0; virtual void Slot174() = 0;
    virtual void Slot175() = 0; virtual void Slot176() = 0; virtual void Slot177() = 0; virtual void Slot178() = 0;
    virtual void Slot179() = 0; virtual void Slot180() = 0; virtual void Slot181() = 0; virtual void Slot182() = 0;
    virtual void Slot183() = 0; virtual void Slot184() = 0; virtual void Slot185() = 0; virtual void Slot186() = 0;
    virtual void Slot187() = 0; virtual void Slot188() = 0; virtual void Slot189() = 0; virtual void Slot190() = 0;
    virtual void Slot191() = 0; virtual void Slot192() = 0; virtual void Slot193() = 0; virtual void Slot194() = 0;
    virtual void Slot195() = 0; virtual void Slot196() = 0;
    virtual bool IsInGame() = 0; // +0x628
    virtual void Slot198() = 0; virtual void Slot199() = 0; virtual void Slot200() = 0; virtual void Slot201() = 0;
    virtual void Slot202() = 0; virtual void Slot203() = 0; virtual void Slot204() = 0; virtual void Slot205() = 0;
    virtual void Slot206() = 0; virtual void Slot207() = 0; virtual void Slot208() = 0; virtual void Slot209() = 0;
    virtual void Slot210() = 0; virtual void Slot211() = 0; virtual void Slot212() = 0; virtual void Slot213() = 0;
    virtual void Slot214() = 0; virtual void Slot215() = 0; virtual void Slot216() = 0; virtual void Slot217() = 0;
    virtual void Slot218() = 0; virtual void Slot219() = 0; virtual void Slot220() = 0; virtual void Slot221() = 0;
    virtual void Slot222() = 0; virtual void Slot223() = 0; virtual void Slot224() = 0; virtual void Slot225() = 0;
    virtual void Slot226() = 0; virtual void Slot227() = 0; virtual void Slot228() = 0; virtual void Slot229() = 0;
    virtual void Slot230() = 0; virtual void Slot231() = 0; virtual void Slot232() = 0; virtual void Slot233() = 0;
    virtual void Slot234() = 0; virtual void Slot235() = 0; virtual void Slot236() = 0; virtual void Slot237() = 0;
    virtual void Slot238() = 0; virtual void Slot239() = 0; virtual void Slot240() = 0; virtual void Slot241() = 0;
    virtual void Slot242() = 0; virtual void Slot243() = 0; virtual void Slot244() = 0; virtual void Slot245() = 0;
    virtual void Slot246() = 0; virtual void Slot247() = 0; virtual void Slot248() = 0; virtual void Slot249() = 0;
    virtual void Slot250() = 0; virtual void Slot251() = 0; virtual void Slot252() = 0; virtual void Slot253() = 0;
    virtual void Slot254() = 0; virtual void Slot255() = 0; virtual void Slot256() = 0; virtual void Slot257() = 0;
    virtual void Slot258() = 0; virtual void Slot259() = 0; virtual void Slot260() = 0; virtual void Slot261() = 0;
    virtual void Slot262() = 0; virtual void Slot263() = 0; virtual void Slot264() = 0; virtual void Slot265() = 0;
    virtual void Slot266() = 0; virtual void Slot267() = 0; virtual void Slot268() = 0; virtual void Slot269() = 0;
    virtual void Slot270() = 0; virtual void Slot271() = 0; virtual void Slot272() = 0; virtual void Slot273() = 0;
    virtual void Slot274() = 0; virtual void Slot275() = 0; virtual void Slot276() = 0; virtual void Slot277() = 0;
    virtual void Slot278() = 0; virtual void Slot279() = 0; virtual void Slot280() = 0; virtual void Slot281() = 0;
    virtual void Slot282() = 0; virtual void Slot283() = 0; virtual void Slot284() = 0; virtual void Slot285() = 0;
    virtual void Slot286() = 0; virtual void Slot287() = 0; virtual void Slot288() = 0; virtual void Slot289() = 0;
    virtual void Slot290() = 0; virtual void Slot291() = 0; virtual void Slot292() = 0; virtual void Slot293() = 0;
    virtual void Slot294() = 0; virtual void Slot295() = 0; virtual void Slot296() = 0; virtual void Slot297() = 0;
    virtual void Slot298() = 0; virtual void Slot299() = 0; virtual void Slot300() = 0; virtual void Slot301() = 0;
    virtual void Slot302() = 0; virtual void Slot303() = 0; virtual void Slot304() = 0; virtual void Slot305() = 0;
    virtual void Slot306() = 0; virtual void Slot307() = 0; virtual void Slot308() = 0;
    virtual bool IsListenServer() = 0; // +0x9a8
};

struct CResListGenerator
{
    void** m_vtable;       // +0x000
    bool   m_bInitialized; // +0x008
    bool   m_bActive;      // +0x009
    u8     m_pad0A[0x14E]; // +0x00A
    int    m_nCurrentMap;  // +0x158
};

struct SVC_CrosshairAngle
{
    u8     m_pad00[0x20];
    QAngle m_Angle; // +0x20
};

struct CCheckerboardTexture
{
    virtual ~CCheckerboardTexture() {}
};

struct VoiceRecord_DSound
{
    u8    m_pad00[0x18];
    void* m_pCaptureBuf;  // +0x18
    void* m_hNotifyEvent; // +0x20
    u32   m_nChunkSamples;// +0x28
    u32   m_pad2C;
    u64   m_nTotalSamples;// +0x30
    s64   m_nStartPos;    // +0x38
};

struct CCommandBufferSlot
{
    u8 m_data[0x2698];
};

struct CDiscardableArrayChar
{
    int   m_nHandle;
    u32   m_pad04;
    void* m_pStore;
};

struct CAVIMaterial
{
    void**    m_vtable;        // +0x00
    void*     m_pMaterial;     // +0x08
    u64       m_pad10;         // +0x10
    ITexture* m_pTexture;      // +0x18
    u64       m_pad20;         // +0x20
    void*     m_pAVIStream;    // +0x28
    u64       m_pad30;         // +0x30
    int       m_nWidth;        // +0x38
    int       m_nHeight;       // +0x3C
    int       m_nFrameRate;    // +0x40
    int       m_nFrameCount;   // +0x44
    int       m_nCurrentFrame; // +0x48
};

struct CAviMaterialHandleEntry
{
    CAVIMaterial* m_pMaterial;
    u64           m_nMeta;
};

struct CAviFileEntry
{
    u8 m_data[0xA8];
};

struct CAvi
{
    void**                   m_vtable;        // +0x00
    u64                      m_pad08;         // +0x08
    CAviFileEntry*           m_pAVIFiles;     // +0x10
    u8                       m_pad18[0x28];   // +0x18
    CAviMaterialHandleEntry* m_pAVIMaterials; // +0x40
};

struct CModAppSystemGroup
{
    u8   m_pad00[0xA8];
    bool m_bServerOnly; // +0xA8
};

struct CCommandArgs
{
    int         m_nPad00;
    int         m_nArgc;      // +0x004
    u8          m_pad08[0x410];
    const char* m_ppArgv[64]; // +0x418
};

struct CMDLVCollideNode
{
    u8 m_pad00[0x10];
    u8 m_vcollide[16]; // +0x10
};

struct CMDLStudioInner
{
    u8                m_pad00[0x18];
    CMDLVCollideNode* m_pVCollide; // +0x18
};

struct CMDLStudioData
{
    u64              m_pad00;
    CMDLStudioInner* m_pInner; // +0x08
};

struct CMDLCacheEntry
{
    CMDLStudioData* m_pStudioData; // +0x00
};

struct CMDLDictSlot
{
    u64             m_pad00[2];
    CMDLCacheEntry* m_pEntry; // +0x10
}; // 24 bytes

struct CMixerControls
{
    void** m_vtable;     // +0x00
    void*  m_hMixer;     // +0x08
    u8     m_pad10[0x18];// +0x10
    struct ControlInfo_t
    {
        bool m_bValid;
        u8   m_pad[11];
    } m_Controls[3];     // +0x28 (stride 12 bytes)
};

struct MIXERCONTROLDETAILS_t
{
    u32   cbStruct;       // +0x00
    u32   dwControlID;    // +0x04
    u32   cChannels;      // +0x08
    u32   cMultipleItems; // +0x0C
    u32   pad10;          // +0x10
    u32   cbDetails;      // +0x14
    void* paDetails;      // +0x18
}; // 0x20 bytes

struct ConVarMixer_t
{
    u8    m_pad00[0x68];
    float m_flValue; // +0x68
    int   m_nValue;  // +0x6C
};

extern "C" {
extern int                  g_nHostVersion;
extern char                 g_PrintMessageBuffer[4096];
extern bool                 g_bPersistenceDataDefValid;
extern bool                 g_bLowViolenceMode;
extern IEngineAppSystem*    g_pEngineAppSystem;
extern u8                   g_EngineRandomStream[64];
extern u8*                  g_pFullFileSystem;
extern IGameUI*             g_pGameUI;
extern IClientDLL*          g_pClientDLL;
extern void*                CreateInterfaceInternal_Ref(const char* pName, int* pReturnCode);
extern void*                CL_AllocDlight_Internal(int key);
extern void                 SizedDelete_Engine(void* ptr, size_t size);
extern void                 AddLineOverlayAlpha_Internal(const Vector& origin, const Vector& dest, int r, int g, int b, int a, bool noDepthTest, float flDuration);

extern ICvarEngine*         g_pCVarEngine;
extern bool                 g_bConVarRegisteredEngine;
extern int                  s_nDLLIdentifierEngine;
extern void                 ConVar_RegisterEngine(int nCVarFlag, void* pAccessor);

extern double               g_flLastScriptErrorTime;
extern double               Plat_FloatTime_Ref();
extern void                 SQVM_LogicError(bool bFlag);
extern void                 LocalizeToUTF8_Internal(const char* pSrc, char* pDst, int dstSize, void* a4, int a5, void* a6);
extern void                 GetFriendListDetailsAndPresence_Internal(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7);

extern u8                   g_CbufMutex[64];
extern CCommandBufferSlot   g_CommandBuffers[4];
extern void                 CCommandBuffer_AddText(CCommandBufferSlot* pBuf, const char* pText, int nTickDelay, int nSource);

extern int                  ExtractCollision_Internal(void* pStore, int handle);
extern int                  g_nMapLoadRefCount;
extern void*                g_pMapLoadFile;
extern u8                   g_MapLoadState[0x810];
extern void*                g_pMapLoadExtra;
extern void                 DrawBrushModelEx_Internal(void* a1, void* a2, void* a3, void* a4, void* a5, int a6);

extern void                 CAviFile_AppendMovieFrame(CAviFileEntry* pFile, const void* pRGBData);

extern IMaterialSystem*     g_pMaterialSystem;
extern IStudioRender*       g_pStudioRender;
extern IConVarIntSetter*    g_pMatForceOverrideCvar;
extern IClientMaterialInit* g_pClientMaterialInit;
extern void                 MatSystem_ReleaseFunc();
extern void                 MatSystem_RestoreFunc();
extern void                 UpdateMaterialSystemConfig();
extern void                 InitMaterialSystem_Finish();

extern IPakFileSystem*      g_pPakFileSystem;
extern void*                g_pEngineAPISubObj;
extern void                 JT_HelpWithAnything(bool bFlag);

extern void*                g_pServerModule;
extern void                 (*g_pfnServerShutdown)();
extern void*                g_pServerGameDLL;
extern void*                g_pServerGameEnts;
extern void*                g_pServerGameClients;
extern void*                g_pClientModule;
extern void*                g_pClientExtra;

extern int                  g_nOriginDisabledSys;
extern bool                 g_bOriginInitSys;
extern void*                g_pOriginSDKSys;
extern bool                 g_bOriginLoggedInSys;
extern int                  g_nGameModeSys;
extern bool                 g_bMapChangeFlag1;
extern bool                 g_bMapChangeFlag2;
extern int                  g_nServerStateSys;
extern void                 SetLaunchOptions();
extern void                 HostState_ChangeLevelMP(const char* pMap, const char* pStartSpot);

extern IEngineClientReparse* g_pEngineClientReparse;
extern u8                    g_WeaponParseMutex[64];
extern void                  WeaponParse_LoadServerData(bool bFlag);
extern void                  WeaponParse_LoadClientData(bool bClientOnly, bool bFlag);

extern u8                    g_MDLCacheMutex[64];
extern CMDLDictSlot*         g_pMDLDictSlots;

extern ConVarMixer_t*        g_pMixerCvar0;
extern ConVarMixer_t*        g_pMixerCvar1;
extern ConVarMixer_t*        g_pMixerCvar2;

extern __declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);
extern __declspec(dllimport) void __stdcall LeaveCriticalSection(void* lpCriticalSection);
extern __declspec(dllimport) u32  __stdcall WaitForSingleObject(void* hHandle, u32 dwMilliseconds);
extern __declspec(dllimport) void __stdcall AVIFileExit();
extern __declspec(dllimport) int  __stdcall FreeLibrary(void* hLibModule);
extern __declspec(dllimport) u32  __stdcall mixerSetControlDetails(void* hmxobj, MIXERCONTROLDETAILS_t* pmxcd, u32 fdwDetails);
}

static const u16 AVI_INVALID_HANDLE = 0xFFFF;

static FORCEINLINE IFileSystem* FullFileSystem()
{
    return (IFileSystem*)g_pFullFileSystem;
}

static FORCEINLINE IBaseFileSystem* BaseFileSystem()
{
    return (IBaseFileSystem*)(g_pFullFileSystem + 8);
}

// ============================================================================
// Host & EngineClient queries
// ============================================================================

// @decomp va=0x1401fe150 symbol=Sys_GetHostVersion status=cleaned name=Sys_GetHostVersion subsys=engine_core
extern "C" DECOMP_NOINLINE int Sys_GetHostVersion()
{
    return g_nHostVersion;
}

// @decomp va=0x1401b5a00 symbol=COM_GetPrintMessageBuffer status=cleaned name=COM_GetPrintMessageBuffer subsys=engine_core
extern "C" DECOMP_NOINLINE char* COM_GetPrintMessageBuffer()
{
    return g_PrintMessageBuffer;
}

// @decomp va=0x1401ff240 symbol=CMoveHelperClient_GetName status=cleaned name=CMoveHelperClient::GetName subsys=engine_core
extern "C" DECOMP_NOINLINE const char* CMoveHelperClient_GetName(void* /*self*/, void* /*handle*/)
{
    return "";
}

// @decomp va=0x1401ff5d0 symbol=Host_IsPersistenceDataDefValid status=cleaned name=Host_IsPersistenceDataDefValid subsys=engine_core
extern "C" DECOMP_NOINLINE bool Host_IsPersistenceDataDefValid()
{
    return g_bPersistenceDataDefValid;
}

// @decomp va=0x140205300 symbol=Host_IsInLowViolenceMode status=cleaned name=Host_IsInLowViolenceMode subsys=engine_core
extern "C" DECOMP_NOINLINE bool Host_IsInLowViolenceMode()
{
    return g_bLowViolenceMode;
}

// @decomp va=0x1401f72c0 symbol=CEngineAPI_QueryInterface status=cleaned name=CEngineAPI::QueryInterface subsys=engine_core
extern "C" DECOMP_NOINLINE void* CEngineAPI_QueryInterface(void* /*self*/, const char* pInterfaceName)
{
    return CreateInterfaceInternal_Ref(pInterfaceName, NULL);
}

// @decomp va=0x14044b6d0 symbol=CSourceAppSystemGroup_Main status=cleaned name=CSourceAppSystemGroup::Main subsys=engine_core
extern "C" DECOMP_NOINLINE int CSourceAppSystemGroup_Main(void* /*self*/)
{
    return g_pEngineAppSystem->Run();
}

// @decomp va=0x14027e9f0 symbol=CVEfx_CL_AllocDlight status=cleaned name=CVEfx::CL_AllocDlight subsys=engine_core
extern "C" DECOMP_NOINLINE void* CVEfx_CL_AllocDlight(void* /*self*/, int key)
{
    return CL_AllocDlight_Internal(key);
}

// @decomp va=0x1402a4680 symbol=VoiceRecord_DSound_RecordStart status=cleaned name=VoiceRecord_DSound::RecordStart subsys=engine_core
extern "C" DECOMP_NOINLINE bool VoiceRecord_DSound_RecordStart(VoiceRecord_DSound* self)
{
    self->m_nStartPos = -1;
    return true;
}

// @decomp va=0x1402a49d0 symbol=VoiceRecord_DSound_Idle status=cleaned name=VoiceRecord_DSound::Idle subsys=engine_core
extern "C" DECOMP_NOINLINE void VoiceRecord_DSound_Idle(VoiceRecord_DSound* self)
{
    if (self->m_pCaptureBuf)
    {
        if (WaitForSingleObject(self->m_hNotifyEvent, 0) == 0)
        {
            self->m_nTotalSamples += self->m_nChunkSamples;
        }
    }
}

// @decomp va=0x1402a4660 symbol=CCheckerboardTexture_Release status=cleaned name=CCheckerboardTexture::Release subsys=engine_core
extern "C" DECOMP_NOINLINE void CCheckerboardTexture_Release(CCheckerboardTexture* self)
{
    delete self;
}

// @decomp va=0x14022f0b0 symbol=CNetConsoleMgr_OnSocketClosed status=cleaned name=CNetConsoleMgr::OnSocketClosed subsys=engine_core
extern "C" DECOMP_NOINLINE void CNetConsoleMgr_OnSocketClosed(void* /*self*/, int /*sock*/, int /*reason*/, void* pContext)
{
    if (pContext)
    {
        SizedDelete_Engine(pContext, 0x810);
    }
}

// @decomp va=0x14028e820 symbol=CClientState_ProcessCrosshairAngle status=cleaned name=CClientState::ProcessCrosshairAngle subsys=engine_core
extern "C" DECOMP_NOINLINE bool CClientState_ProcessCrosshairAngle(void* /*self*/, const SVC_CrosshairAngle* msg)
{
    g_pClientDLL->SetCrosshairAngle(&msg->m_Angle);
    return true;
}

// ============================================================================
// CEngineUniformRandomStream
// ============================================================================

// @decomp va=0x14027aa20 symbol=CEngineUniformRandomStream_SetSeed status=cleaned name=CEngineUniformRandomStream::SetSeed subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineUniformRandomStream_SetSeed(void* /*self*/, int iSeed)
{
    ((IUniformRandomStream*)g_EngineRandomStream)->SetSeed(iSeed);
}

// @decomp va=0x14027aa40 symbol=CEngineUniformRandomStream_GetSeed status=cleaned name=CEngineUniformRandomStream::GetSeed subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineUniformRandomStream_GetSeed(void* /*self*/)
{
    return ((IUniformRandomStream*)g_EngineRandomStream)->GetSeed();
}

// @decomp va=0x14027aa60 symbol=CEngineUniformRandomStream_RandomFloat status=cleaned name=CEngineUniformRandomStream::RandomFloat subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineUniformRandomStream_RandomFloat(void* /*self*/, float flMinVal, float flMaxVal)
{
    return ((IUniformRandomStream*)g_EngineRandomStream)->RandomFloat(flMinVal, flMaxVal);
}

// @decomp va=0x14027aa80 symbol=CEngineUniformRandomStream_RandomFloatExp status=cleaned name=CEngineUniformRandomStream::RandomFloatExp subsys=engine_core
extern "C" DECOMP_NOINLINE float CEngineUniformRandomStream_RandomFloatExp(void* /*self*/, float flMinVal, float flMaxVal, float flExp)
{
    return ((IUniformRandomStream*)g_EngineRandomStream)->RandomFloatExp(flMinVal, flMaxVal, flExp);
}

// @decomp va=0x14027aaa0 symbol=CEngineUniformRandomStream_RandomInt status=cleaned name=CEngineUniformRandomStream::RandomInt subsys=engine_core
extern "C" DECOMP_NOINLINE int CEngineUniformRandomStream_RandomInt(void* /*self*/, int iMinVal, int iMaxVal)
{
    return ((IUniformRandomStream*)g_EngineRandomStream)->RandomInt(iMinVal, iMaxVal);
}

// ============================================================================
// CSaveRestoreFileSystemPassthrough
// ============================================================================

// @decomp va=0x14027eaa0 symbol=CSaveRestoreFileSystemPassthrough_RemoveFile status=cleaned name=CSaveRestoreFileSystemPassthrough::RemoveFile subsys=engine_core
extern "C" DECOMP_NOINLINE void CSaveRestoreFileSystemPassthrough_RemoveFile(void* /*self*/, const char* pRelativePath, const char* pathID)
{
    FullFileSystem()->RemoveFile(pRelativePath, pathID);
}

// @decomp va=0x14027eac0 symbol=CSaveRestoreFileSystemPassthrough_RenameFile status=cleaned name=CSaveRestoreFileSystemPassthrough::RenameFile subsys=engine_core
extern "C" DECOMP_NOINLINE bool CSaveRestoreFileSystemPassthrough_RenameFile(void* /*self*/, const char* pOldPath, const char* pNewPath, const char* pathID)
{
    return FullFileSystem()->RenameFile(pOldPath, pNewPath, pathID);
}

// @decomp va=0x14027ebf0 symbol=CSaveRestoreFileSystemPassthrough_CreateDirHierarchy status=cleaned name=CSaveRestoreFileSystemPassthrough::CreateDirHierarchy subsys=engine_core
extern "C" DECOMP_NOINLINE void CSaveRestoreFileSystemPassthrough_CreateDirHierarchy(void* /*self*/, const char* path, const char* pathID)
{
    FullFileSystem()->CreateDirHierarchy(path, pathID);
}

// @decomp va=0x14027eae0 symbol=CSaveRestoreFileSystemPassthrough_Open status=cleaned name=CSaveRestoreFileSystemPassthrough::Open subsys=engine_core
extern "C" DECOMP_NOINLINE void* CSaveRestoreFileSystemPassthrough_Open(void* /*self*/, const char* pFullName, const char* pOptions, const char* pathID)
{
    return FullFileSystem()->OpenEx(pFullName, pOptions, 0, pathID, NULL);
}

// @decomp va=0x14027eb30 symbol=CSaveRestoreFileSystemPassthrough_Read status=cleaned name=CSaveRestoreFileSystemPassthrough::Read subsys=engine_core
extern "C" DECOMP_NOINLINE int CSaveRestoreFileSystemPassthrough_Read(void* /*self*/, void* pOutput, int size, void* file)
{
    return BaseFileSystem()->Read(pOutput, size, file);
}

// @decomp va=0x14027eb50 symbol=CSaveRestoreFileSystemPassthrough_Write status=cleaned name=CSaveRestoreFileSystemPassthrough::Write subsys=engine_core
extern "C" DECOMP_NOINLINE int CSaveRestoreFileSystemPassthrough_Write(void* /*self*/, const void* pInput, int size, void* file)
{
    return BaseFileSystem()->Write(pInput, size, file);
}

// @decomp va=0x14027eb10 symbol=CSaveRestoreFileSystemPassthrough_Close status=cleaned name=CSaveRestoreFileSystemPassthrough::Close subsys=engine_core
extern "C" DECOMP_NOINLINE void CSaveRestoreFileSystemPassthrough_Close(void* /*self*/, void* file)
{
    BaseFileSystem()->Close(file);
}

// @decomp va=0x14027eb70 symbol=CSaveRestoreFileSystemPassthrough_Seek status=cleaned name=CSaveRestoreFileSystemPassthrough::Seek subsys=engine_core
extern "C" DECOMP_NOINLINE void CSaveRestoreFileSystemPassthrough_Seek(void* /*self*/, void* file, int pos, int seekType)
{
    BaseFileSystem()->Seek(file, pos, seekType);
}

// @decomp va=0x14027eb90 symbol=CSaveRestoreFileSystemPassthrough_Tell status=cleaned name=CSaveRestoreFileSystemPassthrough::Tell subsys=engine_core
extern "C" DECOMP_NOINLINE uint CSaveRestoreFileSystemPassthrough_Tell(void* /*self*/, void* file)
{
    return BaseFileSystem()->Tell(file);
}

// @decomp va=0x14027ebd0 symbol=CSaveRestoreFileSystemPassthrough_SizeHandle status=cleaned name=CSaveRestoreFileSystemPassthrough::Size subsys=engine_core
extern "C" DECOMP_NOINLINE uint CSaveRestoreFileSystemPassthrough_SizeHandle(void* /*self*/, void* file)
{
    return BaseFileSystem()->Size(file);
}

// @decomp va=0x14027ebb0 symbol=CSaveRestoreFileSystemPassthrough_SizeName status=cleaned name=CSaveRestoreFileSystemPassthrough::Size subsys=engine_core
extern "C" DECOMP_NOINLINE uint CSaveRestoreFileSystemPassthrough_SizeName(void* /*self*/, const char* pFileName, const char* pPathID)
{
    return BaseFileSystem()->SizeByName(pFileName, pPathID);
}

// @decomp va=0x14027ea80 symbol=CSaveRestoreFileSystemPassthrough_FileExists status=cleaned name=CSaveRestoreFileSystemPassthrough::FileExists subsys=engine_core
extern "C" DECOMP_NOINLINE bool CSaveRestoreFileSystemPassthrough_FileExists(void* /*self*/, const char* pFileName, const char* pPathID)
{
    return BaseFileSystem()->FileExists(pFileName, pPathID);
}

// ============================================================================
// CEngineVGui & CResListGenerator & DebugOverlay
// ============================================================================

// @decomp va=0x1402820e0 symbol=CEngineVGui_IsDevErrorScreenShowing status=cleaned name=CEngineVGui::IsDevErrorScreenShowing subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineVGui_IsDevErrorScreenShowing(void* /*self*/)
{
    return g_pGameUI && g_pGameUI->IsDevErrorScreenShowing();
}

// @decomp va=0x140282110 symbol=CEngineVGui_IsLoadingProgressScreenShowing status=cleaned name=CEngineVGui::IsLoadingProgressScreenShowing subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineVGui_IsLoadingProgressScreenShowing(void* /*self*/)
{
    return g_pGameUI && g_pGameUI->IsLoadingProgressScreenShowing();
}

// @decomp va=0x140282140 symbol=CEngineVGui_IsDevErrorScreenInLockout status=cleaned name=CEngineVGui::IsDevErrorScreenInLockout subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineVGui_IsDevErrorScreenInLockout(void* /*self*/)
{
    return g_pGameUI && g_pGameUI->IsDevErrorScreenInLockout();
}

// @decomp va=0x140282170 symbol=CEngineVGui_IsGenericConfirmationScreenShowing status=cleaned name=CEngineVGui::IsGenericConfirmationScreenShowing subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineVGui_IsGenericConfirmationScreenShowing(void* /*self*/)
{
    return g_pGameUI && g_pGameUI->IsGenericConfirmationScreenShowing();
}

// @decomp va=0x1402830a0 symbol=CEngineVGui_IsLoadscreenVisible status=cleaned name=CEngineVGui::IsLoadscreenVisible subsys=engine_core
extern "C" DECOMP_NOINLINE bool CEngineVGui_IsLoadscreenVisible(void* /*self*/)
{
    return g_pGameUI && g_pGameUI->IsLoadscreenVisible();
}

// @decomp va=0x14044e220 symbol=CResListGenerator_IsActive status=cleaned name=CResListGenerator::IsActive subsys=engine_core
extern "C" DECOMP_NOINLINE bool CResListGenerator_IsActive(const CResListGenerator* self)
{
    return self->m_bInitialized && self->m_bActive;
}

// @decomp va=0x14044e730 symbol=CResListGenerator_ShouldContinue status=cleaned name=CResListGenerator::ShouldContinue subsys=engine_core
extern "C" DECOMP_NOINLINE bool CResListGenerator_ShouldContinue(const CResListGenerator* self)
{
    return self->m_bActive && self->m_nCurrentMap < 3;
}

// @decomp va=0x1402093e0 symbol=CIVDebugOverlay_AddLineOverlayAlpha status=cleaned name=CIVDebugOverlay::AddLineOverlayAlpha subsys=engine_core
extern "C" DECOMP_NOINLINE void CIVDebugOverlay_AddLineOverlayAlpha(
    void* /*self*/,
    const Vector& origin,
    const Vector& dest,
    int r,
    int g,
    int b,
    int a,
    bool noDepthTest,
    float flDuration)
{
    AddLineOverlayAlpha_Internal(origin, dest, r, g, b, a, noDepthTest, flDuration);
}

// ============================================================================
// EngineClient, AppSystem, Cbuf & Map loading
// ============================================================================

// @decomp va=0x1401f7240 symbol=CTier1AppSystem_Init status=cleaned name=CTier1AppSystem<IPhysics,0>::Init subsys=engine_core
extern "C" DECOMP_NOINLINE int CTier1AppSystem_Init(void* /*self*/)
{
    if (g_pCVarEngine)
    {
        ConVar_RegisterEngine(0, NULL);
    }
    return 1;
}

// @decomp va=0x1402a1970 symbol=CTier1AppSystem_Shutdown status=cleaned name=CTier1AppSystem<IPhysics,0>::Shutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void CTier1AppSystem_Shutdown(void* /*self*/)
{
    if (g_pCVarEngine && g_bConVarRegisteredEngine)
    {
        g_pCVarEngine->UnregisterConCommands(s_nDLLIdentifierEngine);
        s_nDLLIdentifierEngine = -1;
        g_bConVarRegisteredEngine = false;
    }
}

#pragma float_control(precise, on, push)
// @decomp va=0x1401fe1a0 symbol=CEngineClient_OnScriptError status=cleaned name=CEngineClient::OnScriptError subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_OnScriptError(void* /*self*/, bool bFatal)
{
    if (g_flLastScriptErrorTime == 0.0)
    {
        g_flLastScriptErrorTime = Plat_FloatTime_Ref();
    }
    if (bFatal)
    {
        SQVM_LogicError(true);
    }
}
#pragma float_control(pop)

// @decomp va=0x1401fe1e0 symbol=CEngineClient_LocalizeToUTF8 status=cleaned name=CEngineClient::LocalizeToUTF8 subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_LocalizeToUTF8(
    void* /*self*/,
    const char* pSrc,
    char* pDst,
    int dstSize,
    void* a4,
    int a5,
    void* a6)
{
    LocalizeToUTF8_Internal(pSrc, pDst, dstSize, a4, a5, a6);
}

// @decomp va=0x140200bc0 symbol=CEngineClient_GetFriendListDetailsAndPresence status=cleaned name=CEngineClient::GetFriendListDetailsAndPresence subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineClient_GetFriendListDetailsAndPresence(
    void* /*self*/,
    void* a1,
    void* a2,
    void* a3,
    void* a4,
    void* a5,
    void* a6,
    void* a7)
{
    GetFriendListDetailsAndPresence_Internal(a1, a2, a3, a4, a5, a6, a7);
}

// @decomp va=0x14020d370 symbol=Cbuf_AddText status=cleaned name=Cbuf_AddText subsys=engine_core
extern "C" DECOMP_NOINLINE void Cbuf_AddText(int eTarget, const char* pText, int nTickDelay)
{
    EnterCriticalSection(g_CbufMutex);
    CCommandBuffer_AddText(&g_CommandBuffers[eTarget], pText, nTickDelay, -1);
    LeaveCriticalSection(g_CbufMutex);
}

// @decomp va=0x1402222b0 symbol=CDiscardableArray_ExtractCollision status=cleaned name=CDiscardableArray<char,16>::ExtractCollision subsys=engine_core
extern "C" DECOMP_NOINLINE void CDiscardableArray_ExtractCollision(CDiscardableArrayChar* self)
{
    self->m_nHandle = ExtractCollision_Internal(self->m_pStore, self->m_nHandle);
}

// @decomp va=0x14024c430 symbol=Map_LoadModel status=cleaned name=Map_LoadModel subsys=engine_core
extern "C" DECOMP_NOINLINE void Map_LoadModel()
{
    g_nMapLoadRefCount--;
    if (g_nMapLoadRefCount <= 0)
    {
        if (g_pMapLoadFile)
        {
            BaseFileSystem()->Close(g_pMapLoadFile);
            g_pMapLoadFile = NULL;
        }
        memset(g_MapLoadState, 0, sizeof(g_MapLoadState));
        g_pMapLoadExtra = NULL;
    }
}

// @decomp va=0x140285d10 symbol=CVRenderView_DrawBrushModelEx status=cleaned name=CVRenderView::DrawBrushModelEx subsys=engine_core
extern "C" DECOMP_NOINLINE void CVRenderView_DrawBrushModelEx(
    void* /*self*/,
    void* a1,
    void* a2,
    void* a3,
    void* a4,
    void* a5,
    int a6)
{
    DrawBrushModelEx_Internal(a1, a2, a3, a4, a5, a6);
}

// ============================================================================
// CAvi playback & recording
// ============================================================================

// @decomp va=0x1402abd50 symbol=CAvi_Shutdown status=cleaned name=CAvi::Shutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_Shutdown(void* /*self*/)
{
    AVIFileExit();
    if (g_pCVarEngine && g_bConVarRegisteredEngine)
    {
        g_pCVarEngine->UnregisterConCommands(s_nDLLIdentifierEngine);
        s_nDLLIdentifierEngine = -1;
        g_bConVarRegisteredEngine = false;
    }
}

// @decomp va=0x1402ac210 symbol=CAvi_AppendMovieFrame status=cleaned name=CAvi::AppendMovieFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_AppendMovieFrame(CAvi* self, u16 h, const void* pRGBData)
{
    if (h != AVI_INVALID_HANDLE)
    {
        CAviFile_AppendMovieFrame(&self->m_pAVIFiles[h], pRGBData);
    }
}

// @decomp va=0x1402ac540 symbol=CAvi_GetMaterial status=cleaned name=CAvi::GetMaterial subsys=engine_core
extern "C" DECOMP_NOINLINE void* CAvi_GetMaterial(const CAvi* self, u16 h)
{
    if (h != AVI_INVALID_HANDLE)
        return self->m_pAVIMaterials[h].m_pMaterial->m_pMaterial;
    return NULL;
}

// @decomp va=0x1402ac650 symbol=CAvi_GetFrameSize status=cleaned name=CAvi::GetFrameSize subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_GetFrameSize(const CAvi* self, u16 h, int* pWidth, int* pHeight)
{
    if (h != AVI_INVALID_HANDLE)
    {
        const CAVIMaterial* pMat = self->m_pAVIMaterials[h].m_pMaterial;
        *pWidth = pMat->m_nWidth;
        *pHeight = pMat->m_nHeight;
        return;
    }

    *pHeight = 1;
    *pWidth = 1;
}

// @decomp va=0x1402ac6f0 symbol=CAvi_SetFrame status=cleaned name=CAvi::SetFrame subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_SetFrame(CAvi* self, u16 h, float flFrame)
{
    if (h == AVI_INVALID_HANDLE)
        return;

    CAVIMaterial* pMat = self->m_pAVIMaterials[h].m_pMaterial;
    if (!pMat->m_pAVIStream)
        return;

    int nFrame = (int)(flFrame + 0.5f);
    if (pMat->m_nCurrentFrame != nFrame)
    {
        pMat->m_nCurrentFrame = nFrame;
        pMat->m_pTexture->Download(NULL, 0, 0);
    }
}

// @decomp va=0x1402ac4e0 symbol=CAvi_SetTime status=cleaned name=CAvi::SetTime subsys=engine_core
extern "C" DECOMP_NOINLINE void CAvi_SetTime(CAvi* self, u16 h, float flTime)
{
    if (h == AVI_INVALID_HANDLE)
        return;

    CAVIMaterial* pMat = self->m_pAVIMaterials[h].m_pMaterial;
    if (!pMat->m_pAVIStream)
        return;

    int nFrame = (int)((float)pMat->m_nFrameRate * flTime + 0.5f);
    if (pMat->m_nCurrentFrame != nFrame)
    {
        pMat->m_nCurrentFrame = nFrame;
        pMat->m_pTexture->Download(NULL, 0, 0);
    }
}

// ============================================================================
// MaterialSystem init, Engine lifecycle, Host commands, MDLCache & MixerControls
// ============================================================================

// @decomp va=0x14024b390 symbol=InitMaterialSystem status=cleaned name=InitMaterialSystem subsys=engine_core
extern "C" DECOMP_NOINLINE void InitMaterialSystem()
{
    g_pMaterialSystem->AddReleaseFunc((void*)&MatSystem_ReleaseFunc);
    g_pMaterialSystem->AddRestoreFunc((void*)&MatSystem_RestoreFunc);

    bool bForced = g_pStudioRender->IsForcedMaterialOverride();
    g_pMatForceOverrideCvar->SetValue(bForced);

    UpdateMaterialSystemConfig();

    if (g_pClientMaterialInit)
    {
        g_pClientMaterialInit->InitMaterials(g_pMaterialSystem, g_pStudioRender);
    }

    InitMaterialSystem_Finish();
}

// @decomp va=0x140343150 symbol=CEngineAPI_Shutdown status=cleaned name=CEngineAPI::Shutdown subsys=engine_core
extern "C" DECOMP_NOINLINE void CEngineAPI_Shutdown(void* /*self*/)
{
    g_pPakFileSystem->UnmountVPK(NULL);
    JT_HelpWithAnything(true);

    if (g_pEngineAPISubObj)
    {
        SizedDelete_Engine(g_pEngineAPISubObj, 0x28);
        g_pEngineAPISubObj = NULL;
    }

    if (g_pCVarEngine && g_bConVarRegisteredEngine)
    {
        g_pCVarEngine->UnregisterConCommands(s_nDLLIdentifierEngine);
        s_nDLLIdentifierEngine = -1;
        g_bConVarRegisteredEngine = false;
    }
}

// @decomp va=0x1403451d0 symbol=CModAppSystemGroup_Destroy status=cleaned name=CModAppSystemGroup::Destroy subsys=engine_core
extern "C" DECOMP_NOINLINE void CModAppSystemGroup_Destroy(CModAppSystemGroup* self)
{
    if (g_pServerModule)
    {
        g_pfnServerShutdown();
        if (g_pServerModule)
        {
            FreeLibrary(g_pServerModule);
        }
        g_pServerModule = NULL;
        g_pServerGameDLL = NULL;
        g_pServerGameEnts = NULL;
        g_pServerGameClients = NULL;
    }

    if (!self->m_bServerOnly)
    {
        IClientDLL* pClient = g_pClientDLL;
        void* pModule = g_pClientModule;
        if (pClient)
        {
            pClient->Shutdown();
        }
        g_pClientDLL = NULL;
        g_pClientModule = NULL;
        g_pClientExtra = NULL;
        if (pModule)
        {
            FreeLibrary(pModule);
        }
    }
}

// @decomp va=0x14023cc00 symbol=Host_ChangeLevel_f status=cleaned name=_Host_ChangeLevel_f subsys=engine_core
extern "C" DECOMP_NOINLINE void Host_ChangeLevel_f(const CCommandArgs* args)
{
    if (args->m_nArgc < 2)
        return;
    if (g_nOriginDisabledSys != 0)
        return;
    if (!g_bOriginInitSys)
        return;
    if (!g_pOriginSDKSys)
        return;
    if (!g_bOriginLoggedInSys)
        return;
    if (g_nGameModeSys == 1 && (!g_bMapChangeFlag1 || !g_bMapChangeFlag2))
        return;
    if (g_nServerStateSys < 2)
        return;

    SetLaunchOptions();

    const char* pSpot = "";
    const char* pMap = "";
    int argc = args->m_nArgc;
    if (argc > 1)
    {
        pMap = args->m_ppArgv[0];
    }
    if (argc > 2)
    {
        pSpot = args->m_ppArgv[1];
    }
    HostState_ChangeLevelMP(pMap, pSpot);
}

// @decomp va=0x1408e9eb0 symbol=Weapon_Reparse_f status=cleaned name=_Weapon_Reparse_f subsys=engine_core
extern "C" DECOMP_NOINLINE void Weapon_Reparse_f()
{
    if (!g_pEngineClientReparse->IsInGame())
        return;

    if (g_pEngineClientReparse->IsListenServer())
    {
        EnterCriticalSection(g_WeaponParseMutex);
        WeaponParse_LoadServerData(true);
        LeaveCriticalSection(g_WeaponParseMutex);
        WeaponParse_LoadClientData(false, true);
    }
    else
    {
        g_pEngineClientReparse->ServerCmd("weapon_reparse", true);
        WeaponParse_LoadClientData(true, true);
    }
}

// @decomp va=0x1401e6530 symbol=CMDLCache_GetVCollide status=cleaned name=CMDLCache::GetVCollide subsys=engine_core
extern "C" DECOMP_NOINLINE void* CMDLCache_GetVCollide(void* /*self*/, u16 handle)
{
    EnterCriticalSection(g_MDLCacheMutex);
    CMDLCacheEntry* pEntry = g_pMDLDictSlots[handle].m_pEntry;
    LeaveCriticalSection(g_MDLCacheMutex);

    CMDLVCollideNode* pNode = pEntry->m_pStudioData->m_pInner->m_pVCollide;
    return pNode ? pNode->m_vcollide : NULL;
}

// @decomp va=0x1402a3d50 symbol=CMixerControls_GetValue_Float status=cleaned name=CMixerControls::GetValue_Float subsys=engine_core
extern "C" DECOMP_NOINLINE bool CMixerControls_GetValue_Float(const CMixerControls* self, int control, float* pValue)
{
    if (control < 0 || control > 2 || !self->m_Controls[control].m_bValid)
        return false;

    switch (control)
    {
    case 0:
        *pValue = (float)(g_pMixerCvar0->m_nValue != 0);
        return true;
    case 1:
        *pValue = g_pMixerCvar1->m_flValue;
        return true;
    case 2:
        *pValue = (float)(g_pMixerCvar2->m_nValue != 0);
        return true;
    default:
        return false;
    }
}

// @decomp va=0x1402a4030 symbol=CMixerControls_SetControlOption_Bool status=cleaned name=CMixerControls::SetControlOption_Bool subsys=engine_core
extern "C" DECOMP_NOINLINE bool CMixerControls_SetControlOption_Bool(CMixerControls* self, u32 dwControlID, u32 cMultipleItems, bool bValue)
{
    u32 details;
    MIXERCONTROLDETAILS_t mcd;
    mcd.paDetails = &details;
    mcd.dwControlID = dwControlID;
    mcd.cMultipleItems = cMultipleItems;
    details = bValue ? 1 : 0;
    mcd.cbStruct = sizeof(MIXERCONTROLDETAILS_t);
    mcd.cChannels = 1;
    mcd.cbDetails = sizeof(u32);
    return mixerSetControlDetails(self->m_hMixer, &mcd, 0) == 0;
}
