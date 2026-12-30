#include "tier0/platform.h"
#include "tier1/keyvalues_lookup.h"

namespace vgui
{

typedef u64 VPANEL;

struct Color
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct KeyValuesSB
{
    u8 m_pad00[0x08];
    const char* m_sValue;              // 0x08
    const wchar_t* m_wsValue;          // 0x10
    union
    {
        int m_iValue;
        float m_flValue;
        void* m_pValue;
    };                                 // 0x18
    u8 m_pad20[0x08];
    s8 m_iDataType;                    // 0x28
    u8 m_pad29[0x27];                  // 0x29..0x4F
};                                     // sizeof == 0x50

class IKeyValuesSystemSB
{
public:
    virtual void pad_00() = 0;
    virtual void* AllocKeyValuesMemory(int size) = 0;                          // 0x08
};

class IMemAllocSB
{
public:
    virtual void pad_00() = 0;
    virtual void* Alloc(size_t size) = 0;                                      // 0x08
};

class ISurfaceSB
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
    virtual void DrawSetColor(Color col) = 0;                                  // 0x68
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void DrawFilledRect(int x0, int y0, int x1, int y1) = 0;           // 0x80
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void pad_19() = 0;
    virtual void pad_20() = 0;
    virtual void pad_21() = 0;
    virtual void pad_22() = 0;
    virtual void pad_23() = 0;
    virtual void DrawSetTextColor(Color col) = 0;                              // 0xC0
};

class ISchemeSB
{
public:
    virtual void pad_00() = 0;
    virtual const char* GetResourceString(const char* stringName) = 0;         // 0x08
    virtual void* GetBorder(const char* borderName) = 0;                       // 0x10
    virtual u32 GetFont(const char* fontName, bool proportional) = 0;          // 0x18
    virtual void pad_04() = 0;
    virtual Color* GetColor(Color* out, const char* colorName, Color defaultColor) = 0; // 0x28
};

class ISchemeManagerSB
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
    virtual int GetProportionalScaledValueEx(u64 scheme, int normalizedValue) = 0; // 0x78
};

class IInputSB
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void SetMouseCapture(VPANEL panel) = 0;                            // 0x10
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
    virtual void GetCursorPosition(int& x, int& y) = 0;                        // 0xC0
};

class IPanelSB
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
    virtual void SetSize(VPANEL panel, int wide, int tall) = 0;                // 0x58
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void pad_14() = 0;
    virtual void pad_15() = 0;
    virtual void pad_16() = 0;
    virtual void pad_17() = 0;
    virtual void pad_18() = 0;
    virtual void GetAbsPos(VPANEL panel, int& x, int& y) = 0;                  // 0x98
};

class ISystemSB
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual void pad_03() = 0;
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual int GetTimeMillis() = 0;                                           // 0x30
};

class IBorderSB
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void Paint(int x0, int y0, int x1, int y1) = 0;                    // 0x10
};

class ITextImageSB
{
public:
    virtual void Paint() = 0;                                                  // 0x00
    virtual void SetPos(int x, int y) = 0;                                     // 0x08
    virtual void GetContentSize(int& wide, int& tall) = 0;                     // 0x10
    virtual void GetSize(int& wide, int& tall) = 0;                            // 0x18
    virtual void SetSize(int wide, int tall) = 0;                              // 0x20
    virtual void SetColor(Color col) = 0;                                      // 0x28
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
    virtual void GetText(char* buf, int bufLen) = 0;                           // 0x120
    virtual void pad_37() = 0;
    virtual void SetFont(u32 font) = 0;                                        // 0x130
};

