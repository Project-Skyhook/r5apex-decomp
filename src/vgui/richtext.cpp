#include "tier0/platform.h"

namespace vgui
{

typedef u32 HFont;
typedef u64 VPANEL;

struct Color
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct CriticalSection
{
    u8 m_opaque[0x28];
};

struct ClickPanelEntry
{
    u8 m_pad00[0x27C];
    int m_nTextIndex;                  // 0x27C
};

struct TextFormatEntry
{
    Color m_Color;                     // 0x00
    int m_nFadeAlpha;                  // 0x04
    u8 m_pad08[0x10];                  // 0x08..0x17
    int m_nTextStreamIndex;            // 0x18
};                                     // sizeof == 0x1C

struct IntVector
{
    int* m_pElements;                  // 0x00
    intp m_nAllocationCount;           // 0x08
    u64 m_pad10;                       // 0x10
    int m_Size;                        // 0x18
    u32 m_pad1C;                       // 0x1C
};

struct WCharVector
{
    wchar_t* m_pElements;              // 0x00
    intp m_nAllocationCount;           // 0x08
    u64 m_pad10;                       // 0x10
    int m_Size;                        // 0x18
    u32 m_pad1C;                       // 0x1C
};

struct FormatVector
{
    TextFormatEntry* m_pElements;      // 0x00
    intp m_nAllocationCount;           // 0x08
    u64 m_pad10;                       // 0x10
    int m_Size;                        // 0x18
    u32 m_pad1C;                       // 0x1C
};

struct KeyValuesRT
{
    u8 m_pad00[3];
    u8 m_iKeyNameCaseSensitive1;       // 0x03
    u8 m_pad04[0x26];
    u16 m_iKeyNameCaseSensitive2;      // 0x2A
};

class IKeyValuesSystemRT
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual const char* GetStringForSymbol(int symbol) = 0;                    // 0x20
};

class ILocalizeRT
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
    virtual int FindIndex(const char* tokenName) = 0;                          // 0x78
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual const wchar_t* GetValueByIndex(int index) = 0;                     // 0xA8
};

class IScrollBarRichText
{
public:
    virtual VPANEL GetVPanel() = 0;                                            // 0x00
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
    virtual void SetVisible(bool state) = 0;                                   // 0x130
    virtual bool IsVisible() = 0;                                              // 0x138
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
    virtual void pad_169() = 0;
    virtual void pad_170() = 0;
    virtual void pad_171() = 0;
    virtual void pad_172() = 0;
    virtual void pad_173() = 0;
    virtual void pad_174() = 0;
    virtual void pad_175() = 0;
    virtual void pad_176() = 0;
    virtual void pad_177() = 0;
    virtual void pad_178() = 0;
    virtual void pad_179() = 0;
    virtual void pad_180() = 0;
    virtual void pad_181() = 0;
    virtual void pad_182() = 0;
    virtual void pad_183() = 0;
    virtual void pad_184() = 0;
    virtual void pad_185() = 0;
    virtual void pad_186() = 0;
    virtual void pad_187() = 0;
    virtual void pad_188() = 0;
    virtual void pad_189() = 0;
    virtual void pad_190() = 0;
    virtual void pad_191() = 0;
    virtual void pad_192() = 0;
    virtual void pad_193() = 0;
    virtual void pad_194() = 0;
    virtual void pad_195() = 0;
    virtual void pad_196() = 0;
    virtual void pad_197() = 0;
    virtual void pad_198() = 0;
    virtual void pad_199() = 0;
    virtual void pad_200() = 0;
    virtual void pad_201() = 0;
    virtual void pad_202() = 0;
    virtual void pad_203() = 0;
    virtual void pad_204() = 0;
    virtual void pad_205() = 0;
    virtual void pad_206() = 0;
    virtual void pad_207() = 0;
    virtual void pad_208() = 0;
    virtual void pad_209() = 0;
    virtual void pad_210() = 0;
    virtual void pad_211() = 0;
    virtual void pad_212() = 0;
    virtual void pad_213() = 0;
    virtual void pad_214() = 0;
    virtual void pad_215() = 0;
    virtual void pad_216() = 0;
    virtual void pad_217() = 0;
    virtual void pad_218() = 0;
    virtual void pad_219() = 0;
    virtual void pad_220() = 0;
    virtual void pad_221() = 0;
    virtual void pad_222() = 0;
    virtual void pad_223() = 0;
    virtual void pad_224() = 0;
    virtual void pad_225() = 0;
    virtual void pad_226() = 0;
    virtual void pad_227() = 0;
    virtual void pad_228() = 0;
    virtual void pad_229() = 0;
    virtual void pad_230() = 0;
    virtual void pad_231() = 0;
    virtual void pad_232() = 0;
    virtual void pad_233() = 0;
    virtual void pad_234() = 0;
    virtual void pad_235() = 0;
    virtual void pad_236() = 0;
    virtual void pad_237() = 0;
    virtual void pad_238() = 0;
    virtual void SetValue(int value) = 0;                                      // 0x778
    virtual int GetValue() = 0;                                                // 0x780
    virtual void pad_241() = 0;
    virtual void GetRange(int& min, int& max) = 0;                             // 0x790
    virtual void pad_243() = 0;
    virtual int GetRangeWindow() = 0;                                          // 0x7A0
};

