#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// VGUI BuildGroup property descriptors (Float, Int, Color, Bool, String, HFont, TextureId)
// ---------------------------------------------------------------------------

namespace W14Props
{

struct Color32
{
    u8 r, g, b, a;
    Color32() {}
    Color32(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct KeyValuesNode
{
    u8  pad_00[0x18];
    union
    {
        int   m_iValue;
        float m_flValue;
        Color32 m_Color;
    };                  // +0x18
    u8  pad_1c[0x0c];
    u8  m_iDataType;    // +0x28
};

struct PropDesc
{
    const char* name;                  // +0x00
    u8          pad_08[0x10];
    const char* defaultVal;            // +0x18
    u8          pad_20[0x08];
    void*     (*GetTarget)(void* obj); // +0x28
};

struct IScheme
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0;
    virtual u32 GetFont(const char* name, bool proportional) = 0;              // +0x18
    virtual const char* GetFontName(u32* font) = 0;                            // +0x20
    virtual Color32 GetColor(const char* name, Color32 defaultCol) = 0;        // +0x28
};

struct ISchemeManager
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0;
    virtual IScheme* GetIScheme(u32 scheme) = 0;                               // +0x48
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0; virtual void vf068() = 0;
    virtual void vf070() = 0; virtual void vf078() = 0;
    virtual int GetProportionalNormalizedValueEx(u32 scheme, int val) = 0;     // +0x80
};

struct ISurfaceTex
{
    virtual void vf000() = 0; virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0; virtual void vf0d0() = 0; virtual void vf0d8() = 0;
    virtual void vf0e0() = 0; virtual void vf0e8() = 0; virtual void vf0f0() = 0; virtual void vf0f8() = 0;
    virtual void vf100() = 0; virtual void vf108() = 0; virtual void vf110() = 0; virtual void vf118() = 0;
    virtual void vf120() = 0; virtual void vf128() = 0;
    virtual int DrawGetTextureId(const char* filename) = 0;                    // +0x130
    virtual bool DrawGetTextureFile(int id, char* filename, int maxlen) = 0;   // +0x138
    virtual void DrawSetTextureFile(int id, const char* filename, int hardwareFilter, bool forceReload) = 0; // +0x140
    virtual void vf148() = 0; virtual void vf150() = 0; virtual void vf158() = 0; virtual void vf160() = 0;
    virtual void vf168() = 0; virtual void vf170() = 0; virtual void vf178() = 0; virtual void vf180() = 0;
    virtual void vf188() = 0; virtual void vf190() = 0; virtual void vf198() = 0;
    virtual int CreateNewTextureID(bool procedural) = 0;                       // +0x1a0
};

struct PanelBase
{
    virtual u64 GetVPanel() = 0;                                               // +0x00
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0; virtual void vf038() = 0;
    virtual void vf040() = 0; virtual void vf048() = 0; virtual void vf050() = 0; virtual void vf058() = 0;
    virtual void vf060() = 0; virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0; virtual void vf098() = 0;
    virtual void vf0a0() = 0; virtual void vf0a8() = 0; virtual void vf0b0() = 0; virtual void vf0b8() = 0;
    virtual void vf0c0() = 0; virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                                               // +0xd0
    virtual bool IsProportional() = 0;                                         // +0xd8
};

} // namespace W14Props

using namespace W14Props;

extern "C"
{
    extern ISchemeManager* g_pSchemeManager_w14pr;
    extern ISurfaceTex* g_pSurface_w14pr;

    KeyValuesNode* w14pr_KV_FindKey(void* kv, const char* key, bool create);
    float w14pr_KV_GetFloat(void* kv, const char* key, float defaultVal);
    const char* w14pr_KV_GetString(void* kv, const char* key, const char* defaultVal);
    Color32 w14pr_KV_GetColor(void* kv, const char* key, const Color32& defaultVal);
    void w14pr_KV_SetString(KeyValuesNode* kv, const char* val);
    int w14pr_stricmp(const char* a, const char* b);
    int w14pr_atoi(const char* s);
    double w14pr_atof(const char* s);
}

// @decomp va=0x1404ce2c0 symbol=W14PR_Float_GetData status=matched name=CFloatProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_Float_GetData(void* self, void* obj, void* kv, PropDesc* prop)
{
    (void)self;
    float val = *reinterpret_cast<float*>(prop->GetTarget(obj));
    KeyValuesNode* k = w14pr_KV_FindKey(kv, prop->name, true);
    if (k)
    {
        k->m_flValue = val;
        k->m_iDataType = 3;
    }
}

// @decomp va=0x1404ce310 symbol=W14PR_Float_SetData status=matched name=CFloatProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_Float_SetData(void* self, void* obj, void* kv, PropDesc* prop)
{
    (void)self;
    float* pVal = reinterpret_cast<float*>(prop->GetTarget(obj));
    *pVal = w14pr_KV_GetFloat(kv, prop->name, 0.0f);
}

