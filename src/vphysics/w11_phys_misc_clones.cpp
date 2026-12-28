// Side A vphysics: RB-tree lookup and surface font position query

#include "tier0/platform.h"

namespace PhysTreeFindW11
{
    struct Node
    {
        u16 left, right, parent, color;
        int item;
        u32 pad[2];
    };
    struct Tree
    {
        bool (*less)(const int&, const int&);
        Node* nodes;
        u8 capacity;
        u8 pad[15];
        u16 root;
    };
    extern "C" Node* TreeLinks_14054c540(Tree*, u16);
}

// @decomp va=0x140549e60 symbol=PhysTree_Find_140549e60 status=cleaned name=sub_140549e60 subsys=physics
extern "C" DECOMP_NOINLINE u16 PhysTree_Find_140549e60(PhysTreeFindW11::Tree* self, const int& key)
{
    u16 i = self->root;
    while (i != 0xffff)
    {
        if (self->less(key, self->nodes[i].item))
            i = PhysTreeFindW11::TreeLinks_14054c540(self, i)->left;
        else if (self->less(self->nodes[i].item, key))
            i = PhysTreeFindW11::TreeLinks_14054c540(self, i)->right;
        else
            break;
    }
    return i;
}

struct FontLookupKeyW11
{
    u32 a;
    u32 b;
    u32 c;
};

struct FontHandleEntryW11
{
    u8 pad00[0x0c];
    int m_nX;
    int m_nY;
};

struct CMatSystemSurfaceW11
{
    u8 pad00[0x10298];
    u8 m_FontTable[8];
    FontHandleEntryW11* m_pFontEntries; // +0x102a0
};

extern "C" u16 FontLookup_140549e60(void* pTable, const FontLookupKeyW11* pKey);

// @decomp va=0x140549930 symbol=CMatSystemSurface_GetFontPos_549930 status=cleaned name=CMatSystemSurface::vfunc_171 subsys=physics
extern "C" DECOMP_NOINLINE void CMatSystemSurface_GetFontPos_549930(CMatSystemSurfaceW11* self, u32 font, int& outX, int& outY)
{
    FontLookupKeyW11 key;
    key.a = font;
    key.b = 0;
    key.c = 0;
    u32 idx = FontLookup_140549e60(self->m_FontTable, &key);
    if (idx == 0xffffu)
    {
        outY = 0;
        outX = 0;
        return;
    }
    FontHandleEntryW11* entry = &self->m_pFontEntries[idx];
    outX = entry->m_nX;
    outY = entry->m_nY;
}
