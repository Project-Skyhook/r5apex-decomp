#include "tier0/platform.h"

namespace vgui
{

struct IMaterialTD;

struct RectSubTex
{
    int x;
    int y;
    int width;
    int height;
};

class ITextureTD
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
    virtual void Download(RectSubTex* pRect, int nAdditionalCreationFlags, int nUnused) = 0; // 0x88
};

struct TextureEntry
{
    float m_s0;                        // 0x00
    float m_t0;                        // 0x04
    float m_s1;                        // 0x08
    float m_t1;                        // 0x0C
    IMaterialTD* m_pMaterial;          // 0x10
    ITextureTD* m_pTexture;            // 0x18
    u32 m_nCRC;                        // 0x20
    int m_nWide;                       // 0x24
    int m_nTall;                       // 0x28
    int m_nActualWide;                 // 0x2C
    int m_nActualTall;                 // 0x30
    int m_nTextureID;                  // 0x34
    u32 m_nFlags;                      // 0x38
    u32 m_pad3C;                       // 0x3C
    void* m_pRegenerator;              // 0x40
    u16 m_Previous;                    // 0x48
    u16 m_Next;                        // 0x4A
    u32 m_pad4C;                       // 0x4C
};                                     // sizeof == 0x50

struct TextureList
{
    TextureEntry* m_pMemory;           // 0x00
    u16 m_nAllocationCount;            // 0x08
    u16 m_pad0A;                       // 0x0A
    u8 m_pad0C[0x0C];                  // 0x0C..0x17
    u16 m_Head;                        // 0x18
    u16 m_Tail;                        // 0x1A
    u16 m_FirstFree;                   // 0x1C
    u16 m_ElementCount;                // 0x1E
    u16 m_NumAlloced;                  // 0x20
    u16 m_MaxElement;                  // 0x22
};

class CTextureDictionary
{
public:
    virtual void pad_00() = 0;
    virtual void pad_01() = 0;
    virtual void pad_02() = 0;
    virtual bool IsValidId(int id) = 0;                                        // 0x18
    virtual void pad_04() = 0;
    virtual void pad_05() = 0;
    virtual void pad_06() = 0;
    virtual void pad_07() = 0;
    virtual void pad_08() = 0;
    virtual void pad_09() = 0;
    virtual void pad_10() = 0;
    virtual void SetTextureRGBAEx(int id, const char* rgba, int wide, int tall, int imageFormat, int unk) = 0; // 0x58
    virtual void pad_12() = 0;
    virtual void pad_13() = 0;
    virtual void UpdateSubTextureRGBAEx(int id, int drawX, int drawY, const unsigned char* rgba, int subWide, int subTall, int imageFormat, int unk) = 0; // 0x70

    TextureList m_Textures;            // 0x08
};

extern "C"
{
extern void TextureEntry_BindMaterial(TextureEntry* entry, IMaterialTD* pMat);
extern void TextureEntry_Release(TextureEntry* entry);
extern void TextureEntry_SetRGBA(TextureEntry* entry, const char* rgba, int wide, int tall, int imageFormat, int unk);
extern void TextureEntry_UpdateSubRGBA(TextureEntry* entry, int drawX, int drawY, const unsigned char* rgba, int subWide, int subTall, int imageFormat);
extern void TextureList_Unlink(TextureList* list, u16 elem);
extern void ProceduralRegen_SetSubTexture(void* regen, RectSubTex* pSubRect, const unsigned char* rgba, RectSubTex* pFullRect, int imageFormat);
}

} // namespace vgui

// @decomp va=0x14053a330 symbol=CTextureDictionary_GetTextureMaterial status=cleaned name=CTextureDictionary::GetTextureMaterial subsys=vgui_and_input
extern "C" DECOMP_NOINLINE vgui::IMaterialTD* CTextureDictionary_GetTextureMaterial(vgui::CTextureDictionary* self, int id)
{
    if (!self->IsValidId(id))
        return nullptr;
    return self->m_Textures.m_pMemory[(u16)id].m_pMaterial;
}

// @decomp va=0x14053a1c0 symbol=CTextureDictionary_BindTextureToMaterial status=cleaned name=CTextureDictionary::BindTextureToMaterial subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CTextureDictionary_BindTextureToMaterial(vgui::CTextureDictionary* self, int id, vgui::IMaterialTD* pMat)
{
    if (self->IsValidId(id))
        vgui::TextureEntry_BindMaterial(&self->m_Textures.m_pMemory[(u16)id], pMat);
}

// @decomp va=0x14053a380 symbol=CTextureDictionary_GetTextureSize status=cleaned name=CTextureDictionary::GetTextureSize subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CTextureDictionary_GetTextureSize(vgui::CTextureDictionary* self, int id, int& wide, int& tall)
{
    if (!self->IsValidId(id))
    {
        tall = 0;
        wide = 0;
        return;
    }
    wide = self->m_Textures.m_pMemory[(u16)id].m_nWide;
    tall = self->m_Textures.m_pMemory[(u16)id].m_nTall;
}

// @decomp va=0x140539d40 symbol=CTextureDictionary_DestroyTextureById status=cleaned name=CTextureDictionary::DestroyTextureById subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CTextureDictionary_DestroyTextureById(vgui::CTextureDictionary* self, int id)
{
    if (id == -1)
        return;

    vgui::TextureList* list = &self->m_Textures;
    u16 idx = (u16)id;
    if (idx >= list->m_nAllocationCount || idx > list->m_MaxElement)
        return;
    if (list->m_pMemory[idx].m_Previous == idx)
        return;

    vgui::TextureList_Unlink(list, idx);
    vgui::TextureEntry* entry = &list->m_pMemory[idx];
    vgui::TextureEntry_Release(entry);
    entry->m_Next = list->m_FirstFree;
    list->m_FirstFree = idx;
}

// @decomp va=0x140539ec0 symbol=CTextureDictionary_SetTextureRGBAEx status=cleaned name=CTextureDictionary::SetTextureRGBAEx subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CTextureDictionary_SetTextureRGBAEx(vgui::CTextureDictionary* self, int id, const char* rgba, int wide, int tall, int imageFormat, int unk)
{
    if (self->IsValidId(id))
    {
        vgui::TextureEntry_SetRGBA(&self->m_Textures.m_pMemory[(u16)id], rgba, wide, tall, imageFormat, unk);
    }
}

// @decomp va=0x140539f70 symbol=CTextureDictionary_UpdateSubTextureRGBAEx status=cleaned name=CTextureDictionary::UpdateSubTextureRGBAEx subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CTextureDictionary_UpdateSubTextureRGBAEx(vgui::CTextureDictionary* self, int id, int drawX, int drawY, const unsigned char* rgba, int subWide, int subTall, int imageFormat)
{
    if (self->IsValidId(id))
    {
        vgui::TextureEntry_UpdateSubRGBA(&self->m_Textures.m_pMemory[(u16)id], drawX, drawY, rgba, subWide, subTall, imageFormat);
    }
}