class IInputRichText
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void SetMouseCapture(u64 panel) = 0;                               // 0x10
};

class ISurfaceRichText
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
    virtual void PaintTraverseEx(VPANEL panel, bool paintPopups) = 0;          // 0x380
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
    virtual void ConvertANSIToUnicode(const char* ansi, wchar_t* unicode, int bufSize) = 0; // 0x4F0
    virtual void pad_159() = 0;
    virtual u16 FindOrAddSubKey(const char* name) = 0;                         // 0x500
};

class ISurfaceFontRT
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
    virtual int GetFontTall(HFont font) = 0;                                   // 0x2C0
};

class RichTextThreadSafeLayout
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void Repaint() = 0;                                                // 0x28
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void pad_11() = 0;
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void SetCursor(u32 cursor) = 0;                                    // 0x78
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
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0;      // 0x240
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void SetKeyBoardInputEnabled(bool state) = 0;                      // 0x268
    virtual void pad_78() = 0;
    virtual void SetMouseInputEnabled(bool state) = 0;                         // 0x278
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
    virtual void OnCursorMoved(int x, int y) = 0;                              // 0x358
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
    virtual void pad_169() = 0;
    virtual void pad_170() = 0;
    virtual void pad_171() = 0;
    virtual void pad_172() = 0;
    virtual void pad_173() = 0;
    virtual void pad_174() = 0;
    virtual void pad_175() = 0;
    virtual void pad_176() = 0;
    virtual void pad_177() = 0;
    virtual void pad_178() = 0;
    virtual void pad_179() = 0;
    virtual void pad_180() = 0;
    virtual void pad_181() = 0;
    virtual void pad_182() = 0;
    virtual void pad_183() = 0;
    virtual void pad_184() = 0;
    virtual void pad_185() = 0;
    virtual void pad_186() = 0;
    virtual void pad_187() = 0;
    virtual void pad_188() = 0;
    virtual void pad_189() = 0;
    virtual void pad_190() = 0;
    virtual void pad_191() = 0;
    virtual void pad_192() = 0;
    virtual void pad_193() = 0;
    virtual void pad_194() = 0;
    virtual void pad_195() = 0;
    virtual void pad_196() = 0;
    virtual void pad_197() = 0;
    virtual void pad_198() = 0;
    virtual void pad_199() = 0;
    virtual void pad_200() = 0;
    virtual void pad_201() = 0;
    virtual void pad_202() = 0;
    virtual void pad_203() = 0;
    virtual void pad_204() = 0;
    virtual void pad_205() = 0;
    virtual void pad_206() = 0;
    virtual void pad_207() = 0;
    virtual void pad_208() = 0;
    virtual void pad_209() = 0;
    virtual void pad_210() = 0;
    virtual void pad_211() = 0;
    virtual void pad_212() = 0;
    virtual void pad_213() = 0;
    virtual void pad_214() = 0;
    virtual void pad_215() = 0;
    virtual void pad_216() = 0;
    virtual void pad_217() = 0;
    virtual void pad_218() = 0;
    virtual void pad_219() = 0;
    virtual void pad_220() = 0;
    virtual void pad_221() = 0;
    virtual void pad_222() = 0;
    virtual void pad_223() = 0;
    virtual void pad_224() = 0;
    virtual void pad_225() = 0;
    virtual void pad_226() = 0;
    virtual void pad_227() = 0;
    virtual void pad_228() = 0;
    virtual void pad_229() = 0;
    virtual void pad_230() = 0;
    virtual void pad_231() = 0;
    virtual void pad_232() = 0;
    virtual void pad_233() = 0;
    virtual void pad_234() = 0;
    virtual void pad_235() = 0;
    virtual void pad_236() = 0;
    virtual void pad_237() = 0;
    virtual void pad_238() = 0;
    virtual void SetText(const char* text) = 0;                                // 0x778
    virtual void pad_240() = 0;
    virtual void pad_241() = 0;
    virtual void GetText(int offset, wchar_t* buf, int bufLenInBytes) = 0;     // 0x790
    virtual void pad_243() = 0;
    virtual void pad_244() = 0;
    virtual void SetDrawOffsets(u16 val) = 0;                                  // 0x7A8
    virtual void pad_246() = 0;
    virtual void SetFontTall(int tall) = 0;                                    // 0x7B8
    virtual void pad_248() = 0;
    virtual void pad_249() = 0;
    virtual void InsertChar(wchar_t ch) = 0;                                   // 0x7D0
    virtual void pad_251() = 0;
    virtual void pad_252() = 0;
    virtual void pad_253() = 0;
    virtual void pad_254() = 0;
    virtual void pad_255() = 0;
    virtual void pad_256() = 0;
    virtual void GotoTextStart() = 0;                                          // 0x808
    virtual void pad_258() = 0;
    virtual void pad_259() = 0;
    virtual void pad_260() = 0;
    virtual void pad_261() = 0;
    virtual void pad_262() = 0;
    virtual void pad_263() = 0;
    virtual void pad_264() = 0;
    virtual void ScrollLines(int lines) = 0;                                   // 0x848
    virtual void SetVerticalScrollbar(bool state) = 0;                         // 0x850
    virtual void pad_267() = 0;
    virtual void pad_268() = 0;
    virtual void pad_269() = 0;
    virtual void pad_270() = 0;
    virtual void pad_271() = 0;
    virtual void pad_272() = 0;
    virtual void pad_273() = 0;
    virtual void SetMargins(int horiz, int vert) = 0;                          // 0x890
    virtual void pad_275() = 0;
    virtual void pad_276() = 0;
    virtual void pad_277() = 0;
    virtual bool IsClickable() = 0;                                            // 0x8B0
    virtual void pad_279() = 0;
    virtual void pad_280() = 0;
    virtual void pad_281() = 0;
    virtual void pad_282() = 0;
    virtual void pad_283() = 0;
    virtual void pad_284() = 0;
    virtual void pad_285() = 0;
    virtual void TruncateTextStream() = 0;                                     // 0x8F0
    virtual bool GetSelectedRange(int& cx0, int& cx1) = 0;                     // 0x8F8
    virtual void pad_288() = 0;
    virtual void pad_289() = 0;
    virtual void pad_290() = 0;
    virtual void pad_291() = 0;
    virtual void RecalculateLineBreaks() = 0;                                  // 0x920
    virtual void pad_293() = 0;
    virtual void pad_294() = 0;
    virtual void pad_295() = 0;
    virtual void pad_296() = 0;
    virtual int FindClickPanel(int textIndex) = 0;                             // 0x948
    virtual void pad_298() = 0;
    virtual void InvalidateLineBreakStream() = 0;                              // 0x958
    virtual void RecalculateDefaultState() = 0;                                // 0x960

    u8 m_pad008[0xD8];
    Color m_FgColor;                   // 0x0E0
    u8 m_pad0E4[0x19C];
    IScrollBarRichText* m_pVertScrollBar; // 0x280
    bool m_bUnused288;                 // 0x288
    bool m_bUnusedScrollbarInvisible;  // 0x289
    bool m_bAllowURLs;                 // 0x28A
    bool m_bAllCaps;                   // 0x28B
    bool m_bRecalcLineBreaks;          // 0x28C
    u8 m_pad28D[0x03];
    WCharVector m_TextStream;          // 0x290 (m_Size at 0x2A8)
    IntVector m_LineBreaks;            // 0x2B0 (m_Size at 0x2C8)
    FormatVector m_FormatStream;       // 0x2D0 (m_Size at 0x2E8)
    bool m_bRecalcLineBreaksFlag;      // 0x2F0
    u8 m_pad2F1[0x03];
    int m_nRecalcSavedLine;            // 0x2F4
    bool m_bGotoTextEnd;               // 0x2F8
    u8 m_pad2F9[0x03];
    int m_nCursorPos;                  // 0x2FC
    bool m_bMouseSelection;            // 0x300
    bool m_bMouseDragSelection;        // 0x301
    u8 m_pad302[0x02];
    int m_nSelect0;                    // 0x304
    int m_nSelect1;                    // 0x308
    int m_nDrawState30C;               // 0x30C
    int m_nMaxCharCount;               // 0x310
    HFont m_hFont;                     // 0x314
    int m_nMaxLines;                   // 0x318
    u16 m_nSubKey;                     // 0x31C
    u16 m_pad31E;
    int m_nVerticalScrollbarMargin;    // 0x320
    int m_nHorizontalScrollbarMargin;  // 0x324
    char m_szFontName[32];             // 0x328..0x347
    u8 m_pad348[0x08];
    bool m_bFadeState;                 // 0x350
    u8 m_pad351[0x07];
    ClickPanelEntry** m_pClickPanels;  // 0x358
    u8 m_pad360[0x10];
    int m_nClickPanelCount;            // 0x370
    u32 m_pad374;
    int m_nCurrentClickPanel;          // 0x378
    Color m_DefaultTextColor;          // 0x37C
    int m_nHorizMargin;                // 0x380
    int m_nVertMargin;                 // 0x384
    u8 m_pad388[0x18];
    bool m_bNeedsRecalc;               // 0x3A0
    u8 m_pad3A1[0x0B];
    Color m_RenderColor;               // 0x3AC
    int m_RenderFade;                  // 0x3B0
    bool m_bRenderUrl;                 // 0x3B4
    u8 m_pad3B5[0x03];
    int m_nRenderFormatIdx;            // 0x3B8
    u8 m_pad3BC[0x0C];
    CriticalSection m_Mutex;           // 0x3C8
};

