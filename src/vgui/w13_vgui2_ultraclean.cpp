// Ultra-clean low-call VGUI, Menu, TextImage, VPanel, and TextureDictionary helpers.

#include <stdint.h>
#include <string.h>

extern "C" int MultiByteToWideChar_Import(uint32_t cp, uint32_t flags, const char* src, int cchSrc, wchar_t* dst, int cchDst);

struct ILocalizeUC
{
    void** vtable;
    int FindIndex(const char* name)
    {
        typedef int (*Fn)(ILocalizeUC*, const char*);
        return (*(Fn*)((uint8_t*)vtable + 0x78))(this, name);
    }
    const char* GetNameByIndex(int idx)
    {
        typedef const char* (*Fn)(ILocalizeUC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0xa0))(this, idx);
    }
    const wchar_t* GetValueByIndex(int idx)
    {
        typedef const wchar_t* (*Fn)(ILocalizeUC*, int);
        return (*(Fn*)((uint8_t*)vtable + 0xa8))(this, idx);
    }
};

extern "C" ILocalizeUC* g_pLocalizeUC;

struct TreeNodeCountUC
{
    uint8_t pad000[0x290];
    TreeNodeCountUC** m_pChildren; // +0x290
    uint8_t pad298[0x10];
    int32_t m_nChildCount;         // +0x2a8
    uint8_t pad2ac[4];
    uint8_t m_bExpanded;           // +0x2b0
};

struct MenuItemColorUC
{
    void** vtable;
    void SetBgColor(int col)
    {
        typedef void (*Fn)(MenuItemColorUC*, int);
        (*(Fn*)((uint8_t*)vtable + 0x210))(this, col);
    }
    void SetFgColor(int col)
    {
        typedef void (*Fn)(MenuItemColorUC*, int);
        (*(Fn*)((uint8_t*)vtable + 0x218))(this, col);
    }
};

struct MenuItemObjUC
{
    uint8_t pad000[0x470];
    MenuItemColorUC* m_pSubPanel; // +0x470
};

struct MenuItemVisUC
{
    void** vtable;
    bool IsVisible()
    {
        typedef bool (*Fn)(MenuItemVisUC*);
        return (*(Fn*)((uint8_t*)vtable + 0x138))(this);
    }
};

struct MenuSlotUC
{
    MenuItemObjUC* m_pItem;
    uint32_t pad08;
    int32_t m_iNext;
};

struct MenuUC
{
    uint8_t pad000[0xe0];
    int32_t m_FgColor;     // +0x0e0
    int32_t m_BgColor;     // +0x0e4
    uint8_t pad0e8[0x1b0];
    MenuSlotUC* m_pSlots;  // +0x298
    uint8_t pad2a0[0x10];
    int32_t m_iHead;       // +0x2b0
    uint8_t pad2b4[0x3c];
    int32_t* m_pSorted;    // +0x2f0
    uint8_t pad2f8[0x10];
    int32_t m_nSorted;     // +0x308
};

struct PanelListNodeUC
{
    uint8_t pad00[0x28];
    struct ParentUC* m_pParent; // +0x28
    uint8_t pad30[0x78];
    PanelListNodeUC* m_pPrev;   // +0xa8
    PanelListNodeUC* m_pNext;   // +0xb0
    uint8_t padb8[0x14];
    uint8_t m_bLinkedA;         // +0xcc
    uint8_t m_bLinkedB;         // +0xcd
};

struct ParentUC
{
    uint8_t pad00[0xb8];
    PanelListNodeUC* m_pHeadA;  // +0xb8
    PanelListNodeUC* m_pHeadB;  // +0xc0
    int32_t m_nCountA;          // +0xc8
};

struct TexEntryUC
{
    uint8_t pad00[0x20];
    uint32_t m_iCRC;      // +0x20
    uint8_t pad24[0x26];
    uint16_t m_iNext;     // +0x4a
    uint8_t pad4c[0x04];
};

struct CTextureDictUC
{
    void** vtable;
    TexEntryUC* m_pEntries; // +0x08
    uint8_t pad10[0x10];
    uint16_t m_iHead;       // +0x20
};

extern "C" uint64_t HashStr_AlignedUC(const char* s);
extern "C" uint64_t HashStr_UnalignedUC(const char* s);

// @decomp va=0x14053a490 symbol=CTextureDictionary_FindTextureId status=cleaned name=CTextureDictionary::FindTextureId subsys=vgui_and_input
extern "C" int CTextureDictionary_FindTextureId(CTextureDictUC* self, const char* name)
{
    uint64_t (*hashFn)(const char*) = (((uintptr_t)name & 3) != 0) ? HashStr_UnalignedUC : HashStr_AlignedUC;
    uint32_t crc = (uint32_t)hashFn(name);
    for (int i = self->m_iHead; i != 0xffff; i = self->m_pEntries[i].m_iNext)
    {
        if (self->m_pEntries[i].m_iCRC == crc)
            return i;
    }
    return -1;
}

struct IMemAllocUC
{
    void** vtable;
    void Free(void* p)
    {
        typedef void (*Fn)(IMemAllocUC*, void*);
        (*(Fn*)((uint8_t*)vtable + 0x28))(this, p);
    }
};

extern "C" IMemAllocUC* g_pMemAllocUC;
extern "C" IMemAllocUC* CreateGlobalMemAllocUC();

struct FontRegenUC
{
    void* vtable;
    void* m_pBuffer; // +0x08
};

// @decomp va=0x140539550 symbol=CFontTextureRegen_Release status=cleaned name=CFontTextureRegen::Release subsys=vgui_and_input
extern "C" void CFontTextureRegen_Release(FontRegenUC* self)
{
    void* buf = self->m_pBuffer;
    if (buf)
    {
        IMemAllocUC* alloc = g_pMemAllocUC;
        if (!alloc)
        {
            alloc = CreateGlobalMemAllocUC();
            g_pMemAllocUC = alloc;
        }
        alloc->Free(buf);
        self->m_pBuffer = nullptr;
    }
}