class IScrollBarButton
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
    virtual void SetParent(void* newParent) = 0;                               // 0x188
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void AddActionSignalTarget(void* target) = 0;                      // 0x1B0
    virtual void pad_55() = 0;
    virtual void pad_56() = 0;
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void SetVisible(bool state) = 0;                                   // 0x1F0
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
    virtual void SetPaintBorderEnabled(bool state) = 0;                        // 0x260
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
    virtual void pad_239() = 0;
    virtual void pad_240() = 0;
    virtual void pad_241() = 0;
    virtual void pad_242() = 0;
    virtual void pad_243() = 0;
    virtual void pad_244() = 0;
    virtual void pad_245() = 0;
    virtual void pad_246() = 0;
    virtual void pad_247() = 0;
    virtual void pad_248() = 0;
    virtual void pad_249() = 0;
    virtual void pad_250() = 0;
    virtual void pad_251() = 0;
    virtual void pad_252() = 0;
    virtual void pad_253() = 0;
    virtual void pad_254() = 0;
    virtual void pad_255() = 0;
    virtual void pad_256() = 0;
    virtual void pad_257() = 0;
    virtual void pad_258() = 0;
    virtual void pad_259() = 0;
    virtual void pad_260() = 0;
    virtual void pad_261() = 0;
    virtual void pad_262() = 0;
    virtual void pad_263() = 0;
    virtual void pad_264() = 0;
    virtual void pad_265() = 0;
    virtual void pad_266() = 0;
    virtual void pad_267() = 0;
    virtual void pad_268() = 0;
    virtual void pad_269() = 0;
    virtual void pad_270() = 0;
    virtual void pad_271() = 0;
    virtual void pad_272() = 0;
    virtual void pad_273() = 0;
    virtual void pad_274() = 0;
    virtual void pad_275() = 0;
    virtual void pad_276() = 0;
    virtual void pad_277() = 0;
    virtual void pad_278() = 0;
    virtual void pad_279() = 0;
    virtual void pad_280() = 0;
    virtual void pad_281() = 0;
    virtual void pad_282() = 0;
    virtual void pad_283() = 0;
    virtual void pad_284() = 0;
    virtual void pad_285() = 0;
    virtual void pad_286() = 0;
    virtual bool IsDepressed() = 0;                                            // 0x8F8
    virtual void pad_288() = 0;
    virtual void pad_289() = 0;
    virtual void pad_290() = 0;
    virtual void pad_291() = 0;
    virtual void pad_292() = 0;
    virtual void pad_293() = 0;
    virtual void pad_294() = 0;
    virtual void pad_295() = 0;
    virtual void pad_296() = 0;
    virtual void pad_297() = 0;
    virtual void pad_298() = 0;
    virtual void pad_299() = 0;
    virtual void pad_300() = 0;
    virtual void pad_301() = 0;
    virtual void pad_302() = 0;
    virtual void pad_303() = 0;
    virtual void pad_304() = 0;
    virtual void pad_305() = 0;
    virtual void pad_306() = 0;
    virtual void pad_307() = 0;
    virtual void pad_308() = 0;
    virtual void pad_309() = 0;
    virtual void pad_310() = 0;
    virtual void pad_311() = 0;
    virtual void pad_312() = 0;
    virtual void pad_313() = 0;
    virtual void pad_314() = 0;
    virtual void SetCommand(KeyValuesSB* message) = 0;                         // 0x9D8

    u8 m_pad008[0x36F];
    bool m_bButtonVisibleFlag;         // 0x377
};

class ScrollBarSliderLayout
{
public:
    virtual VPANEL GetVPanel() = 0;                                            // 0x00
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
    virtual u64 GetScheme() = 0;                                               // 0xD0
    virtual bool IsProportional() = 0;                                         // 0xD8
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
    virtual void SetParent(void* newParent) = 0;                               // 0x188
    virtual void pad_50() = 0;
    virtual void pad_51() = 0;
    virtual void pad_52() = 0;
    virtual void pad_53() = 0;
    virtual void AddActionSignalTarget(void* target) = 0;                      // 0x1B0
    virtual void pad_55() = 0;
    virtual void PostActionSignal(KeyValuesSB* message) = 0;                   // 0x1C0
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual void pad_63() = 0;
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void SetBgColor(Color col) = 0;                                    // 0x210
    virtual void SetFgColor(Color col) = 0;                                    // 0x218
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0;      // 0x240
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void SetPaintBorderEnabled(bool state) = 0;                        // 0x260
    virtual void SetPaintBackgroundEnabled(bool state) = 0;                    // 0x268
    virtual void SetPaintEnabled(bool state) = 0;                              // 0x270
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void GetSize(int& wide, int& tall) = 0;                            // 0x288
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
    virtual Color* GetSchemeColorDefault(Color* out, const char* keyName, Color defaultColor, ISchemeSB* pScheme) = 0; // 0x2E0
    virtual Color* GetSchemeColor(Color* out, const char* keyName, ISchemeSB* pScheme) = 0; // 0x2E8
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
    virtual bool IsVertical() = 0;                                             // 0x788
    virtual void SetRange(int min, int max) = 0;                               // 0x790
    virtual void GetRange(int& min, int& max) = 0;                             // 0x798
    virtual void SetRangeWindow(int rangeWindow) = 0;                          // 0x7A0
    virtual int GetRangeWindow() = 0;                                          // 0x7A8
    virtual void pad_246() = 0;
    virtual void pad_247() = 0;
    virtual bool IsSliderVisible() = 0;                                        // 0x7C0
    virtual void pad_249() = 0;
    virtual bool HasFullRange() = 0;                                           // 0x7D0
    virtual bool IsMouseOverNob() = 0;                                         // 0x7D8
    virtual void RecomputeNobPosFromValue() = 0;                               // 0x7E0
    virtual void RecomputeValueFromNobPos() = 0;                               // 0x7E8
    virtual void SendSliderMoveMessage() = 0;                                  // 0x7F0
    virtual void SendSliderReleasedMessage() = 0;                              // 0x7F8

    u8 m_pad008[0xD8];
    Color m_FgColor;                   // 0x0E0
    Color m_BgColor;                   // 0x0E4
    u8 m_pad0E8[0x193];
    bool m_bVertical;                  // 0x27B
    bool m_bDragging;                  // 0x27C
    bool m_bIsMouseOver;               // 0x27D
    u8 m_pad27E[0x02];
    int m_nNobPos[2];                  // 0x280
    int m_nNobDragStartPos[2];         // 0x288
    int m_nDragStartPos[2];            // 0x290
    int m_nRange[2];                   // 0x298
    int m_nValue;                      // 0x2A0
    int m_nRangeWindow;                // 0x2A4
    int m_nButtonOffset;               // 0x2A8
    int m_nInset;                      // 0x2AC
    IBorderSB* m_pBorder[3];           // 0x2B0
    Color m_NobFocusColor;             // 0x2C8
    Color m_NobDragColor;              // 0x2CC
};