extern "C"
{
extern ISurfaceRichText* g_pSurfaceRichText;
extern ISurfaceFontRT* g_pSurfaceFontRT;
extern IInputRichText* g_pInputRichText;
extern ILocalizeRT* g_pLocalizeRT;
extern u8 g_KeyValuesSystemRT[];
extern const char g_szRichTextBaseDesc[];
extern const char g_szEmptyStrRT[];
extern char g_szRichTextDescBuf[1024];

__declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* lpCriticalSection);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* lpCriticalSection);
__declspec(dllimport) int __stdcall MultiByteToWideChar(u32 cp, u32 flags, const char* src, int srcLen, wchar_t* dst, int dstLen);
extern int V_snprintf_richtext(char* dest, int destLen, const char* fmt, ...);
extern void WCharVector_AddMultiple(WCharVector* vec, int num);
extern void FormatVector_AddToTail(FormatVector* vec, const TextFormatEntry* entry);
extern int V_stricmp_rt(const char* a, const char* b);
extern void KeyValues_SetWString_rt(KeyValuesRT* kv, const char* key, const wchar_t* val);
extern bool BasePanel_RequestInfo(RichTextThreadSafeLayout* self, KeyValuesRT* kv);
}

struct AutoLock
{
    CriticalSection& m_lock;
    FORCEINLINE AutoLock(CriticalSection& lock) : m_lock(lock) { EnterCriticalSection(&m_lock); }
    FORCEINLINE ~AutoLock() { LeaveCriticalSection(&m_lock); }
};

} // namespace vgui

