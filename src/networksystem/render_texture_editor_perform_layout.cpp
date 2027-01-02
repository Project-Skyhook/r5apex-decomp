// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

struct KeyValues;

struct IVPanel
{
    struct VTable
    {
        void* (*GetVPanel)(IVPanel*, void*);
        void* pad_08;
        void (*SetPos)(IVPanel*, void*, int, int);
        void (*GetPos)(IVPanel*, void*, int&, int&);
        void* pad_20[7];
        void (*SetSize)(IVPanel*, void*, int, int);
        void (*GetSize)(IVPanel*, void*, int&, int&);
    }* vtable;
};

struct IBaseFileSystem
{
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual void slot_05() = 0;
    virtual void slot_06() = 0;
    virtual void slot_07() = 0;
    virtual void slot_08() = 0;
    virtual void slot_09() = 0;
    virtual void slot_10() = 0;
    virtual void slot_11() = 0;
    virtual void slot_12() = 0;
    virtual void slot_13() = 0;
    virtual void slot_14() = 0;
    virtual void slot_15() = 0;
    virtual void slot_16() = 0;
    virtual void* RelativePathToFullPath(const char* pFileName, const char* pPathID, char* pLocalPath, size_t nMaxLen, int pathFilter, void* pPathType) = 0;
};

extern "C" IVPanel* g_pVGuiPanel_14D40B358;
extern "C" IBaseFileSystem* g_pFullFileSystem_14171A598;

struct CRenderTextureEditorPanel
{
    struct VTable
    {
        void* (*GetVPanel)(CRenderTextureEditorPanel*);
        void* reserved08[37];
        void (*SetVisible)(CRenderTextureEditorPanel*, bool);
        void* reserved138[23];
        void (*SetSelected)(CRenderTextureEditorPanel*, bool);
    }* vtable;

    FORCEINLINE void SetVisible(bool bVisible)
    {
        vtable->SetVisible(this, bVisible);
    }
    FORCEINLINE void SetSelected(bool bSelected)
    {
        vtable->SetSelected(this, bSelected);
    }
    FORCEINLINE void SetPos(int x, int y)
    {
        auto* p = g_pVGuiPanel_14D40B358;
        p->vtable->SetPos(p, vtable->GetVPanel(this), x, y);
    }
    FORCEINLINE void GetPos(int& x, int& y)
    {
        auto* p = g_pVGuiPanel_14D40B358;
        p->vtable->GetPos(p, vtable->GetVPanel(this), x, y);
    }
    FORCEINLINE void SetSize(int w, int h)
    {
        auto* p = g_pVGuiPanel_14D40B358;
        p->vtable->SetSize(p, vtable->GetVPanel(this), w, h);
    }
    FORCEINLINE int GetTall()
    {
        auto* p = g_pVGuiPanel_14D40B358;
        int w, h;
        p->vtable->GetSize(p, vtable->GetVPanel(this), w, h);
        return h;
    }
    FORCEINLINE int GetWide()
    {
        auto* p = g_pVGuiPanel_14D40B358;
        int w, h;
        p->vtable->GetSize(p, vtable->GetVPanel(this), w, h);
        return w;
    }
    FORCEINLINE void SetWide(int width)
    {
        auto* p = g_pVGuiPanel_14D40B358;
        p->vtable->SetSize(p, vtable->GetVPanel(this), width, GetTall());
    }
};

struct CRenderTextureEditor : CRenderTextureEditorPanel
{
    u8 pad_08[0x3b8 - 0x08];
    CRenderTextureEditorPanel* m_pList;
    CRenderTextureEditorPanel* m_pTexPreview;
    CRenderTextureEditorPanel* m_pMipBtn;
    CRenderTextureEditorPanel* m_pCancelBtn;
    CRenderTextureEditorPanel* m_pOkBtn;
    CRenderTextureEditorPanel* m_pSpecialLabel;
    CRenderTextureEditorPanel* m_pSpecialTex;
    CRenderTextureEditorPanel* m_pSpecialBtn;
    CRenderTextureEditorPanel* m_pRevertBtn;
    KeyValues* m_pKeyValues;
    u8 pad_408[0x70];
    int m_nMipCount;
};

struct KVNode
{
    u8 pad_0[8];
    const char* m_sValue;
    const wchar_t* m_wsValue;
    union { int m_iValue; float m_flValue; };
    u8 pad_1c[0xc];
    s8 m_iDataType;
};

