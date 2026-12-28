#include "tier0/platform.h"

namespace vgui
{

typedef u32 HScheme;
typedef u32 HFont;
typedef u32 HContext;
typedef s32 HInputContext;
typedef u64 VPANEL;

struct ConVarSys
{
    u8 m_pad[0x6C];
    int m_nValue;
};

struct RenderGroupInfo
{
    u8 m_data[0x30];
    int m_nFlags;                      // 0x30
    u8 m_pad34[0x7C];                  // 0x34..0xAF
};                                     // sizeof == 0xB0

class IClientPanelSys
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void OnMessage(void* params, VPANEL fromPanel) = 0;                // 0xA0
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual const char* GetName() = 0;                                         // 0xC0
    virtual const char* GetClassName() = 0;                                    // 0xC8
    virtual const char* GetModuleName() = 0;                                   // 0xD0
};

class ISurfaceVGui
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void* GetInterface(const char* name) = 0;                          // 0x18
    virtual void pad_04() = 0;
    virtual void Shutdown() = 0;                                               // 0x28
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void GetScreenSize(int& wide, int& tall) = 0;                      // 0xA8
    virtual void GetHudBounds(int& wide, int& tall) = 0;                       // 0xB0
    virtual void GetProportionalBase(int& wide, int& tall) = 0;                // 0xB8
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual int GetTextureId(const char* filename) = 0;                        // 0xD0
    virtual void pad_27() = 0;
    virtual void SetLanguage(const char* lang) = 0;                            // 0xE0
    virtual const char* GetLanguage() = 0;                                     // 0xE8
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual void pad_92() = 0;
    virtual void pad_93() = 0;
    virtual void pad_94() = 0;
    virtual void pad_95() = 0;
    virtual void pad_96() = 0;
    virtual void pad_97() = 0;
    virtual void pad_98() = 0;
    virtual void pad_99() = 0;
    virtual void pad_100() = 0;
    virtual void pad_101() = 0;
    virtual void pad_102() = 0;
    virtual void pad_103() = 0;
    virtual void pad_104() = 0;
    virtual void pad_105() = 0;
    virtual void pad_106() = 0;
    virtual void pad_107() = 0;
    virtual void pad_108() = 0;
    virtual void pad_109() = 0;
    virtual void pad_110() = 0;
    virtual void pad_111() = 0;
    virtual void pad_112() = 0;
    virtual void pad_113() = 0;
    virtual void pad_114() = 0;
    virtual void pad_115() = 0;
    virtual void pad_116() = 0;
    virtual void pad_117() = 0;
    virtual void pad_118() = 0;
    virtual void pad_119() = 0;
    virtual void pad_120() = 0;
    virtual void pad_121() = 0;
    virtual void pad_122() = 0;
    virtual void pad_123() = 0;
    virtual void pad_124() = 0;
    virtual void pad_125() = 0;
    virtual void pad_126() = 0;
    virtual void pad_127() = 0;
    virtual void pad_128() = 0;
    virtual void pad_129() = 0;
    virtual void pad_130() = 0;
    virtual void pad_131() = 0;
    virtual void pad_132() = 0;
    virtual void pad_133() = 0;
    virtual void pad_134() = 0;
    virtual void pad_135() = 0;
    virtual void pad_136() = 0;
    virtual void pad_137() = 0;
    virtual void pad_138() = 0;
    virtual void pad_139() = 0;
    virtual void pad_140() = 0;
    virtual void pad_141() = 0;
    virtual void pad_142() = 0;
    virtual void pad_143() = 0;
    virtual void pad_144() = 0;
    virtual void pad_145() = 0;
    virtual void pad_146() = 0;
    virtual void pad_147() = 0;
    virtual void pad_148() = 0;
    virtual void pad_149() = 0;
    virtual void pad_150() = 0;
    virtual void pad_151() = 0;
    virtual void pad_152() = 0;
    virtual void pad_153() = 0;
    virtual void pad_154() = 0;
    virtual void pad_155() = 0;
    virtual void pad_156() = 0;
    virtual void pad_157() = 0;
    virtual void pad_158() = 0;
    virtual void pad_159() = 0;
    virtual void pad_160() = 0;
    virtual void pad_161() = 0;
    virtual void pad_162() = 0;
    virtual void pad_163() = 0;
    virtual void pad_164() = 0;
    virtual void pad_165() = 0;
    virtual void pad_166() = 0;
    virtual void pad_167() = 0;
    virtual void pad_168() = 0;
    virtual void ApplyScreenOffset(int& x, int& y) = 0;                        // 0x548
    virtual void pad_170() = 0;
    virtual void GetViewportOffset(int viewport, int& x, int& y) = 0;          // 0x558
};

class IPanelSys
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void GetSize(VPANEL panel, int& wide, int& tall) = 0;              // 0x60
};