// =========================================================================
// vgui::RichTextThreadSafe
// =========================================================================

// @decomp va=0x1404e1210 symbol=RichTextThreadSafe_OnCursorExited status=cleaned name=vgui::RichTextThreadSafe::OnCursorExited subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_OnCursorExited(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_bMouseDragSelection = false;
}

// @decomp va=0x1404e12a0 symbol=RichTextThreadSafe_OnKillFocus status=cleaned name=vgui::RichTextThreadSafe::OnKillFocus subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_OnKillFocus(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_bMouseSelection = false;
}

// @decomp va=0x1404e0380 symbol=RichTextThreadSafe_SelectNone status=cleaned name=vgui::RichTextThreadSafe::SelectNone subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SelectNone(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nSelect0 = 0;
    self->m_nSelect1 = 0;
}

// @decomp va=0x1404e1250 symbol=RichTextThreadSafe_OnCursorEntered status=cleaned name=vgui::RichTextThreadSafe::OnCursorEntered subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_OnCursorEntered(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    if (self->m_bMouseSelection)
        self->m_bMouseDragSelection = true;
}

// @decomp va=0x1404e00c0 symbol=RichTextThreadSafe_SetVerticalScrollbarMargin status=cleaned name=vgui::RichTextThreadSafe::vfunc_247 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetVerticalScrollbarMargin(vgui::RichTextThreadSafeLayout* self, int margin)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nVerticalScrollbarMargin = margin;
}