class ScrollBarLayout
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
    virtual void PostActionSignal(KeyValuesSB* message) = 0;                   // 0x1C0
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
    virtual void SetPaintBorderEnabled(bool state) = 0;                        // 0x260
    virtual void SetPaintBackgroundEnabled(bool state) = 0;                    // 0x268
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
    virtual void pad_239() = 0;
    virtual void pad_240() = 0;
    virtual void pad_241() = 0;
    virtual void pad_242() = 0;
    virtual void pad_243() = 0;
    virtual void pad_244() = 0;
    virtual void pad_245() = 0;
    virtual void pad_246() = 0;
    virtual void pad_247() = 0;
    virtual void pad_248() = 0;
    virtual void pad_249() = 0;
    virtual void pad_250() = 0;
    virtual void pad_251() = 0;
    virtual void pad_252() = 0;
    virtual void UpdateButtonsForImages() = 0;                                 // 0x7E8
    virtual void SetScrollbarButtonsVisible(bool visible) = 0;                 // 0x7F0
    virtual void SendSliderMoveMessage(int value) = 0;                         // 0x7F8
    virtual void pad_256() = 0;
    virtual void pad_257() = 0;
    virtual void pad_258() = 0;
    virtual void RespondToScrollArrow(int value) = 0;                          // 0x818
    virtual void pad_260() = 0;
    virtual void UpdateSliderImages() = 0;                                     // 0x828

    u8 m_pad008[0x278];
    IScrollBarButton* m_pButton[2];    // 0x280
    ScrollBarSliderLayout* m_pSlider;  // 0x290
    int m_nButtonPressedScrollValue;   // 0x298
    int m_nScrollDelay;                // 0x29C
    bool m_bRespond;                   // 0x2A0
    bool m_bNoButtons;                 // 0x2A1
    bool m_bButtonsVisible;            // 0x2A2
    u8 m_pad2A3[5];
    void* m_pOverriddenButtons[2];     // 0x2A8 (0x2A8, 0x2B0)
    void* m_pOverriddenSlider[2];      // 0x2B8 (0x2B8, 0x2C0)
};

class SliderLayout
{
public:
    virtual VPANEL GetVPanel() = 0;                                            // 0x00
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
    virtual bool IsProportional() = 0;                                         // 0xD8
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
    virtual void PostActionSignal(KeyValuesSB* message) = 0;                   // 0x1C0
    virtual void pad_57() = 0;
    virtual void pad_58() = 0;
    virtual void pad_59() = 0;
    virtual void pad_60() = 0;
    virtual void pad_61() = 0;
    virtual void pad_62() = 0;
    virtual bool IsEnabled() = 0;                                              // 0x1F8
    virtual void pad_64() = 0;
    virtual void pad_65() = 0;
    virtual void pad_66() = 0;
    virtual void SetFgColor(Color col) = 0;                                    // 0x218
    virtual void pad_68() = 0;
    virtual void pad_69() = 0;
    virtual void pad_70() = 0;
    virtual void pad_71() = 0;
    virtual void InvalidateLayout(bool layoutNow, bool reloadScheme) = 0;      // 0x240
    virtual void pad_73() = 0;
    virtual void pad_74() = 0;
    virtual void pad_75() = 0;
    virtual void pad_76() = 0;
    virtual void pad_77() = 0;
    virtual void pad_78() = 0;
    virtual void pad_79() = 0;
    virtual void pad_80() = 0;
    virtual void GetSize(int& wide, int& tall) = 0;                            // 0x288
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
    virtual Color* GetSchemeColor(Color* out, const char* keyName, ISchemeSB* pScheme) = 0; // 0x2E8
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
    virtual void SetValue(int value, bool bTriggerChangeMessage) = 0;          // 0x778
    virtual int GetValue() = 0;                                                // 0x780
    virtual void pad_241() = 0;
    virtual void GetRange(int& min, int& max) = 0;                             // 0x790
    virtual void pad_243() = 0;
    virtual void pad_244() = 0;
    virtual void SetTickCaptions(const char* left, const char* right) = 0;     // 0x7A8
    virtual void pad_246() = 0;
    virtual void pad_247() = 0;
    virtual void SetThumbWidth(int width) = 0;                                 // 0x7C0
    virtual int EstimateValueAtPos(int localMouseX, int localMouseY) = 0;      // 0x7C8
    virtual void pad_250() = 0;
    virtual void pad_251() = 0;
    virtual void pad_252() = 0;
    virtual void pad_253() = 0;
    virtual void pad_254() = 0;
    virtual void pad_255() = 0;
    virtual void pad_256() = 0;
    virtual void DrawNob() = 0;                                                // 0x808
    virtual void DrawTicks() = 0;                                              // 0x810
    virtual void DrawTickLabels() = 0;                                         // 0x818
    virtual void DrawFocusBorder() = 0;                                        // 0x820
    virtual void GetTrackRect(int& x, int& y, int& w, int& h) = 0;             // 0x828
    virtual void ValueToNobPos(int value, float& outPos) = 0;                  // 0x830
    virtual void RecomputeNobPosFromValue() = 0;                               // 0x838
    virtual void pad_264() = 0;
    virtual void SendSliderMovedMessage() = 0;                                 // 0x848
    virtual void pad_266() = 0;
    virtual void SendSliderDragEndMessage() = 0;                               // 0x858