class VPanel
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual bool IsUseViewportOffset() = 0;                                    // 0x30
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void Solve() = 0;                                                  // 0x120
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual bool HasParent(VPanel* potentialParent) = 0;                       // 0x180

    VPanel** m_Children;               // 0x08
    u8 m_pad10[0x18];                  // 0x10..0x27
    VPanel* m_pParent;                 // 0x28
    void* m_pField30;                  // 0x30
    void* m_pField38;                  // 0x38
    IClientPanelSys* m_pClient;        // 0x40
    u64 m_pad48;                       // 0x48 (wait: pos is at 0x4C)
};

struct VPanelLayout
{
    VPanel* vptr_base;                 // 0x00 (reinterpreted via VPanel*)
    VPanel** m_Children;               // 0x08
    u8 m_pad10[0x18];                  // 0x10..0x27
    VPanel* m_pParent;                 // 0x28
    void* m_pField30;                  // 0x30
    void* m_pField38;                  // 0x38
    IClientPanelSys* m_pClient;        // 0x40
    u32 m_pad48;                       // 0x48
    s16 m_nPosX;                       // 0x4C
    s16 m_nPosY;                       // 0x4E
    s16 m_nSizeW;                      // 0x50
    s16 m_nSizeH;                      // 0x52
    float m_flAlphaScale;              // 0x54
    s16 m_nMinW;                       // 0x58
    s16 m_nMinH;                       // 0x5A
    u8 m_pad5C[0x08];                  // 0x5C..0x63
    s16 m_nClipRect[4];                // 0x64..0x6B
    s16 m_nAbsX;                       // 0x6C
    s16 m_nAbsY;                       // 0x6E
    float m_flScaleX;                  // 0x70
    float m_flScaleY;                  // 0x74
    float m_flRotation;                // 0x78
    s16 m_nInset[4];                   // 0x7C..0x83
    u8 m_nRenderGroup;                 // 0x84
    u8 m_pad85[3];                     // 0x85..0x87
    int m_nPinFlags;                   // 0x88
    s16 m_nZPos;                       // 0x8C
    u8 m_nFlags;                       // 0x8E
    u8 m_pad8F;                        // 0x8F
    int m_nViewportId;                 // 0x90
    u8 m_pad94[0x3A];                  // 0x94..0xCD
    bool m_bVisibleFlag;               // 0xCE
};

class IImageSys
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual int GetID() = 0;                                                   // 0x50
};

#pragma pack(push, 2)
struct FontAliasEntry
{
    u16 m_nFontHandle;                 // 0x00
    u16 m_nSymbol;                     // 0x02
    u16 m_pad04;                       // 0x04
};                                     // sizeof == 6
#pragma pack(pop)

class CSchemeSys
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual const char* GetName() = 0;                                         // 0x30
    virtual const char* GetFileName() = 0;                                     // 0x38

    u8 m_pad08[0x08];                  // 0x08
    const char* m_pFileName;           // 0x10
    u8 m_pad18[0x10];                  // 0x18
    u64 m_nFileNameLen;                // 0x28
    const char* m_pName;               // 0x30
    u8 m_pad38[0x10];                  // 0x38
    u64 m_nNameLen;                    // 0x48
    u8 m_pad50[0x58];                  // 0x50..0xA7
    FontAliasEntry* m_pFontAliases;    // 0xA8
    u8 m_padB0[0x10];                  // 0xB0..0xBF
    int m_nFontAliasCount;             // 0xC0
    u32 m_padC4;                       // 0xC4
    VPANEL m_SizingPanel;              // 0xC8
};

class CSchemeManagerSys
{
public:
    virtual void pad_00() = 0;
    virtual HScheme LoadSchemeFromFile(const char* fileName, const char* tag) = 0; // 0x08
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual IImageSys* GetImage(const char* imageName, bool hardwareFiltered) = 0; // 0x38
    virtual void pad_08() = 0;
    virtual CSchemeSys* GetIScheme(HScheme scheme) = 0;                        // 0x48
    virtual void Shutdown(bool full) = 0;                                      // 0x50
    virtual void pad_11() = 0;
    virtual int GetProportionalNormalizedValue(int scaledValue) = 0;           // 0x60
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual ISurfaceVGui* GetSurface() = 0;                                    // 0x90

    CSchemeSys** m_Schemes;            // 0x08
    u8 m_pad10[0x10];                  // 0x10
    int m_SchemeCount;                 // 0x20
};

struct PanelListEntry
{
    u32 m_nSerialAndFlags;             // 0x00
    u32 m_pad04;                       // 0x04
    VPanel* m_pPanel;                  // 0x08
};