// @decomp va=0x1404e0110 symbol=RichTextThreadSafe_SetHorizontalScrollbarMargin status=cleaned name=vgui::RichTextThreadSafe::vfunc_248 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetHorizontalScrollbarMargin(vgui::RichTextThreadSafeLayout* self, int margin)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nHorizontalScrollbarMargin = margin;
}

// @decomp va=0x1404e0730 symbol=RichTextThreadSafe_SetMaximumCharCount status=cleaned name=vgui::RichTextThreadSafe::vfunc_267 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetMaximumCharCount(vgui::RichTextThreadSafeLayout* self, int maxChars)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nMaxCharCount = maxChars;
}

// @decomp va=0x1404e0af0 symbol=RichTextThreadSafe_SetMaximumLines status=cleaned name=vgui::RichTextThreadSafe::vfunc_276 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetMaximumLines(vgui::RichTextThreadSafeLayout* self, int maxLines)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nMaxLines = maxLines;
}

// @decomp va=0x1404e0000 symbol=RichTextThreadSafe_SetSubKey status=cleaned name=vgui::RichTextThreadSafe::vfunc_245 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetSubKey(vgui::RichTextThreadSafeLayout* self, u16 subKey)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nSubKey = subKey;
}

// @decomp va=0x1404e0450 symbol=RichTextThreadSafe_SetUnusedScrollbarInvisible status=cleaned name=vgui::RichTextThreadSafe::SetUnusedScrollbarInvisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetUnusedScrollbarInvisible(vgui::RichTextThreadSafeLayout* self, bool state)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_bUnusedScrollbarInvisible = state;
}

// @decomp va=0x1404e04a0 symbol=RichTextThreadSafe_SetAllowURLs status=cleaned name=vgui::RichTextThreadSafe::vfunc_259 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetAllowURLs(vgui::RichTextThreadSafeLayout* self, bool state)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_bAllowURLs = state;
}

// @decomp va=0x1404e04f0 symbol=RichTextThreadSafe_SetAllCaps status=cleaned name=vgui::RichTextThreadSafe::vfunc_260 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetAllCaps(vgui::RichTextThreadSafeLayout* self, bool state)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_bAllCaps = state;
}

// @decomp va=0x1404e0e20 symbol=RichTextThreadSafe_GetDescription status=cleaned name=vgui::RichTextThreadSafe::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* RichTextThreadSafe_GetDescription(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    vgui::V_snprintf_richtext(vgui::g_szRichTextDescBuf, sizeof(vgui::g_szRichTextDescBuf), "%s, string text, bool scrollbar", vgui::g_szRichTextBaseDesc);
    return vgui::g_szRichTextDescBuf;
}