    u8 m_pad008[0xD8];
    Color m_FgColor;                   // 0x0E0
    u8 m_pad0E4[0x197];
    bool m_bDragging;                  // 0x27B
    int m_nNobPos[2];                  // 0x27C
    int m_nNobDragStartPos[2];         // 0x284
    int m_nDragStartPos[2];            // 0x28C
    int m_nRange[2];                   // 0x294 (0x294, 0x298)
    int m_nSubRange[2];                // 0x29C (0x29C, 0x2A0)
    int m_nValue;                      // 0x2A4
    u8 m_pad2A8[0x08];
    IBorderSB* m_pSliderBorder;        // 0x2B0
    IBorderSB* m_pInsetBorder;         // 0x2B8
    float m_flNobSize;                 // 0x2C0
    u32 m_pad2C4;
    ITextImageSB* m_pLeftCaption;      // 0x2C8
    ITextImageSB* m_pRightCaption;     // 0x2D0
    Color m_TickColor;                 // 0x2D8
    Color m_TrackColor;                // 0x2DC
    Color m_DisabledTextColor1;        // 0x2E0
    Color m_DisabledTextColor2;        // 0x2E4
    int m_nNumTicks;                   // 0x2E8
    int m_nNumTicksPad;                // 0x2EC
    u8 m_nFlags;                       // 0x2F0
};

} // namespace vgui

extern "C"
{
extern vgui::ISurfaceSB* g_pSurfaceSB;
extern vgui::IInputSB* g_pInputSB;
extern vgui::IPanelSB* g_pIPanelSB;
extern vgui::ISystemSB* g_pSystemSB;
extern vgui::IMemAllocSB* g_pMemAllocSB;
extern vgui::ISchemeManagerSB* g_pSchemeManagerSB;
extern u8 g_KeyValuesSystemSB[];

extern vgui::IMemAllocSB* CreateGlobalMemAlloc();
extern void* GetBasePanelClassRegistry();
extern void* RegisterPanelClass(void* reg, const char* className);
extern void Panel_PaintBackgroundBase_1404C91E0(void* self);
extern void Panel_PaintBase(void* self);
extern void Panel_GetSettingsBase(void* self, vgui::KeyValuesSB* outResourceData);
extern void Panel_ApplySettingsBase(void* self, vgui::KeyValuesSB* inResourceData);
extern void Panel_ApplySchemeSettingsBase(void* self, vgui::ISchemeSB* pScheme);
extern void Panel_OnKeyCodeTypedBase(void* self, int code);
extern vgui::KeyValuesSB* KeyValues_CtorInt(vgui::KeyValuesSB* mem, const char* name, const char* key, int value);
extern void KeyValues_SetStringVal(vgui::KeyValuesSB* kv, const char* value);
extern const char* KeyValues_GetString(vgui::KeyValuesSB* kv, const char* key, const char* defVal);
extern int __cdecl atoi(const char* s);
extern int __cdecl _wtoi(const wchar_t* s);
extern s64 ParseIntResource(const char* s);
extern void TextImage_SetText(vgui::ITextImageSB* img, const char* text, int a, int b);
extern vgui::ITextImageSB* TextImage_Ctor(void* mem, const char* text);
extern void TextImage_SetTextW(vgui::ITextImageSB* img, const wchar_t* text, int a, int b, void* c);
extern vgui::ITextImageSB* TextImage_CtorW(void* mem, const wchar_t* text);
}

// ============================================================================
// vgui::ScrollBar
// ============================================================================

// @decomp va=0x1404e4930 symbol=ScrollBar_GetButton status=cleaned name=vgui::ScrollBar::vfunc_248 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::IScrollBarButton* ScrollBar_GetButton(vgui::ScrollBarLayout* self, int index)
{
    return self->m_pButton[index];
}

// @decomp va=0x1404e4680 symbol=ScrollBar_SetValue status=cleaned name=vgui::ScrollBar::vfunc_239 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetValue(vgui::ScrollBarLayout* self, int value)
{
    self->m_pSlider->SetValue(value);
}

// @decomp va=0x1404e46a0 symbol=ScrollBar_GetValue status=cleaned name=vgui::ScrollBar::vfunc_240 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int ScrollBar_GetValue(vgui::ScrollBarLayout* self)
{
    return self->m_pSlider->GetValue();
}

// @decomp va=0x1404e46c0 symbol=ScrollBar_SetRange status=cleaned name=vgui::ScrollBar::vfunc_241 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetRange(vgui::ScrollBarLayout* self, int min, int max)
{
    self->m_pSlider->SetRange(min, max);
}

// @decomp va=0x1404e46e0 symbol=ScrollBar_GetRange status=cleaned name=vgui::ScrollBar::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_GetRange(vgui::ScrollBarLayout* self, int& min, int& max)
{
    self->m_pSlider->GetRange(min, max);
}

// @decomp va=0x1404e4820 symbol=ScrollBar_IsVertical status=cleaned name=vgui::ScrollBar::vfunc_245 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ScrollBar_IsVertical(vgui::ScrollBarLayout* self)
{
    return self->m_pSlider->IsVertical();
}