struct ContextEntry
{
    HInputContext m_hInputContext;     // 0x00
    u16 m_Prev;                        // 0x04
    u16 m_Next;                        // 0x06
};                                     // sizeof == 8

struct ContextLinkedList
{
    ContextEntry* m_pMemory;           // 0x00
    u8 m_pad08[0x10];                  // 0x08..0x17
    u16 m_Head;                        // 0x18
    u16 m_Tail;                        // 0x1A
    u16 m_FirstFree;                   // 0x1C
    u16 m_ElementCount;                // 0x1E
};

struct PreThinkEntry
{
    VPanel* m_pPanel;                  // 0x00
    u16 m_Prev;                        // 0x08
    u16 m_Next;                        // 0x0A
    u32 m_pad0C;                       // 0x0C
};                                     // sizeof == 16

struct PreThinkList
{
    PreThinkEntry* m_pMemory;          // 0x00
    u8 m_pad08[0x10];                  // 0x08..0x17
    u16 m_Head;                        // 0x18
    u16 m_Tail;                        // 0x1A
    u16 m_FirstFree;                   // 0x1C
    u16 m_ElementCount;                // 0x1E
};

class IInputVGui
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void GetCursorPos(int& x, int& y) = 0;                             // 0x40
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual HInputContext CreateInputContext() = 0;                            // 0x2D0
    virtual void DestroyInputContext(HInputContext ctx) = 0;                   // 0x2D8
    virtual void AssociatePanelWithInputContext(HInputContext ctx, VPANEL pRoot) = 0; // 0x2E0
    virtual void pad_93() = 0;
    virtual void pad_94() = 0;
    virtual void pad_95() = 0;
    virtual void pad_96() = 0;
    virtual void pad_97() = 0;
    virtual void pad_98() = 0;
    virtual void pad_99() = 0;
    virtual void ResetInputContext(HInputContext ctx) = 0;                     // 0x320
};

class ISystemVGui
{
public:
    virtual void pad_00() = 0;
    virtual void Shutdown() = 0;                                               // 0x08
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual double GetCurrentTime() = 0;                                       // 0x28
    virtual int GetTimeMillis() = 0;                                           // 0x30
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual bool GetRegistryString(const char* key, char* value, int valueLen) = 0; // 0x68
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void SaveUserConfigFile() = 0;                                     // 0x90
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual const char* GetFullCommandLine() = 0;                              // 0xB8
};

class ILocalizationSys
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void RemoveAll(int handle) = 0;                                    // 0x58
};

class IBaseFileSystemVGui
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void* Open(const char* pFileName, const char* pOptions, const char* pathID, int unk) = 0; // 0x10
    virtual void Close(void* file) = 0;                                        // 0x18
};

struct CSystemLayout
{
    ISystemVGui* vptr_base;            // 0x00
    bool m_bWatchForComputerUse;       // 0x08
    u8 m_pad09[0x17];                  // 0x09..0x1F
    double m_flTimeSinceLastUse;       // 0x20
    int m_nLastMouseX;                 // 0x28
    int m_nLastMouseY;                 // 0x2C
    double m_flFrameTime;              // 0x30
    void* m_pUserConfigData;           // 0x38
    char m_szUserConfigFile[0x104];    // 0x40..0x143
    char m_szUserConfigPathID[0x104];  // 0x144..0x247
};

class CVGuiSys
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void DestroyContext(HContext context) = 0;                         // 0xD8
    virtual void pad_28() = 0;
    virtual void ActivateContext(HContext context) = 0;                        // 0xE8

    u8 m_pad08[0x08];                  // 0x08
    PanelListEntry* m_pPanelList;      // 0x10
    u8 m_pad18[0x10];                  // 0x18..0x27
    u32 m_nPanelListCount;             // 0x28
    u8 m_pad2C[0x30];                  // 0x2C..0x5B
    u8 m_nFlags;                       // 0x5C
    u8 m_pad5D[0x2B];                  // 0x5D..0x87
    ContextLinkedList m_Contexts;      // 0x88..0xA7
    u8 m_padA8[0x10];                  // 0xA8..0xB7
    HContext m_hContext;               // 0xB8
    ContextEntry m_DefaultContext;     // 0xBC
    u8 m_padC4[0x84];                  // 0xC4..0x147
    PreThinkList m_PreThinkList;       // 0x148
};

} // namespace vgui