// @decomp va=0x1404e0330 symbol=RichTextThreadSafe_SelectAllText status=cleaned name=vgui::RichTextThreadSafe::SelectAllText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SelectAllText(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nCursorPos = 0;
    self->m_nSelect0 = 0;
    self->m_nSelect1 = self->m_TextStream.m_Size;
}

// @decomp va=0x1404e11c0 symbol=RichTextThreadSafe_OnTick status=cleaned name=vgui::RichTextThreadSafe::OnTick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_OnTick(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    if (self->m_bMouseDragSelection)
        self->OnCursorMoved(0, 0);
}

// @decomp va=0x1404e0a40 symbol=RichTextThreadSafe_SetMargins status=cleaned name=vgui::RichTextThreadSafe::SetMargins subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetMargins(vgui::RichTextThreadSafeLayout* self, int horiz, int vert)
{
    vgui::AutoLock lock(self->m_Mutex);
    self->m_nHorizMargin = horiz;
    self->m_nVertMargin = vert;
}

// @decomp va=0x1404e0c30 symbol=RichTextThreadSafe_OnSizeChanged status=cleaned name=vgui::RichTextThreadSafe::OnSizeChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_OnSizeChanged(vgui::RichTextThreadSafeLayout* self)
{
    vgui::AutoLock lock(self->m_Mutex);
    if (self->m_bRecalcLineBreaksFlag)
    {
        self->m_bNeedsRecalc = true;
        self->RecalculateDefaultState();
        if (self->m_bGotoTextEnd)
            self->RecalculateLineBreaks();
    }
}

// @decomp va=0x1404e09d0 symbol=RichTextThreadSafe_SetFgColor status=cleaned name=vgui::RichTextThreadSafe::SetFgColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextThreadSafe_SetFgColor(vgui::RichTextThreadSafeLayout* self, vgui::Color color)
{
    vgui::AutoLock lock(self->m_Mutex);
    if (self->m_FormatStream.m_Size == 1)
    {
        u32 cur = *reinterpret_cast<u32*>(&self->m_FormatStream.m_pElements[0].m_Color);
        if (cur == *reinterpret_cast<u32*>(&self->m_DefaultTextColor) ||
            cur == *reinterpret_cast<u32*>(&self->m_FgColor))
        {
            self->m_FormatStream.m_pElements[0].m_Color = color;
        }
    }
    self->m_FgColor = color;
}

// =========================================================================
// vgui::RichTextCommon
// =========================================================================

// @decomp va=0x1404ddb30 symbol=RichTextCommon_OnCursorEntered_1404DDB30 status=cleaned name=vgui::RichTextCommon::OnCursorEntered subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_OnCursorEntered_1404DDB30(vgui::RichTextThreadSafeLayout* self)
{
    if (self->m_bMouseSelection)
        self->m_bMouseDragSelection = true;
}

// @decomp va=0x1404de8b0 symbol=RichTextCommon_SelectNoText status=cleaned name=vgui::RichTextCommon::SelectNoText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_SelectNoText(vgui::RichTextThreadSafeLayout* self)
{
    self->m_nSelect0 = -1;
    self->Repaint();
}

// @decomp va=0x1404df800 symbol=RichTextCommon_IsScrollbarVisible status=cleaned name=vgui::RichTextCommon::IsScrollbarVisible subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool RichTextCommon_IsScrollbarVisible(vgui::RichTextThreadSafeLayout* self)
{
    return self->m_pVertScrollBar->IsVisible();
}

// @decomp va=0x1404de200 symbol=RichTextCommon_GetLastLineBreak status=cleaned name=vgui::RichTextCommon::GetLastLineBreak subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int RichTextCommon_GetLastLineBreak(vgui::RichTextThreadSafeLayout* self)
{
    return self->m_LineBreaks.m_pElements[self->m_LineBreaks.m_Size - 1];
}

