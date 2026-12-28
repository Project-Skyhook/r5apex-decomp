#include "tier0/platform.h"

namespace vgui
{

typedef u32 HScheme;
typedef u32 HFont;

struct Color
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

struct KeyValues;
class IBorder;
class ISurfaceScheme;

class IKeyValuesSystem
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual int GetSymbolForString(const char* name, bool bCreate) = 0;        // 0x18
};

class CScheme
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
    virtual void ReloadFontGlyphs(int mode) = 0;                               // 0x50

    struct BorderEntry
    {
        IBorder* border;
        int borderSymbol;
    };

    u8 m_pad08[0x50];
    KeyValues* m_pData;                // 0x58
    u8 m_pad60[0x08];
    KeyValues* m_pInheritable;         // 0x68
    KeyValues* m_pButtonChildGroups;   // 0x70
    BorderEntry* m_BorderMemory;       // 0x78
    u8 m_pad80[0x10];
    int m_BorderCount;                 // 0x90
    u32 m_pad94;
    IBorder* m_pBaseBorder;            // 0x98
};

class CSchemeManager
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
    virtual CScheme* GetIScheme(HScheme scheme) = 0;                           // 0x48
    virtual void pad_10() = 0;
    virtual int GetProportionalScaledValue(int normalizedValue) = 0;           // 0x58
    virtual void pad_12() = 0;
    virtual float GetProportionalScaledValueFloat(float normalizedValue) = 0;  // 0x68
    virtual HScheme LoadSchemeFromFileEx(u64 sizingPanel, const char* fileName, const char* tag) = 0; // 0x70

    CScheme** m_Schemes;               // 0x08
    u8 m_pad10[0x10];
    int m_SchemeCount;                 // 0x20
};

} // namespace vgui

extern "C"
{
extern vgui::ISurfaceScheme* g_pSchemeSurface;
extern u8 g_KeyValuesSystem[];

extern const char* KeyValues_GetString(vgui::KeyValues* kv, const char* keyName, const char* defaultValue);
extern vgui::KeyValues* KeyValues_FindKey(vgui::KeyValues* kv, const char* keyName, bool bCreate);
extern float roundf(float x);
extern int CSchemeManager_GetProportionalScaledValueInternal(vgui::CSchemeManager* self, vgui::CScheme* scheme, int normalizedValue);
extern const char* CScheme_LookupSchemeSetting(vgui::CScheme* self, const char* settingName);
extern int V_snprintf(char* dest, int destLen, const char* fmt, ...);
extern int sscanf_impl(const char* str, const char* fmt, ...);
}

// @decomp va=0x140523f80 symbol=CSchemeManager_GetSurface status=cleaned name=CSchemeManager::GetSurface subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::ISurfaceScheme* CSchemeManager_GetSurface(vgui::CSchemeManager* self)
{
    (void)self;
    return g_pSchemeSurface;
}

// @decomp va=0x1405234e0 symbol=CSchemeManager_LoadSchemeFromFile status=cleaned name=CSchemeManager::LoadSchemeFromFile subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::HScheme CSchemeManager_LoadSchemeFromFile(vgui::CSchemeManager* self, const char* fileName, const char* tag)
{
    return self->LoadSchemeFromFileEx(0, fileName, tag);
}

// @decomp va=0x140522ef0 symbol=CSchemeManager_GetIScheme status=cleaned name=CSchemeManager::GetIScheme subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::CScheme* CSchemeManager_GetIScheme(vgui::CSchemeManager* self, vgui::HScheme scheme)
{
    if (scheme >= (u32)self->m_SchemeCount)
        return nullptr;
    return self->m_Schemes[(int)scheme];
}

// @decomp va=0x140523600 symbol=CSchemeManager_GetProportionalScaledValue status=cleaned name=CSchemeManager::GetProportionalScaledValue subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CSchemeManager_GetProportionalScaledValue(vgui::CSchemeManager* self, int normalizedValue)
{
    return (int)roundf(self->GetProportionalScaledValueFloat((float)normalizedValue));
}