// @decomp va=0x1404e4840 symbol=ScrollBar_IsSliderVisible status=cleaned name=vgui::ScrollBar::vfunc_246 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ScrollBar_IsSliderVisible(vgui::ScrollBarLayout* self)
{
    return self->m_pSlider->IsSliderVisible();
}

// @decomp va=0x1404e4b70 symbol=ScrollBar_SetRangeWindow status=cleaned name=vgui::ScrollBar::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetRangeWindow(vgui::ScrollBarLayout* self, int rangeWindow)
{
    self->m_pSlider->SetRangeWindow(rangeWindow);
}

// @decomp va=0x1404e4b90 symbol=ScrollBar_GetRangeWindow status=cleaned name=vgui::ScrollBar::vfunc_244 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int ScrollBar_GetRangeWindow(vgui::ScrollBarLayout* self)
{
    return self->m_pSlider->GetRangeWindow();
}

// @decomp va=0x1404e4320 symbol=ScrollBar_SetPaintBorderEnabled status=cleaned name=vgui::ScrollBar::vfunc_76 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetPaintBorderEnabled(vgui::ScrollBarLayout* self, bool state)
{
    if (self->m_pSlider)
        self->m_pSlider->SetPaintBorderEnabled(state);
}

// @decomp va=0x1404e4340 symbol=ScrollBar_SetPaintBackgroundEnabled status=cleaned name=vgui::ScrollBar::vfunc_77 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetPaintBackgroundEnabled(vgui::ScrollBarLayout* self, bool state)
{
    if (self->m_pSlider)
        self->m_pSlider->SetPaintBackgroundEnabled(state);
}

// @decomp va=0x1404e4360 symbol=ScrollBar_SetPaintEnabled status=cleaned name=vgui::ScrollBar::vfunc_78 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetPaintEnabled(vgui::ScrollBarLayout* self, bool state)
{
    if (self->m_pSlider)
        self->m_pSlider->SetPaintEnabled(state);
}

// @decomp va=0x1404e34f0 symbol=ScrollBar_GetPanelClassName status=cleaned name=vgui::ScrollBar::vfunc_35 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ScrollBar_GetPanelClassName(vgui::ScrollBarLayout* self)
{
    (void)self;
    return RegisterPanelClass(GetBasePanelClassRegistry(), "ScrollBar");
}

// @decomp va=0x1404e47e0 symbol=ScrollBar_OnSliderMoved status=cleaned name=vgui::ScrollBar::vfunc_257 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_OnSliderMoved(vgui::ScrollBarLayout* self, int position)
{
    self->SendSliderMoveMessage(position);
    self->UpdateSliderImages();
}

// @decomp va=0x1404e4b10 symbol=ScrollBar_InvalidateLayout status=cleaned name=vgui::ScrollBar::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_InvalidateLayout(vgui::ScrollBarLayout* self)
{
    self->InvalidateLayout(false, false);
    self->m_pSlider->InvalidateLayout(false, false);
}

// @decomp va=0x1404e4700 symbol=ScrollBar_SendSliderMoveMessage status=cleaned name=vgui::ScrollBar::vfunc_255 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SendSliderMoveMessage(vgui::ScrollBarLayout* self, int value)
{
    vgui::IKeyValuesSystemSB* kvSys = reinterpret_cast<vgui::IKeyValuesSystemSB*>(g_KeyValuesSystemSB);
    vgui::KeyValuesSB* mem = static_cast<vgui::KeyValuesSB*>(kvSys->AllocKeyValuesMemory(sizeof(vgui::KeyValuesSB)));
    vgui::KeyValuesSB* kv = mem ? KeyValues_CtorInt(mem, "ScrollBarSliderMoved", "position", value) : nullptr;
    self->PostActionSignal(kv);
}

// @decomp va=0x1404e4770 symbol=ScrollBar_SendSliderReleasedMessage status=cleaned name=vgui::ScrollBar::vfunc_256 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SendSliderReleasedMessage(vgui::ScrollBarLayout* self, int value)
{
    vgui::IKeyValuesSystemSB* kvSys = reinterpret_cast<vgui::IKeyValuesSystemSB*>(g_KeyValuesSystemSB);
    vgui::KeyValuesSB* mem = static_cast<vgui::KeyValuesSB*>(kvSys->AllocKeyValuesMemory(sizeof(vgui::KeyValuesSB)));
    vgui::KeyValuesSB* kv = mem ? KeyValues_CtorInt(mem, "ScrollBarSliderReleased", "position", value) : nullptr;
    self->PostActionSignal(kv);
}

// @decomp va=0x1404e4940 symbol=ScrollBar_SetSlider status=cleaned name=vgui::ScrollBar::vfunc_249 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetSlider(vgui::ScrollBarLayout* self, vgui::ScrollBarSliderLayout* slider)
{
    if (self->m_pSlider)
        self->m_pSlider->SetParent(nullptr);

    self->m_pSlider = slider;
    slider->AddActionSignalTarget(self);
    self->m_pSlider->SetParent(self);
    self->UpdateButtonsForImages();
}