extern "C"
{
extern vgui::ISurfaceVGui* g_pSurfaceVGui;
extern vgui::IPanelSys* g_pIPanel;
extern vgui::ConVarSys* g_pConVarHudBounds;
extern vgui::RenderGroupInfo g_RenderGroups[];
extern void* g_pCSystemVftable;
extern u8 g_InputVGui[];
extern u8 g_SystemVGui[];
extern u8 g_SchemeManagerVGui[];
extern vgui::ILocalizationSys* g_pLocalize;
extern bool g_bLocalizeInitialized;
extern int g_nLocalizeHandle;
extern u8* g_pFileSystemVGui;
extern void* g_pFullFileSystem;
extern void* g_pEngineClientVGui;
extern void* g_pMaterialSystemVGui;
extern u8 g_VGuiInterfaceDefault[];
extern int g_nVGuiConnectCount;
extern void* g_pVGuiSingleton;
extern void* g_pSurfaceSingleton;
extern void* g_pPanelSingleton;
extern void* g_pInputSingleton;
extern void* g_pSurfaceObj;
extern void* g_pPanelObj;
extern void* g_pInputObj;
extern const char g_szEmptySchemeStr[];
extern char g_szDesktopPath[0x104];
extern const char* g_pszLastSchemeMaterial;
extern const size_t g_nMaterialPrefixLen;

extern void CSchemeManager_Destructor(vgui::CSchemeManagerSys* self);
extern void CScheme_Destructor(vgui::CSchemeSys* self);
extern void CVGui_Destructor(vgui::CVGuiSys* self);
extern void CVGui_ClearMessageQueues(vgui::CVGuiSys* self);
extern void operator_delete_sized(void* p, size_t sz);
extern void PreThinkList_Unlink(vgui::PreThinkList* list, u16 elem);
extern u16 PreThinkList_Alloc(vgui::PreThinkList* list);
extern void ContextList_Unlink(vgui::ContextLinkedList* list, u16 elem);
extern u16 ContextList_Alloc(vgui::ContextLinkedList* list);
extern float roundf(float x);
extern int V_snprintf(char* dest, int destLen, const char* fmt, ...);
extern int __cdecl _strnicmp(const char* a, const char* b, size_t n);
extern char* __cdecl strstr(const char* str, const char* substr);
extern char* __cdecl strncpy(char* dst, const char* src, size_t count);
extern size_t __cdecl strlen(const char* s);
#pragma intrinsic(strlen)
extern void ParseCommandLineToken(const char* src, char* dst, int dstSize);
extern void KeyValues_SaveToFile(void* kv, vgui::IBaseFileSystemVGui* fs, void* f, int indent, int unk);
extern void* __cdecl memmove(void* dst, const void* src, size_t n);

__declspec(dllimport) void* __stdcall GetDesktopWindow();
__declspec(dllimport) int __stdcall OpenClipboard(void* hwnd);
__declspec(dllimport) int __stdcall CloseClipboard();
__declspec(dllimport) void* __stdcall GetClipboardData(u32 format);
__declspec(dllimport) size_t __stdcall GlobalSize(void* hMem);
__declspec(dllimport) void* __stdcall GlobalLock(void* hMem);
__declspec(dllimport) int __stdcall GlobalUnlock(void* hMem);
__declspec(dllimport) int __stdcall GetDiskFreeSpaceExA(const char* dir, u64* freeAvail, u64* totalBytes, u64* totalFree);
__declspec(dllimport) int __stdcall SHGetSpecialFolderPathA(void* hwnd, char* path, int csidl, int fCreate);
}

// ============================================================================
// vgui::VPanel accessors and layout methods
// ============================================================================

// @decomp va=0x140512fd0 symbol=VPanel_SetField38 status=cleaned name=vgui::VPanel::vfunc_5 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetField38(vgui::VPanelLayout* self, void* val)
{
    self->m_pField38 = val;
}

// @decomp va=0x14052c070 symbol=VPanel_SetField30 status=cleaned name=vgui::VPanel::vfunc_3 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetField30(vgui::VPanelLayout* self, void* val)
{
    self->m_pField30 = val;
}

// @decomp va=0x14052aaf0 symbol=VPanel_SetRotation status=cleaned name=vgui::VPanel::vfunc_15 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetRotation(vgui::VPanelLayout* self, float angle)
{
    self->m_flRotation = angle;
}

// @decomp va=0x14052ab00 symbol=VPanel_GetRotation status=cleaned name=vgui::VPanel::vfunc_16 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetRotation(vgui::VPanelLayout* self, float& angle)
{
    angle = self->m_flRotation;
}

// @decomp va=0x14052ab90 symbol=VPanel_SetAlphaScale status=cleaned name=vgui::VPanel::vfunc_19 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetAlphaScale(vgui::VPanelLayout* self, float alpha)
{
    self->m_flAlphaScale = alpha;
}

// @decomp va=0x14052aba0 symbol=VPanel_GetAlphaScale status=cleaned name=vgui::VPanel::vfunc_20 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE float VPanel_GetAlphaScale(vgui::VPanelLayout* self)
{
    return self->m_flAlphaScale;
}