// @decomp va=0x1404ddb00 symbol=RichTextCommon_OnTick status=cleaned name=vgui::RichTextCommon::OnTick subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_OnTick(vgui::RichTextThreadSafeLayout* self)
{
    if (self->m_bMouseDragSelection)
        self->OnCursorMoved(0, 0);
}

// @decomp va=0x1404df760 symbol=RichTextCommon_SelectAllText status=cleaned name=vgui::RichTextCommon::SelectAllText subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_SelectAllText(vgui::RichTextThreadSafeLayout* self)
{
    self->m_nCursorPos = 0;
    self->m_nSelect0 = 0;
    self->m_nSelect1 = self->m_TextStream.m_Size;
}

// @decomp va=0x1404dea60 symbol=RichTextCommon_ResetAndGotoStart status=cleaned name=vgui::RichTextCommon::ResetAndGotoStart subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_ResetAndGotoStart(vgui::RichTextThreadSafeLayout* self)
{
    self->GotoTextStart();
    self->SetCursor(0);
}

// @decomp va=0x1404de8d0 symbol=RichTextCommon_GetSelectedRange status=cleaned name=vgui::RichTextCommon::GetSelectedRange subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool RichTextCommon_GetSelectedRange(vgui::RichTextThreadSafeLayout* self, int& cx0, int& cx1)
{
    if (self->m_nSelect0 == -1)
        return false;

    cx0 = self->m_nSelect0;
    cx1 = self->m_nSelect1;
    if (cx1 < cx0)
    {
        int temp = cx0;
        cx0 = cx1;
        cx1 = temp;
    }
    return true;
}

// @decomp va=0x1404dae10 symbol=RichTextCommon_SetFgColor status=cleaned name=vgui::RichTextCommon::SetFgColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_SetFgColor(vgui::RichTextThreadSafeLayout* self, vgui::Color color)
{
    if (self->m_FormatStream.m_Size == 1)
    {
        u32 cur = *reinterpret_cast<u32*>(&self->m_FormatStream.m_pElements[0].m_Color);
        if (cur == *reinterpret_cast<u32*>(&self->m_DefaultTextColor) ||
            cur == *reinterpret_cast<u32*>(&self->m_FgColor))
        {
            self->m_FormatStream.m_pElements[0].m_Color = color;
        }
    }
    self->m_FgColor = color;
}

// @decomp va=0x1404df650 symbol=RichTextCommon_GetDescription status=cleaned name=vgui::RichTextCommon::GetDescription subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* RichTextCommon_GetDescription(vgui::RichTextThreadSafeLayout* self)
{
    (void)self;
    vgui::V_snprintf_richtext(vgui::g_szRichTextDescBuf, sizeof(vgui::g_szRichTextDescBuf), "%s, string text, bool scrollbar", vgui::g_szRichTextBaseDesc);
    return vgui::g_szRichTextDescBuf;
}

// @decomp va=0x1404de3a0 symbol=RichTextCommon_GotoTextEnd status=cleaned name=vgui::RichTextCommon::GotoTextEnd subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_GotoTextEnd(vgui::RichTextThreadSafeLayout* self)
{
    self->m_nCursorPos = 0;
    self->m_bGotoTextEnd = true;
    self->m_pVertScrollBar->SetValue(0);
    self->Repaint();
}

// @decomp va=0x1404dc410 symbol=RichTextCommon_OnSizeChanged status=cleaned name=vgui::RichTextCommon::OnSizeChanged subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_OnSizeChanged(vgui::RichTextThreadSafeLayout* self)
{
    if (self->m_bRecalcLineBreaksFlag)
    {
        self->m_bNeedsRecalc = true;
        self->RecalculateDefaultState();
        if (self->m_bGotoTextEnd)
            self->RecalculateLineBreaks();
    }
}

// @decomp va=0x1404dc2a0 symbol=RichTextCommon_FindClickPanel status=cleaned name=vgui::RichTextCommon::FindClickPanel subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int RichTextCommon_FindClickPanel(vgui::RichTextThreadSafeLayout* self, int textIndex)
{
    int count = self->m_nClickPanelCount;
    for (int i = 0; i < count; i++)
    {
        if (self->m_pClickPanels[i]->m_nTextIndex > textIndex)
            return i - 1;
    }
    return -1;
}

