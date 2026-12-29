// VGUI surface context helpers, ColorProperty setter, and panel scheme accessors (vgui_and_input).
#include "tier0/platform.h"
#include <string.h>

namespace AgW5lVguiCore
{

struct VObj { void** vtbl; };

struct Color32
{
    u8 r, g, b, a;
    Color32() {}
    Color32(u8 r_, u8 g_, u8 b_, u8 a_) : r(r_), g(g_), b(b_), a(a_) {}
};

struct PropDesc
{
    const char* name;
    u8          pad08[0x20];
    void*     (*GetTarget)(void* obj);
};

struct IScheme
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0;
    virtual Color32 GetColor(const char* name, Color32 defaultCol) = 0; // +0x28
};

struct ISchemeManager
{
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0;
    virtual IScheme* GetIScheme(u32 scheme) = 0; // +0x48
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;
    virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0; virtual void v4() = 0;
    virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0; virtual void v8() = 0;
    virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0; virtual void v16() = 0;
    virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0; virtual void v20() = 0;
    virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0; virtual void v24() = 0;
    virtual void v25() = 0;
    virtual u32 GetScheme() = 0; // +0xD0
};

struct MatSurf
{
    u8    pad00[0x50];
    void* m_pDefaultMat; // +0x50
    u8    pad58[0xCC];
    s32   m_nTexId;      // +0x124
};

struct SchemePanel
{
    void** vtbl;
    u8     pad08[0xFC];
    s32    m_nScheme; // +0x104
};

extern "C"
{
    extern VObj*           g_pMatSys_w5l;
    extern VObj*           g_pVGuiPanel_w5l;
    extern VObj*           g_pSchemeMgr_w5l;
    extern ISchemeManager* g_pSchemeMgrObj_w5l;
    extern VObj            g_TexMgr_w5l;
    extern u8              g_bSurfFlagA_w5l;
    extern u8              g_bSurfFlagB_w5l;

    const char* KV_GetString_140474AE0(void* kv, const char* name, const char* def);
    Color32*    KV_GetColor_140474EB0(void* kv, Color32* out, const char* name, const Color32& def);
    void        MatSurf_Draw_14053F670(MatSurf* self, void* a, void* b);
    void        MatSurf_Flush_140544790(MatSurf* self);
}

} // namespace AgW5lVguiCore

using namespace AgW5lVguiCore;

// @decomp va=0x14053f1b0 size=102 symbol=MatSysSurface_ResetClip_14053F1B0 status=cleaned name=sub_14053f1b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSysSurface_ResetClip_14053F1B0()
{
    g_bSurfFlagA_w5l = 0;
    struct CtxRef
    {
        VObj* p;
        CtxRef(VObj* x) : p(x) {}
        ~CtxRef()
        {
            void** v = p->vtbl;
            g_bSurfFlagB_w5l = 0;
            reinterpret_cast<void (*)(VObj*)>(v[0x08 / 8])(p);
        }
    };
    CtxRef ctx(reinterpret_cast<VObj* (*)(VObj*)>(g_pMatSys_w5l->vtbl[0x3F0 / 8])(g_pMatSys_w5l));
    reinterpret_cast<void (*)(VObj*, s32)>(ctx.p->vtbl[0x1C8 / 8])(ctx.p, 2);
    reinterpret_cast<void (*)(VObj*, s32)>(ctx.p->vtbl[0x1C8 / 8])(ctx.p, 0);
    reinterpret_cast<void (*)(VObj*, s32)>(ctx.p->vtbl[0x1C8 / 8])(ctx.p, 1);
}

// @decomp va=0x14053f8f0 size=156 symbol=CMatSystemSurface_vfunc125_14053F8F0 status=cleaned name=CMatSystemSurface::vfunc_125 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CMatSystemSurface_vfunc125_14053F8F0(MatSurf* self, void* a, void* b)
{
    void* mat = reinterpret_cast<void* (*)(VObj*, s32)>(g_TexMgr_w5l.vtbl[0x38 / 8])(&g_TexMgr_w5l, self->m_nTexId);
    if (!mat)
        mat = self->m_pDefaultMat;
    {
        struct CtxRef
        {
            VObj* p;
            CtxRef(VObj* x) : p(x) {}
            ~CtxRef() { reinterpret_cast<void (*)(VObj*)>(p->vtbl[0x08 / 8])(p); }
        };
        CtxRef ctx(reinterpret_cast<VObj* (*)(VObj*)>(g_pMatSys_w5l->vtbl[0x3F0 / 8])(g_pMatSys_w5l));
        reinterpret_cast<void (*)(VObj*, void*, s32)>(ctx.p->vtbl[0x98 / 8])(ctx.p, mat, 0);
    }
    MatSurf_Draw_14053F670(self, a, b);
}