// @decomp va=0x14052c110 symbol=VPanel_SetVisibleFlag status=cleaned name=vgui::VPanel::vfunc_10 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetVisibleFlag(vgui::VPanelLayout* self, bool val)
{
    self->m_bVisibleFlag = val;
}

// @decomp va=0x14052c100 symbol=VPanel_GetVisibleFlag status=cleaned name=vgui::VPanel::vfunc_9 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_GetVisibleFlag(vgui::VPanelLayout* self)
{
    return self->m_bVisibleFlag;
}

// @decomp va=0x14052c1c0 symbol=VPanel_SetPinFlags status=cleaned name=vgui::VPanel::vfunc_59 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetPinFlags(vgui::VPanelLayout* self, int flags)
{
    self->m_nPinFlags = flags;
}

// @decomp va=0x14052c1d0 symbol=VPanel_AddPinFlags status=cleaned name=vgui::VPanel::vfunc_58 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_AddPinFlags(vgui::VPanelLayout* self, int delta)
{
    self->m_nPinFlags += delta;
}

// @decomp va=0x14052c1f0 symbol=VPanel_SetViewportId status=cleaned name=vgui::VPanel::vfunc_62 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetViewportId(vgui::VPanelLayout* self, int viewport)
{
    self->m_nViewportId = viewport;
}

// @decomp va=0x14052c200 symbol=VPanel_GetViewportId status=cleaned name=vgui::VPanel::vfunc_63 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VPanel_GetViewportId(vgui::VPanelLayout* self)
{
    return self->m_nViewportId;
}

// @decomp va=0x14052bae0 symbol=VPanel_GetZPos status=cleaned name=vgui::VPanel::vfunc_24 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int VPanel_GetZPos(vgui::VPanelLayout* self)
{
    return self->m_nZPos;
}

// @decomp va=0x14052aad0 symbol=VPanel_SetScale status=cleaned name=vgui::VPanel::vfunc_13 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SetScale(vgui::VPanelLayout* self, float sx, float sy)
{
    self->m_flScaleX = sx;
    self->m_flScaleY = sy;
}

// @decomp va=0x14052b090 symbol=VPanel_HasRenderGroup status=cleaned name=vgui::VPanel::vfunc_33 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_HasRenderGroup(vgui::VPanelLayout* self)
{
    return self->m_nRenderGroup != 12;
}

// @decomp va=0x14052aae0 symbol=VPanel_GetScale status=cleaned name=vgui::VPanel::vfunc_14 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetScale(vgui::VPanelLayout* self, float& sx, float& sy)
{
    sx = self->m_flScaleX;
    sy = self->m_flScaleY;
}

// @decomp va=0x14052ade0 symbol=VPanel_IsPopup status=cleaned name=vgui::VPanel::vfunc_41 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_IsPopup(vgui::VPanelLayout* self)
{
    return (self->m_nFlags >> 1) & 1;
}

// @decomp va=0x14052b690 symbol=VPanel_GetChild status=cleaned name=vgui::VPanel::vfunc_43 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::VPanel* VPanel_GetChild(vgui::VPanelLayout* self, int index)
{
    return self->m_Children[index];
}

// @decomp va=0x14052c080 symbol=VPanel_IsUseViewportOffset status=cleaned name=vgui::VPanel::vfunc_6 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_IsUseViewportOffset(vgui::VPanelLayout* self)
{
    return (self->m_nFlags >> 2) & 1;
}

// @decomp va=0x14052c0b0 symbol=VPanel_IsFlagBit5 status=cleaned name=vgui::VPanel::vfunc_60 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_IsFlagBit5(vgui::VPanelLayout* self)
{
    return (self->m_nFlags >> 5) & 1;
}

// @decomp va=0x14052c1a0 symbol=VPanel_IsFlagBit4 status=cleaned name=vgui::VPanel::vfunc_55 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_IsFlagBit4(vgui::VPanelLayout* self)
{
    return (self->m_nFlags >> 4) & 1;
}

// @decomp va=0x14052c1b0 symbol=VPanel_IsFlagBit3 status=cleaned name=vgui::VPanel::vfunc_56 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_IsFlagBit3(vgui::VPanelLayout* self)
{
    return (self->m_nFlags >> 3) & 1;
}

// @decomp va=0x14052aac0 symbol=VPanel_GetPos status=cleaned name=vgui::VPanel::vfunc_12 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetPos(vgui::VPanelLayout* self, int& x, int& y)
{
    x = self->m_nPosX;
    y = self->m_nPosY;
}

// @decomp va=0x14052ab80 symbol=VPanel_GetSize status=cleaned name=vgui::VPanel::vfunc_18 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetSize(vgui::VPanelLayout* self, int& wide, int& tall)
{
    wide = self->m_nSizeW;
    tall = self->m_nSizeH;
}