// @decomp va=0x1404e4d00 symbol=ScrollBar_UpdateButtonsForImages status=cleaned name=vgui::ScrollBar::vfunc_260 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_UpdateButtonsForImages(vgui::ScrollBarLayout* self)
{
    if (self->m_pOverriddenButtons[0] || self->m_pOverriddenSlider[0])
    {
        self->SetScrollbarButtonsVisible(false);
        self->m_pButton[0]->SetPaintBorderEnabled(false);
        self->m_pButton[1]->SetPaintBorderEnabled(false);
        self->m_bButtonsVisible = false;
    }

    if (self->m_pOverriddenButtons[1] || self->m_pOverriddenSlider[1])
    {
        self->SetPaintBackgroundEnabled(false);
        self->SetPaintBorderEnabled(false);
        if (self->m_pSlider)
            self->m_pSlider->SetPaintEnabled(false);
    }
}

// @decomp va=0x1404e4860 symbol=ScrollBar_SetButton status=cleaned name=vgui::ScrollBar::SetButton subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBar_SetButton(vgui::ScrollBarLayout* self, vgui::IScrollBarButton* button, int index)
{
    if (self->m_pButton[index])
        self->m_pButton[index]->SetParent(nullptr);

    self->m_pButton[index] = button;
    button->SetParent(self);
    self->m_pButton[index]->AddActionSignalTarget(self);

    vgui::IKeyValuesSystemSB* kvSys = reinterpret_cast<vgui::IKeyValuesSystemSB*>(g_KeyValuesSystemSB);
    vgui::KeyValuesSB* mem = static_cast<vgui::KeyValuesSB*>(kvSys->AllocKeyValuesMemory(sizeof(vgui::KeyValuesSB)));
    vgui::KeyValuesSB* kv = mem ? KeyValues_CtorInt(mem, "ScrollButtonPressed", "index", index) : nullptr;
    self->m_pButton[index]->SetCommand(kv);
    self->UpdateButtonsForImages();
}

// ============================================================================
// vgui::ScrollBarSlider
// ============================================================================

// @decomp va=0x1404e5c70 symbol=ScrollBarSlider_GetRange status=cleaned name=vgui::ScrollBarSlider::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_GetRange(vgui::ScrollBarSliderLayout* self, int& min, int& max)
{
    min = self->m_nRange[0];
    max = self->m_nRange[1];
}

// @decomp va=0x1404e5f60 symbol=ScrollBarSlider_GetNobPos status=cleaned name=vgui::ScrollBarSlider::vfunc_247 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_GetNobPos(vgui::ScrollBarSliderLayout* self, int& min, int& max)
{
    min = self->m_nNobPos[0];
    max = self->m_nNobPos[1];
}

// @decomp va=0x1404e5040 symbol=ScrollBarSlider_GetPanelClassName status=cleaned name=vgui::ScrollBarSlider::vfunc_35 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* ScrollBarSlider_GetPanelClassName(vgui::ScrollBarSliderLayout* self)
{
    (void)self;
    return RegisterPanelClass(GetBasePanelClassRegistry(), "ScrollBarSlider");
}

// @decomp va=0x1404e5870 symbol=ScrollBarSlider_HasFullRange status=cleaned name=vgui::ScrollBarSlider::vfunc_250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE bool ScrollBarSlider_HasFullRange(vgui::ScrollBarSliderLayout* self)
{
    int range = self->m_nRange[1] - self->m_nRange[0];
    if (range <= 0)
        return false;
    return range > self->m_nRangeWindow;
}

// @decomp va=0x1404e54a0 symbol=ScrollBarSlider_PaintBackground status=cleaned name=vgui::ScrollBarSlider::vfunc_139 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_PaintBackground(vgui::ScrollBarSliderLayout* self)
{
    self->RecomputeNobPosFromValue();
    Panel_PaintBackgroundBase_1404C91E0(self);
}

// @decomp va=0x1404e5f20 symbol=ScrollBarSlider_OnMouseReleased status=cleaned name=vgui::ScrollBarSlider::vfunc_112 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_OnMouseReleased(vgui::ScrollBarSliderLayout* self, int code)
{
    (void)code;
    if (self->m_bDragging)
    {
        self->m_bDragging = false;
        g_pInputSB->SetMouseCapture(0);
        self->SendSliderReleasedMessage();
    }
}

// @decomp va=0x1404e5c20 symbol=ScrollBarSlider_SetRange status=cleaned name=vgui::ScrollBarSlider::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_SetRange(vgui::ScrollBarSliderLayout* self, int min, int max)
{
    if (max < min)
        max = min;

    self->m_nRange[0] = min;
    self->m_nRange[1] = max;
    self->SetValue(self->m_nValue);
    self->InvalidateLayout(false, false);
}

// @decomp va=0x1404e5430 symbol=ScrollBarSlider_SetValue status=cleaned name=vgui::ScrollBarSlider::vfunc_239 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ScrollBarSlider_SetValue(vgui::ScrollBarSliderLayout* self, int value)
{
    int oldValue = self->m_nValue;
    int maxVal = self->m_nRange[1] - self->m_nRangeWindow;
    if (value > maxVal)
        value = maxVal;
    if (value < self->m_nRange[0])
        value = self->m_nRange[0];

    self->m_nValue = value;
    self->RecomputeNobPosFromValue();
    if (self->m_nValue != oldValue)
        self->SendSliderMoveMessage();
}

// ============================================================================
// vgui::Slider
// ============================================================================