// @decomp va=0x140523830 symbol=CSchemeManager_GetProportionalScaledValueEx status=cleaned name=CSchemeManager::GetProportionalScaledValueEx subsys=vgui_and_input
extern "C" DECOMP_NOINLINE int CSchemeManager_GetProportionalScaledValueEx(vgui::CSchemeManager* self, vgui::HScheme scheme, int normalizedValue)
{
    vgui::CScheme* pScheme = self->GetIScheme(scheme);
    if (!pScheme)
        return self->GetProportionalScaledValue(normalizedValue);
    return CSchemeManager_GetProportionalScaledValueInternal(self, pScheme, normalizedValue);
}

// @decomp va=0x140522e90 symbol=CSchemeManager_ReloadFonts status=cleaned name=CSchemeManager::ReloadFonts subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CSchemeManager_ReloadFonts(vgui::CSchemeManager* self, int mode)
{
    for (int i = 1; i < self->m_SchemeCount; i++)
    {
        self->m_Schemes[i]->ReloadFontGlyphs(mode);
    }
}

// @decomp va=0x140524500 symbol=CScheme_GetResourceString status=cleaned name=CScheme::GetResourceString subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* CScheme_GetResourceString(vgui::CScheme* self, const char* stringName)
{
    return KeyValues_GetString(self->m_pData, stringName, "");
}

// @decomp va=0x1405277f0 symbol=CScheme_GetInheritableProperties status=cleaned name=CScheme::GetInheritableProperties subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::KeyValues* CScheme_GetInheritableProperties(vgui::CScheme* self, const char* name)
{
    if (!self->m_pInheritable)
        return nullptr;
    return KeyValues_FindKey(self->m_pInheritable, name, false);
}

// @decomp va=0x140526cd0 symbol=CScheme_GetBorder status=cleaned name=CScheme::GetBorder subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::IBorder* CScheme_GetBorder(vgui::CScheme* self, const char* borderName)
{
    int symbol = reinterpret_cast<vgui::IKeyValuesSystem*>(g_KeyValuesSystem)->GetSymbolForString(borderName, true);
    for (int i = 0; i < self->m_BorderCount; i++)
    {
        if (self->m_BorderMemory[i].borderSymbol == symbol)
            return self->m_BorderMemory[i].border;
    }
    return self->m_pBaseBorder;
}

// @decomp va=0x140526f20 symbol=CScheme_GetMungedFontName status=cleaned name=CScheme::GetMungedFontName subsys=vgui_and_input
extern "C" DECOMP_NOINLINE const char* CScheme_GetMungedFontName(vgui::CScheme* self, const char* fontName, const char* scheme, bool proportional)
{
    (void)self;
    static char mungeBuffer[64];
    if (scheme)
    {
        V_snprintf(mungeBuffer, sizeof(mungeBuffer), "%s%s-%s", fontName, scheme, proportional ? "p" : "no");
    }
    else
    {
        V_snprintf(mungeBuffer, sizeof(mungeBuffer), "%s-%s", fontName, proportional ? "p" : "no");
    }
    return mungeBuffer;
}

// @decomp va=0x140526fa0 symbol=CScheme_GetColor status=cleaned name=CScheme::GetColor subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::Color* CScheme_GetColor(vgui::CScheme* self, vgui::Color* out, const char* colorName, vgui::Color defaultColor)
{
    const char* pchT = CScheme_LookupSchemeSetting(self, colorName);
    if (!pchT)
    {
        *out = defaultColor;
        return out;
    }

    int r, g, b, a = 0;
    if (sscanf_impl(pchT, "%d %d %d %d", &r, &g, &b, &a) >= 3)
    {
        out->r = (u8)r;
        out->g = (u8)g;
        out->b = (u8)b;
        out->a = (u8)a;
        return out;
    }

    *out = defaultColor;
    return out;
}