// @decomp va=0x14052abf0 symbol=VPanel_GetMinimumSize status=cleaned name=vgui::VPanel::vfunc_22 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetMinimumSize(vgui::VPanelLayout* self, int& wide, int& tall)
{
    wide = self->m_nMinW;
    tall = self->m_nMinH;
}

// @decomp va=0x14052ae70 symbol=VPanel_GetAbsPosRaw status=cleaned name=vgui::VPanel::vfunc_65 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_GetAbsPosRaw(vgui::VPanelLayout* self, int& x, int& y)
{
    x = self->m_nAbsX;
    y = self->m_nAbsY;
}

// @decomp va=0x14052c120 symbol=VPanel_GetName status=cleaned name=vgui::VPanel::vfunc_49 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* VPanel_GetName(vgui::VPanelLayout* self)
{
    return self->m_pClient->GetName();
}

// @decomp va=0x14052c130 symbol=VPanel_GetClassName status=cleaned name=vgui::VPanel::vfunc_50 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* VPanel_GetClassName(vgui::VPanelLayout* self)
{
    return self->m_pClient->GetClassName();
}

// @decomp va=0x14052c140 symbol=VPanel_GetModuleName status=cleaned name=vgui::VPanel::vfunc_51 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* VPanel_GetModuleName(vgui::VPanelLayout* self)
{
    return self->m_pClient->GetModuleName();
}

// @decomp va=0x14052c150 symbol=VPanel_SendMessage status=cleaned name=vgui::VPanel::vfunc_52 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void VPanel_SendMessage(vgui::VPanelLayout* self, void* params, vgui::VPANEL fromPanel)
{
    self->m_pClient->OnMessage(params, fromPanel);
}

// @decomp va=0x14052c050 symbol=VPanel_HasParent status=cleaned name=vgui::VPanel::vfunc_48 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool VPanel_HasParent(vgui::VPanelLayout* self, vgui::VPanel* potentialParent)
{
    if (reinterpret_cast<vgui::VPanel*>(self) == potentialParent)
        return true;

    if (self->m_pParent)
        return self->m_pParent->HasParent(potentialParent);

    return false;
}

// ============================================================================
// CScheme / CSchemeManager
// ============================================================================

// ============================================================================
// CVGui
// ============================================================================

// @decomp va=0x140527860 symbol=CVGui_Start status=cleaned name=CVGui::Start subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_Start(vgui::CVGuiSys* self)
{
    self->m_nFlags |= 1;
}

// @decomp va=0x140527870 symbol=CVGui_Stop status=cleaned name=CVGui::Stop subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_Stop(vgui::CVGuiSys* self)
{
    self->m_nFlags &= ~1;
}

// @decomp va=0x140528450 symbol=CVGui_RemovePanelFromPreThinkList status=cleaned name=CVGui::RemovePanelFromPreThinkList subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_RemovePanelFromPreThinkList(vgui::CVGuiSys* self, vgui::VPanel* unused, u16 elem)
{
    (void)unused;
    vgui::PreThinkList* list = &self->m_PreThinkList;
    PreThinkList_Unlink(list, elem);
    list->m_pMemory[elem].m_Next = list->m_FirstFree;
    list->m_FirstFree = elem;
}

// ============================================================================
// CSystem
// ============================================================================

// @decomp va=0x140511b60 symbol=CSystem_VectorDeletingDestructor status=cleaned name=CSystem::`vector deleting destructor' subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::CSystemLayout* CSystem_VectorDeletingDestructor(vgui::CSystemLayout* self, u32 flags)
{
    self->vptr_base = reinterpret_cast<vgui::ISystemVGui*>(&g_pCSystemVftable);
    if (flags & 1)
        operator_delete_sized(self, 0x248);
    return self;
}

// ============================================================================
// Additional CSystem and CVGui methods
// ============================================================================