// @decomp va=0x1404ed240 symbol=Slider_SetNumTicks status=cleaned name=vgui::Slider::vfunc_251 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SetNumTicks(vgui::SliderLayout* self, int ticks)
{
    self->m_nFlags |= 8;
    self->m_nNumTicksPad = ticks;
}

// @decomp va=0x1404edbd0 symbol=Slider_SetUseSubRange status=cleaned name=vgui::Slider::vfunc_253 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SetUseSubRange(vgui::SliderLayout* self, bool state)
{
    self->m_nFlags = (self->m_nFlags & 0xFE) | (u8)state;
}

// @decomp va=0x1404ee060 symbol=Slider_SetThumbWidth status=cleaned name=vgui::Slider::vfunc_248 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SetThumbWidth(vgui::SliderLayout* self, int width)
{
    self->m_flNobSize = (float)width;
}

// @decomp va=0x1404ecc50 symbol=Slider_SetRangeWindowEnabled status=cleaned name=vgui::Slider::vfunc_250 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SetRangeWindowEnabled(vgui::SliderLayout* self, bool state)
{
    self->m_nFlags = (self->m_nFlags & 0xFB) | (u8)((u8)state << 2);
}

// @decomp va=0x1404eda50 symbol=Slider_GetRange status=cleaned name=vgui::Slider::vfunc_242 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_GetRange(vgui::SliderLayout* self, int& min, int& max)
{
    min = self->m_nRange[0];
    max = self->m_nRange[1];
}

// @decomp va=0x1404ee040 symbol=Slider_GetNobPos status=cleaned name=vgui::Slider::vfunc_243 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_GetNobPos(vgui::SliderLayout* self, int& min, int& max)
{
    min = self->m_nNobPos[0];
    max = self->m_nNobPos[1];
}

// @decomp va=0x1404ec530 symbol=Slider_GetPanelClassName status=cleaned name=vgui::Slider::vfunc_35 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* Slider_GetPanelClassName(vgui::SliderLayout* self)
{
    (void)self;
    return RegisterPanelClass(GetBasePanelClassRegistry(), "Slider");
}

// @decomp va=0x1404ec870 symbol=Slider_SetRangeWindow status=cleaned name=vgui::Slider::vfunc_256 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SetRangeWindow(vgui::SliderLayout* self, bool bUse, int min, int max)
{
    self->m_nFlags = (self->m_nFlags & 0xFD) | (u8)((u8)bUse << 1);
    self->m_nSubRange[0] = min;
    self->m_nSubRange[1] = max;
}

// @decomp va=0x1404ec890 symbol=Slider_InvalidateLayout status=cleaned name=vgui::Slider::vfunc_11 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_InvalidateLayout(vgui::SliderLayout* self)
{
    self->InvalidateLayout(false, false);
    self->RecomputeNobPosFromValue();
}

// @decomp va=0x1404ed200 symbol=Slider_Paint status=cleaned name=vgui::Slider::vfunc_135 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_Paint(vgui::SliderLayout* self)
{
    self->DrawTicks();
    self->DrawTickLabels();
    self->DrawFocusBorder();
    self->DrawNob();
}

// @decomp va=0x1404ee000 symbol=Slider_OnMouseReleased status=cleaned name=vgui::Slider::vfunc_112 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_OnMouseReleased(vgui::SliderLayout* self, int code)
{
    (void)code;
    if (self->m_bDragging)
    {
        self->m_bDragging = false;
        g_pInputSB->SetMouseCapture(0);
        self->SendSliderDragEndMessage();
    }
}

// @decomp va=0x1404eda00 symbol=Slider_SetRange status=cleaned name=vgui::Slider::vfunc_241 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SetRange(vgui::SliderLayout* self, int min, int max)
{
    self->m_nRange[0] = min;
    self->m_nRange[1] = max;

    if (min < max)
    {
        if (self->m_nValue < min)
            self->SetValue(min, true);
        else if (self->m_nValue > max)
            self->SetValue(max, true);
    }
    else
    {
        if (self->m_nValue < max)
            self->SetValue(max, true);
        else if (self->m_nValue > min)
            self->SetValue(min, true);
    }
}

// @decomp va=0x1404ed190 symbol=Slider_GetTrackRect status=cleaned name=vgui::Slider::vfunc_261 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_GetTrackRect(vgui::SliderLayout* self, int& x, int& y, int& w, int& h)
{
    int wide, tall;
    self->GetSize(wide, tall);
    x = 0;
    y = 8;
    w = wide - (int)self->m_flNobSize;
    h = 4;
}

// @decomp va=0x1404ec8c0 symbol=Slider_SetValue status=cleaned name=vgui::Slider::vfunc_239 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SetValue(vgui::SliderLayout* self, int value, bool bTriggerChangeMessage)
{
    int oldValue = self->m_nValue;
    if (self->m_nRange[0] < self->m_nRange[1])
    {
        if (value < self->m_nRange[0])
            value = self->m_nRange[0];
        if (value > self->m_nRange[1])
            value = self->m_nRange[1];
    }
    else
    {
        if (value < self->m_nRange[1])
            value = self->m_nRange[1];
        if (value > self->m_nRange[0])
            value = self->m_nRange[0];
    }

    self->m_nValue = value;
    self->RecomputeNobPosFromValue();

    if (self->m_nValue != oldValue && bTriggerChangeMessage)
        self->SendSliderMovedMessage();
}