// @decomp va=0x1404ceb70 size=187 symbol=ColorProperty_SetData_1404CEB70 status=cleaned name=sub_1404ceb70 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void ColorProperty_SetData_1404CEB70(void* self, PanelBase* obj, void* kv, PropDesc* prop)
{
    (void)self;
    ISchemeManager* sm = g_pSchemeMgrObj_w5l;
    IScheme* pScheme = sm->GetIScheme(obj->GetScheme());
    if (!pScheme)
        return;
    Color32* pCol = reinterpret_cast<Color32*>(prop->GetTarget(obj));
    const char* str = KV_GetString_140474AE0(kv, prop->name, "");
    if (str && *str)
    {
        Color32 def(0, 0, 0, 0);
        *pCol = pScheme->GetColor(str, def);
    }
    else
    {
        Color32 def(0, 0, 0, 0);
        Color32 tmp;
        *pCol = *KV_GetColor_140474EB0(kv, &tmp, prop->name, def);
    }
}

// @decomp va=0x140542090 size=97 symbol=MatSurf_SetTexture_140542090 status=cleaned name=sub_140542090 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void MatSurf_SetTexture_140542090(MatSurf* self, s32 texId)
{
    if (texId == self->m_nTexId)
        return;
    MatSurf_Flush_140544790(self);
    self->m_nTexId = texId;
    if (texId == -1)
    {
        struct CtxRef
        {
            VObj* p;
            CtxRef(VObj* x) : p(x) {}
            ~CtxRef() { reinterpret_cast<void (*)(VObj*)>(p->vtbl[0x08 / 8])(p); }
        };
        CtxRef ctx(reinterpret_cast<VObj* (*)(VObj*)>(g_pMatSys_w5l->vtbl[0x3F0 / 8])(g_pMatSys_w5l));
        reinterpret_cast<void (*)(VObj*, void*, s32)>(ctx.p->vtbl[0x98 / 8])(ctx.p, self->m_pDefaultMat, 0);
    }
}

// @decomp va=0x1404c50b0 size=121 symbol=Panel_GetScheme_1404C50B0 status=cleaned name=sub_1404c50b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 Panel_GetScheme_1404C50B0(SchemePanel* self)
{
    if (self->m_nScheme)
        return self->m_nScheme;
    void* parent = reinterpret_cast<void* (*)(SchemePanel*)>(self->vtbl[0x178 / 8])(self);
    if (parent)
    {
        VObj* mgr = g_pVGuiPanel_w5l;
        void** mvtbl = mgr->vtbl;
        void* p = reinterpret_cast<void* (*)(SchemePanel*)>(self->vtbl[0x178 / 8])(self);
        return reinterpret_cast<s32 (*)(VObj*, void*)>(mvtbl[0x180 / 8])(mgr, p);
    }
    VObj* sm = g_pSchemeMgr_w5l;
    return reinterpret_cast<s32 (*)(VObj*)>(sm->vtbl[0x20 / 8])(sm);
}

// @decomp va=0x1404c5130 size=105 symbol=Panel_SetSchemeName_1404C5130 status=cleaned name=sub_1404c5130 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void Panel_SetSchemeName_1404C5130(VObj* self, const char* tag)
{
    if (strlen(tag) && reinterpret_cast<s32 (*)(VObj*, const char*)>(g_pSchemeMgr_w5l->vtbl[0x28 / 8])(g_pSchemeMgr_w5l, tag))
    {
        void** svtbl = self->vtbl;
        s32 h = reinterpret_cast<s32 (*)(VObj*, const char*)>(g_pSchemeMgr_w5l->vtbl[0x28 / 8])(g_pSchemeMgr_w5l, tag);
        reinterpret_cast<void (*)(VObj*, s32)>(svtbl[0x2D0 / 8])(self, h);
    }
}