// @decomp va=0x1404ce360 symbol=W14PR_Float_InitFromDefault status=matched name=CFloatProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_Float_InitFromDefault(void* self, void* obj, PropDesc* prop)
{
    (void)self;
    float* pVal = reinterpret_cast<float*>(prop->GetTarget(obj));
    *pVal = (float)w14pr_atof(prop->defaultVal);
}

// @decomp va=0x1404ce560 symbol=W14PR_Int_GetData status=matched name=CIntProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_Int_GetData(void* self, void* obj, void* kv, PropDesc* prop)
{
    (void)self;
    int val = *reinterpret_cast<int*>(prop->GetTarget(obj));
    KeyValuesNode* k = w14pr_KV_FindKey(kv, prop->name, true);
    if (k)
    {
        k->m_iValue = val;
        k->m_iDataType = 2;
    }
}

// @decomp va=0x1404ce620 symbol=W14PR_PropInt_GetData status=matched name=CProportionalIntProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_PropInt_GetData(void* self, PanelBase* obj, void* kv, PropDesc* prop)
{
    (void)self;
    int val = *reinterpret_cast<int*>(prop->GetTarget(obj));
    ISchemeManager* sm = g_pSchemeManager_w14pr;
    int scaled = sm->GetProportionalNormalizedValueEx(obj->GetScheme(), val);
    KeyValuesNode* k = w14pr_KV_FindKey(kv, prop->name, true);
    if (k)
    {
        k->m_iValue = scaled;
        k->m_iDataType = 2;
    }
}

// @decomp va=0x1404cec30 symbol=W14PR_Color_InitFromDefault status=matched name=CColorProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_Color_InitFromDefault(void* self, PanelBase* obj, PropDesc* prop)
{
    (void)self;
    ISchemeManager* sm = g_pSchemeManager_w14pr;
    IScheme* pScheme = sm->GetIScheme(obj->GetScheme());
    if (!pScheme)
        return;

    Color32* pCol = reinterpret_cast<Color32*>(prop->GetTarget(obj));
    *pCol = pScheme->GetColor(prop->defaultVal, Color32(0, 0, 0, 0));
}

// @decomp va=0x1404cecc0 symbol=W14PR_Bool_GetData status=matched name=CBoolProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_Bool_GetData(void* self, void* obj, void* kv, PropDesc* prop)
{
    (void)self;
    int val = *reinterpret_cast<bool*>(prop->GetTarget(obj)) ? 1 : 0;
    KeyValuesNode* k = w14pr_KV_FindKey(kv, prop->name, true);
    if (k)
    {
        k->m_iValue = val;
        k->m_iDataType = 2;
    }
}

// @decomp va=0x1404cedc0 symbol=W14PR_String_GetData status=matched name=CStringProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_String_GetData(void* self, void* obj, void* kv, PropDesc* prop)
{
    (void)self;
    const char* s = reinterpret_cast<const char*>(prop->GetTarget(obj));
    KeyValuesNode* k = w14pr_KV_FindKey(kv, prop->name, true);
    if (k)
        w14pr_KV_SetString(k, s);
}

// @decomp va=0x1404cee70 symbol=W14PR_String_InitFromDefault status=matched name=CStringProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_String_InitFromDefault(void* self, void* obj, PropDesc* prop)
{
    (void)self;
    char* dst = reinterpret_cast<char*>(prop->GetTarget(obj));
    const char* src = prop->defaultVal;
    char c;
    do
    {
        c = *src++;
        *dst++ = c;
    } while (c);
}

// @decomp va=0x1404cf000 symbol=W14PR_HFont_InitFromDefault status=matched name=CHFontProperty::InitFromDefault subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_HFont_InitFromDefault(void* self, PanelBase* obj, PropDesc* prop)
{
    (void)self;
    ISchemeManager* sm = g_pSchemeManager_w14pr;
    IScheme* pScheme = sm->GetIScheme(obj->GetScheme());
    if (pScheme)
    {
        u32* pFont = reinterpret_cast<u32*>(prop->GetTarget(obj));
        const char* def = prop->defaultVal;
        *pFont = pScheme->GetFont(def, obj->IsProportional());
    }
}

// @decomp va=0x1404cf090 symbol=W14PR_TextureId_GetData status=matched name=CTextureIdProperty::GetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void W14PR_TextureId_GetData(void* self, void* obj, void* kv, PropDesc* prop)
{
    (void)self;
    char buf[512];
    int id = *reinterpret_cast<int*>(prop->GetTarget(obj));
    if (id != -1 && g_pSurface_w14pr->DrawGetTextureFile(id, buf, sizeof(buf)))
    {
        KeyValuesNode* k = w14pr_KV_FindKey(kv, prop->name, true);
        if (k)
            w14pr_KV_SetString(k, buf);
    }
    else
    {
        KeyValuesNode* k = w14pr_KV_FindKey(kv, prop->name, true);
        if (k)
            w14pr_KV_SetString(k, "");
    }
}