// @decomp va=0x1404ecc70 symbol=Slider_SendSliderMovedMessage status=cleaned name=vgui::Slider::vfunc_265 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SendSliderMovedMessage(vgui::SliderLayout* self)
{
    vgui::IKeyValuesSystemSB* kvSys = reinterpret_cast<vgui::IKeyValuesSystemSB*>(g_KeyValuesSystemSB);
    vgui::KeyValuesSB* mem = static_cast<vgui::KeyValuesSB*>(kvSys->AllocKeyValuesMemory(sizeof(vgui::KeyValuesSB)));
    vgui::KeyValuesSB* kv = mem ? KeyValues_CtorInt(mem, "SliderMoved", "position", self->m_nValue) : nullptr;
    vgui::KeyValuesSB* sub = KeyValueTree::FindKey<vgui::KeyValuesSB>(kv, "panel", true);
    if (sub)
    {
        sub->m_pValue = self;
        sub->m_iDataType = 4;
    }
    self->PostActionSignal(kv);
}

// @decomp va=0x1404ecd00 symbol=Slider_SendSliderDragStartMessage status=cleaned name=vgui::Slider::vfunc_266 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SendSliderDragStartMessage(vgui::SliderLayout* self)
{
    vgui::IKeyValuesSystemSB* kvSys = reinterpret_cast<vgui::IKeyValuesSystemSB*>(g_KeyValuesSystemSB);
    vgui::KeyValuesSB* mem = static_cast<vgui::KeyValuesSB*>(kvSys->AllocKeyValuesMemory(sizeof(vgui::KeyValuesSB)));
    vgui::KeyValuesSB* kv = mem ? KeyValues_CtorInt(mem, "SliderDragStart", "position", self->m_nValue) : nullptr;
    vgui::KeyValuesSB* sub = KeyValueTree::FindKey<vgui::KeyValuesSB>(kv, "panel", true);
    if (sub)
    {
        sub->m_pValue = self;
        sub->m_iDataType = 4;
    }
    self->PostActionSignal(kv);
}

// @decomp va=0x1404ecd90 symbol=Slider_SendSliderDragEndMessage status=cleaned name=vgui::Slider::vfunc_267 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_SendSliderDragEndMessage(vgui::SliderLayout* self)
{
    vgui::IKeyValuesSystemSB* kvSys = reinterpret_cast<vgui::IKeyValuesSystemSB*>(g_KeyValuesSystemSB);
    vgui::KeyValuesSB* mem = static_cast<vgui::KeyValuesSB*>(kvSys->AllocKeyValuesMemory(sizeof(vgui::KeyValuesSB)));
    vgui::KeyValuesSB* kv = mem ? KeyValues_CtorInt(mem, "SliderDragEnd", "position", self->m_nValue) : nullptr;
    vgui::KeyValuesSB* sub = KeyValueTree::FindKey<vgui::KeyValuesSB>(kv, "panel", true);
    if (sub)
    {
        sub->m_pValue = self;
        sub->m_iDataType = 4;
    }
    self->PostActionSignal(kv);
}

// @decomp va=0x1404ecfc0 symbol=Slider_GetSettings status=cleaned name=vgui::Slider::vfunc_96 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_GetSettings(vgui::SliderLayout* self, vgui::KeyValuesSB* outResourceData)
{
    Panel_GetSettingsBase(self, outResourceData);

    char buf[256];
    if (self->m_pLeftCaption)
    {
        self->m_pLeftCaption->GetText(buf, sizeof(buf));
        vgui::KeyValuesSB* sub = KeyValueTree::FindKey<vgui::KeyValuesSB>(outResourceData, "leftText", true);
        if (sub)
            KeyValues_SetStringVal(sub, buf);
    }

    if (self->m_pRightCaption)
    {
        self->m_pRightCaption->GetText(buf, sizeof(buf));
        vgui::KeyValuesSB* sub = KeyValueTree::FindKey<vgui::KeyValuesSB>(outResourceData, "rightText", true);
        if (sub)
            KeyValues_SetStringVal(sub, buf);
    }
}

// @decomp va=0x1404ed080 symbol=Slider_ApplySettings status=cleaned name=vgui::Slider::vfunc_95 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Slider_ApplySettings(vgui::SliderLayout* self, vgui::KeyValuesSB* inResourceData)
{
    Panel_ApplySettingsBase(self, inResourceData);

    const char* left = KeyValues_GetString(inResourceData, "leftText", nullptr);
    const char* right = KeyValues_GetString(inResourceData, "rightText", nullptr);

    vgui::KeyValuesSB* thumb = KeyValueTree::FindKey<vgui::KeyValuesSB>(inResourceData, "thumbwidth", false);
    if (thumb)
    {
        int thumbWidth = 0;
        switch (thumb->m_iDataType)
        {
        case 1:
            thumbWidth = atoi(thumb->m_sValue);
            break;
        case 3:
            thumbWidth = (int)thumb->m_flValue;
            break;
        case 5:
            thumbWidth = _wtoi(thumb->m_wsValue);
            break;
        case 7:
            break;
        default:
            thumbWidth = thumb->m_iValue;
            break;
        }
        if (thumbWidth != 0)
            self->SetThumbWidth(thumbWidth);
    }

    self->SetTickCaptions(left, right);
}