namespace vgui
{

struct IKeyValuesSystemSys
{
    virtual void pad_00() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0;                          // 0x08
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual int GetSymbolForStringCaseSensitive(int& caseInsensitive, const char* name, bool bCreate) = 0; // 0x50
};

struct KeyValuesSys
{
    u32 m_iKeyName;         // 0x00
    u32 _pad04;
    const char* m_sValue;   // 0x08
    const wchar_t* m_wsValue; // 0x10
    void* m_pValue;         // 0x18
    u64 _pad20;             // 0x20
    u32 m_iDataType;        // 0x28
    u32 _pad2c;
    KeyValuesSys* m_pPeer;  // 0x30
    KeyValuesSys* m_pSub;   // 0x38
    KeyValuesSys* m_pChain; // 0x40
    u64 _pad48;
};                          // sizeof == 0x50

struct IInputCtxSys
{
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void pad_24() = 0;
    virtual void pad_25() = 0;
    virtual void pad_26() = 0;
    virtual void pad_27() = 0;
    virtual void pad_28() = 0;
    virtual void pad_29() = 0;
    virtual void pad_30() = 0;
    virtual void pad_31() = 0;
    virtual void pad_32() = 0;
    virtual void pad_33() = 0;
    virtual void pad_34() = 0;
    virtual void pad_35() = 0;
    virtual void pad_36() = 0;
    virtual void pad_37() = 0;
    virtual void pad_38() = 0;
    virtual void pad_39() = 0;
    virtual void pad_40() = 0;
    virtual void pad_41() = 0;
    virtual void pad_42() = 0;
    virtual void pad_43() = 0;
    virtual void pad_44() = 0;
    virtual void pad_45() = 0;
    virtual void pad_46() = 0;
    virtual void pad_47() = 0;
    virtual void pad_48() = 0;
    virtual void pad_49() = 0;
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void pad_54() = 0;
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void pad_67() = 0;
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void pad_72() = 0;
    virtual void pad_73() = 0;
    virtual void UpdateButtonState() = 0;                                      // 0x250 (slot 74)
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void pad_81() = 0;
    virtual void pad_82() = 0;
    virtual void pad_83() = 0;
    virtual void pad_84() = 0;
    virtual void pad_85() = 0;
    virtual void pad_86() = 0;
    virtual void pad_87() = 0;
    virtual void pad_88() = 0;
    virtual void pad_89() = 0;
    virtual void pad_90() = 0;
    virtual void pad_91() = 0;
    virtual void pad_92() = 0;
    virtual void ActivateInputContext(int ctx) = 0;                            // 0x2E8 (slot 93)
};

struct TickSignalEntry
{
    void* panel;
};

struct CVGuiExtra
{
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void PostMessage(void* target, KeyValuesSys* params, void* from, float delaySeconds) = 0; // 0xB8 (slot 23)

    u8 m_pad08[0x58];
    int m_InDispatcher;                // 0x60
    int m_pad64;
    TickSignalEntry** m_pTickSignals;  // 0x68
    u8 m_pad70[0x10];
    int m_nTickSignalCount;            // 0x80
    int m_pad84;
    ContextEntry* m_pContexts;         // 0x88
    u8 m_pad90[0x28];
    HContext m_hContext;               // 0xB8
    ContextEntry m_DefaultContext;     // 0xBC
};

} // namespace vgui

extern "C"
{
extern u8 g_KeyValuesSystemSysBuf[64];
extern int g_nDPrintf2Count;
extern void CVGui_DispatchMessages(vgui::CVGuiExtra* self);
extern bool CSystem_SplitRegistryKey(const char* key, char* subKey, char* valueName);
extern void KeyValues_LoadFromFileSys(void* kv, void* fs, const char* path, const char* pathID, void* pfnEval);
extern int __cdecl strncmp(const char* a, const char* b, size_t n);
extern void* __cdecl memset(void* dst, int val, size_t n);
#pragma intrinsic(memset)
extern int V_snprintf_sys(char* dst, int maxLen, const char* fmt, ...);
extern int V_vsnprintf_sys(char* dst, size_t maxLen, const char* fmt, char* args);

__declspec(dllimport) int __stdcall EmptyClipboard();
__declspec(dllimport) void* __stdcall GlobalAlloc(u32 uFlags, size_t dwBytes);
__declspec(dllimport) void* __stdcall SetClipboardData(u32 uFormat, void* hMem);
__declspec(dllimport) int __stdcall RegOpenKeyExA(void* hKey, const char* lpSubKey, u32 ulOptions, u32 samDesired, void** phkResult);
__declspec(dllimport) int __stdcall RegQueryValueExA(void* hKey, const char* lpValueName, u32* lpReserved, u32* lpType, u8* lpData, u32* lpcbData);
__declspec(dllimport) int __stdcall RegCreateKeyExA(void* hKey, const char* lpSubKey, u32 Reserved, char* lpClass, u32 dwOptions, u32 samDesired, void* lpSecurityAttributes, void** phkResult, u32* lpdwDisposition);
__declspec(dllimport) int __stdcall RegSetValueExA(void* hKey, const char* lpValueName, u32 Reserved, u32 dwType, const u8* lpData, u32 cbData);
__declspec(dllimport) int __stdcall RegCloseKey(void* hKey);
}

static __forceinline vgui::IKeyValuesSystemSys* KVSystemSys()
{
    return reinterpret_cast<vgui::IKeyValuesSystemSys*>(g_KeyValuesSystemSysBuf);
}

