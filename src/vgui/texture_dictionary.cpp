// @decomp-ltcg
// CTextureDictionary creation and reset helpers.
#include "tier0/platform.h"

namespace TextureDictionary
{

struct TexEntry
{
    u64   m_pMaterial;  // +0x00
    float m_flU0;       // +0x08
    float m_flV0;       // +0x0C
    u64   m_pData10;    // +0x10
    u64   m_pData18;    // +0x18
    u64   m_pData20;    // +0x20
    u32   m_nData28;    // +0x28
    u32   pad2C;
    u32   pad30;
    s32   m_nId;        // +0x34
    u32   m_nFlags;     // +0x38
    u32   pad3C;
    u64   m_pData40;    // +0x40
    u16   m_nPrev;      // +0x48
    u16   m_nNext;      // +0x4A
    u32   pad4C;
};

struct TexList
{
    TexEntry* m_pMemory;    // +0x00
    u16       m_nAlloc;     // +0x08
    u8        pad0A[0x0E];
    u16       m_nHead;      // +0x18
    u16       m_nTail;      // +0x1A
    u16       m_nFirstFree; // +0x1C
    u16       m_nCount;     // +0x1E
    u16       pad20;
    u16       m_nMaxElem;   // +0x22
};

struct CTextureDictionary
{
    void**  vtbl;
    TexList m_Textures; // +0x08
};

static_assert(sizeof(TexEntry) == 0x50, "Texture entry size");
extern "C" u16 AllocListNode_14053A670(TexList*);

static DECOMP_NOINLINE void TexList_Unlink_14053A5C0(TexList* list, u16 elem)
{
    if (elem >= list->m_nAlloc || elem > list->m_nMaxElem)
        return;
    TexEntry* mem = list->m_pMemory;
    if (mem[elem].m_nPrev == elem)
        return;
    if (mem[elem].m_nPrev != 0xFFFF)
        mem[mem[elem].m_nPrev].m_nNext = mem[elem].m_nNext;
    else
        list->m_nHead = mem[elem].m_nNext;
    if (mem[elem].m_nNext != 0xFFFF)
        list->m_pMemory[mem[elem].m_nNext].m_nPrev = mem[elem].m_nPrev;
    else
        list->m_nTail = mem[elem].m_nPrev;
    mem[elem].m_nNext = elem;
    mem[elem].m_nPrev = elem;
    list->m_nCount--;
}

extern "C" void TexList_Purge_14053A500(TexList*);

static FORCEINLINE u16 AddTexEntry(TexList* list)
{
    u16 elem = AllocListNode_14053A670(list);
    u16 result = 0xFFFF;
    if (elem != 0xFFFF)
    {
        TexList_Unlink_14053A5C0(list, elem);
        TexEntry* mem = list->m_pMemory;
        TexEntry& node = mem[elem];
        node.m_nNext = 0xFFFF;
        u16 tail = list->m_nTail;
        node.m_nPrev = tail;
        list->m_nTail = elem;
        if (tail == 0xFFFF)
            list->m_nHead = elem;
        else
            list->m_pMemory[tail].m_nNext = elem;
        list->m_nCount++;

        result = elem;
        TexEntry& e = list->m_pMemory[elem];
        e.m_pData10 = 0;
        e.m_pData18 = 0;
        e.m_pData20 = 0;
        e.m_nData28 = 0;
        e.m_pMaterial = 0;
        e.m_flV0 = 1.0f;
        e.m_flU0 = 1.0f;
        e.m_nFlags = 0;
        e.m_pData40 = 0;
    }
    return result;
}

} // namespace TextureDictionary

using namespace TextureDictionary;

// @decomp va=0x140539c30 size=257 symbol=CTextureDictionary_CreateTextureID_140539C30 status=cleaned name=CTextureDictionary::CreateTextureID subsys=vgui_and_input
extern "C" DECOMP_NOINLINE s32 CTextureDictionary_CreateTextureID_140539C30(CTextureDictionary* self, bool procedural)
{
    u16 id = AddTexEntry(&self->m_Textures);
    s32 ret = id;
    TexEntry* e = &self->m_Textures.m_pMemory[id];
    e->m_nId = ret;
    if (procedural)
        e->m_nFlags |= 1u;
    else
        e->m_nFlags &= ~1u;
    return ret;
}

// @decomp va=0x140539db0 size=212 symbol=CTextureDictionary_Reset_140539DB0 status=cleaned name=CTextureDictionary::Reset subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void CTextureDictionary_Reset_140539DB0(CTextureDictionary* self)
{
    TexList_Purge_14053A500(&self->m_Textures);
    AddTexEntry(&self->m_Textures);
    self->m_Textures.m_pMemory[0].m_nId = 0;
}