extern "C" void Frame_PerformLayout_1404A5900(void* self);
extern "C" void* memset_14119FFD0(void*, int, size_t);
extern "C" int V_snprintf_14047CBE0(char*, int, const char*, ...);
extern "C" const char* KV_GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KVNode* KV_FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int atoi_1411ADD80(const char*);
extern "C" int wtoi_1411ADD54(const wchar_t*);
extern "C" const char g_EmptyString_141324120[];

// @decomp va=0x1402c6d00 symbol=CRenderTextureEditor_PerformLayout status=cleaned name=CRenderTextureEditor::vfunc_139 subsys=network
extern "C" DECOMP_NOINLINE void CRenderTextureEditor_PerformLayout(CRenderTextureEditor* self)
{
    Frame_PerformLayout_1404A5900(self);

    self->SetSize(590, 760);

    self->m_pList->SetPos(10, 662);
    self->m_pList->SetSize(570, 90);

    self->m_pTexPreview->SetPos(520, 20);
    self->m_pTexPreview->SetWide(50);

    self->m_pMipBtn->SetPos(455, 20);
    self->m_pMipBtn->SetWide(60);

    self->m_pMipBtn->SetVisible(self->m_nMipCount > 0);
    self->m_pTexPreview->SetVisible(false);
    self->m_pSpecialLabel->SetVisible(false);
    self->m_pSpecialTex->SetVisible(false);
    self->m_pSpecialBtn->SetVisible(false);

    KeyValues* pKV = self->m_pKeyValues;
    if (pKV)
    {
        char fullPath[256];
        char vtfPath[256];
        memset_14119FFD0(fullPath, 0, sizeof(fullPath));
        memset_14119FFD0(vtfPath, 0, sizeof(vtfPath));
        V_snprintf_14047CBE0(vtfPath, 255, "materials/%s.vtf",
            KV_GetString_140474AE0(pKV, "Name", g_EmptyString_141324120));

        if (g_pFullFileSystem_14171A598->RelativePathToFullPath(vtfPath, "game", fullPath, 255, 0, nullptr))
        {
            self->m_pTexPreview->SetVisible(true);
        }

        KVNode* pSpecial = KV_FindKey_1404744E0(self->m_pKeyValues, "SpecialTx", false);
        int bNoSpecial = 0;
        if (pSpecial)
        {
            switch (pSpecial->m_iDataType)
            {
            case 1:
                bNoSpecial = atoi_1411ADD80(pSpecial->m_sValue);
                break;
            case 3:
                bNoSpecial = _mm_cvttss_si32(_mm_set_ss(pSpecial->m_flValue));
                break;
            case 5:
                bNoSpecial = wtoi_1411ADD54(pSpecial->m_wsValue);
                break;
            case 7:
                bNoSpecial = 0;
                break;
            default:
                bNoSpecial = pSpecial->m_iValue;
                break;
            }
        }
        if (!bNoSpecial)
        {
            self->m_pSpecialLabel->SetVisible(true);
            self->m_pSpecialTex->SetVisible(true);
            self->m_pSpecialLabel->SetSelected(false);
            self->m_pSpecialTex->SetSelected(false);

            int x, y;
            self->m_pTexPreview->GetPos(x, y);
            self->m_pSpecialLabel->SetPos(x, y + self->m_pTexPreview->GetTall() + 1);
            self->m_pSpecialLabel->SetWide(self->m_pTexPreview->GetWide() / 2);

            self->m_pSpecialTex->SetPos(x + self->m_pSpecialLabel->GetWide() + 1, y + self->m_pTexPreview->GetTall() + 1);
            self->m_pSpecialTex->SetWide(self->m_pTexPreview->GetWide() - self->m_pSpecialLabel->GetWide() - 1);

            self->m_pSpecialBtn->SetPos(x - 81, y + self->m_pTexPreview->GetTall() + 1);
            self->m_pSpecialBtn->SetWide(80);
        }
    }

    {
    int x, y;
    self->m_pTexPreview->GetPos(x, y);
    y += self->m_pTexPreview->GetTall() * 2 + 2;
    x += self->m_pTexPreview->GetWide() - 80;

    self->m_pOkBtn->SetPos(x, y);
    self->m_pOkBtn->SetWide(80);

    x -= 85;
    self->m_pCancelBtn->SetPos(x, y);
    self->m_pCancelBtn->SetWide(80);

    x -= 100;
    self->m_pRevertBtn->SetPos(x, y);
    self->m_pRevertBtn->SetWide(95);
    }
}