// @decomp va=0x1404dac30 symbol=RichTextCommon_SetToFullHeight status=cleaned name=vgui::RichTextCommon::SetToFullHeight subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_SetToFullHeight(vgui::RichTextThreadSafeLayout* self)
{
    self->SetMargins(0, 0);
    self->SetKeyBoardInputEnabled(false);
    self->SetMouseInputEnabled(false);
    self->SetVerticalScrollbar(false);
}

// @decomp va=0x1404de3e0 symbol=RichTextCommon_GotoTextEndScroll status=cleaned name=vgui::RichTextCommon::GotoTextEndScroll subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_GotoTextEndScroll(vgui::RichTextThreadSafeLayout* self)
{
    self->m_nCursorPos = self->m_TextStream.m_Size;
    self->m_bGotoTextEnd = true;
    int maxVal;
    int minVal;
    self->m_pVertScrollBar->GetRange(minVal, maxVal);
    self->m_pVertScrollBar->SetValue(maxVal);
    self->Repaint();
}

// @decomp va=0x1404dd920 symbol=RichTextCommon_SetVerticalScrollbar status=cleaned name=vgui::RichTextCommon::SetVerticalScrollbar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_SetVerticalScrollbar(vgui::RichTextThreadSafeLayout* self, bool state)
{
    if (self->m_pVertScrollBar->IsVisible() != state)
    {
        self->m_pVertScrollBar->SetVisible(state);
        self->InvalidateLineBreakStream();
        self->InvalidateLayout(false, false);
    }
}

// @decomp va=0x1404de820 symbol=RichTextCommon_InsertString status=cleaned name=vgui::RichTextCommon::InsertString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_InsertString(vgui::RichTextThreadSafeLayout* self, const char* text)
{
    wchar_t unicode[1024];
    vgui::g_pSurfaceRichText->ConvertANSIToUnicode(text, unicode, 1024);
    wchar_t* p = unicode;
    while (*p)
    {
        self->InsertChar(*p);
        p++;
    }
    self->InvalidateLayout(false, false);
    self->m_bRecalcLineBreaksFlag = true;
    self->Repaint();
}

// @decomp va=0x1404de670 symbol=RichTextCommon_InsertChar status=cleaned name=vgui::RichTextCommon::InsertChar subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void RichTextCommon_InsertChar(vgui::RichTextThreadSafeLayout* self, wchar_t wch)
{
    if (wch == L'\r')
        return;

    if (self->m_nMaxCharCount > 0 && self->m_TextStream.m_Size > self->m_nMaxCharCount)
        self->TruncateTextStream();

    int idx = self->m_TextStream.m_Size;
    vgui::WCharVector_AddMultiple(&self->m_TextStream, 1);
    self->m_TextStream.m_pElements[idx] = wch;
    self->m_nRecalcSavedLine = self->m_LineBreaks.m_Size - 2;
    self->Repaint();
}

// @decomp va=0x1404def20 symbol=RichTextCommon_RequestInfo status=cleaned name=vgui::RichTextCommon::RequestInfo subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool RichTextCommon_RequestInfo(vgui::RichTextThreadSafeLayout* self, vgui::KeyValuesRT* outputData)
{
    const char* name;
    if (outputData)
    {
        int sym = ((int)outputData->m_iKeyNameCaseSensitive2 << 8) | outputData->m_iKeyNameCaseSensitive1;
        name = reinterpret_cast<vgui::IKeyValuesSystemRT*>(vgui::g_KeyValuesSystemRT)->GetStringForSymbol(sym);
    }
    else
    {
        name = vgui::g_szEmptyStrRT;
    }

    if (vgui::V_stricmp_rt(name, "GetText") == 0)
    {
        wchar_t buf[512];
        self->GetText(0, buf, 1024);
        vgui::KeyValues_SetWString_rt(outputData, "text", buf);
        return true;
    }

    return vgui::BasePanel_RequestInfo(self, outputData);
}