static __forceinline vgui::KeyValuesSys* InitKeyValuesNamedSys(vgui::KeyValuesSys* kv, const char* name)
{
    kv->m_iKeyName &= 0xFF000000u;
    reinterpret_cast<u8*>(&kv->m_iKeyName)[3] = 0;
    kv->m_iDataType = 0;
    kv->m_pSub = nullptr;
    kv->m_pPeer = nullptr;
    kv->m_pChain = nullptr;
    kv->m_sValue = nullptr;
    kv->m_wsValue = nullptr;
    kv->m_pValue = nullptr;
    int caseInsensitive = -1;
    int caseSensitive = KVSystemSys()->GetSymbolForStringCaseSensitive(caseInsensitive, name, true);
    kv->m_iKeyName = (kv->m_iKeyName & 0xFF000000u) | ((u32)caseInsensitive & 0x00FFFFFFu);
    reinterpret_cast<u8*>(&kv->m_iKeyName)[3] = (u8)caseSensitive;
    *reinterpret_cast<u16*>(reinterpret_cast<u8*>(kv) + 0x2A) = (u16)(caseSensitive >> 8);
    return kv;
}

static __forceinline vgui::KeyValuesSys* AllocKeyValuesNamedSys(const char* name)
{
    vgui::KeyValuesSys* mem = static_cast<vgui::KeyValuesSys*>(KVSystemSys()->AllocKeyValuesMemory(sizeof(vgui::KeyValuesSys)));
    return mem ? InitKeyValuesNamedSys(mem, name) : nullptr;
}

// @decomp va=0x140529230 symbol=CVGui_MarkPanelForDeletion status=cleaned name=CVGui::MarkPanelForDeletion subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CVGui_MarkPanelForDeletion(vgui::CVGuiExtra* self, void* panel)
{
    vgui::KeyValuesSys* kv = AllocKeyValuesNamedSys("Delete");
    self->PostMessage(panel, kv, nullptr, 0.0f);
}

// @decomp va=0x140511cf0 symbol=CSystem_SetClipboardTextAnsi status=cleaned name=CSystem::SetClipboardText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSystem_SetClipboardTextAnsi(vgui::CSystemLayout* self, const char* text, intp textLen)
{
    (void)self;
    if (!text)
        return;
    if (textLen <= 0)
        return;

    if (OpenClipboard(GetDesktopWindow()))
    {
        EmptyClipboard();
        void* hMem = GlobalAlloc(2, (size_t)(textLen + 1));
        if (hMem)
        {
            void* ptr = GlobalLock(hMem);
            if (ptr)
            {
                memset(ptr, 0, (size_t)(textLen + 1));
                memmove(ptr, text, (size_t)textLen);
                GlobalUnlock(hMem);
                SetClipboardData(1, hMem);
            }
        }
        CloseClipboard();
    }
}

// @decomp va=0x140511dc0 symbol=CSystem_SetClipboardTextUnicode status=cleaned name=CSystem::SetClipboardText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSystem_SetClipboardTextUnicode(vgui::CSystemLayout* self, const wchar_t* text, intp textLen)
{
    (void)self;
    if (!text)
        return;
    if (textLen <= 0)
        return;

    if (OpenClipboard(GetDesktopWindow()))
    {
        EmptyClipboard();
        size_t byteLen = (size_t)textLen * sizeof(wchar_t);
        void* hMem = GlobalAlloc(2, byteLen + 2);
        if (hMem)
        {
            void* ptr = GlobalLock(hMem);
            if (ptr)
            {
                memset(ptr, 0, byteLen + 2);
                memmove(ptr, text, byteLen);
                GlobalUnlock(hMem);
                SetClipboardData(13, hMem);
            }
        }
        CloseClipboard();
    }
}

// @decomp va=0x140512530 symbol=CSystem_GetRegistryInteger status=cleaned name=CSystem::GetRegistryInteger subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool CSystem_GetRegistryInteger(vgui::CSystemLayout* self, const char* key, int& value)
{
    (void)self;
    void* hRoot = reinterpret_cast<void*>(static_cast<intp>(static_cast<s32>(0x80000001u)));
    if (strncmp(key, "HKEY_LOCAL_MACHINE", 18) == 0)
    {
        hRoot = reinterpret_cast<void*>(static_cast<intp>(static_cast<s32>(0x80000002u)));
        key += 19;
    }
    else if (strncmp(key, "HKEY_CURRENT_USER", 17) == 0)
    {
        key += 18;
    }

    char subKey[256];
    char valueName[256];
    if (key && CSystem_SplitRegistryKey(key, subKey, valueName))
    {
        void* hKey;
        if (RegOpenKeyExA(hRoot, subKey, 0, 0x20019, &hKey) == 0)
        {
            u32 len = 4;
            if (RegQueryValueExA(hKey, valueName, nullptr, nullptr, reinterpret_cast<u8*>(&value), &len) == 0)
            {
                RegCloseKey(hKey);
                return true;
            }
            RegCloseKey(hKey);
        }
    }
    return false;
}
