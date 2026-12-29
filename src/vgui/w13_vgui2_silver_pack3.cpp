// Silver-tier CVGui, Menu, CVGuiTree, and SectionedListPanel methods.

#include <stdint.h>
#include <string.h>

struct IKeyValuesSystemSP3
{
    void** vtable;
    void* AllocKeyValuesMemory(int size)
    {
        typedef void* (*Fn)(IKeyValuesSystemSP3*, int);
        return (*(Fn*)((uint8_t*)vtable + 0x08))(this, size);
    }
};

extern "C" IKeyValuesSystemSP3 g_KeyValuesSystem;

struct MenuCursorSP3
{
    void** vtable;
    uint8_t pad008[0x354];
    int32_t m_iHovered; // +0x35c

    void Repaint(int a)
    {
        typedef void (*Fn)(MenuCursorSP3*, int);
        (*(Fn*)((uint8_t*)vtable + 0x78))(this, a);
    }
    void InvalidateLayout(int a, int b)
    {
        typedef void (*Fn)(MenuCursorSP3*, int, int);
        (*(Fn*)((uint8_t*)vtable + 0x240))(this, a, b);
    }
};

extern "C" void* KeyValues_CtorInt2(void* kv, const char* name, const char* k1, int v1, const char* k2, int v2);
extern "C" void Panel_PostActionSignalSP3(MenuCursorSP3* self, void* kv);

// @decomp va=0x140510b60 symbol=Menu_OnCursorMoved status=cleaned name=vgui::Menu::OnCursorMoved subsys=vgui_and_input
extern "C" void Menu_OnCursorMoved(MenuCursorSP3* self, int x, int y)
{
    self->m_iHovered = 0;
    void* mem = g_KeyValuesSystem.AllocKeyValuesMemory(0x50);
    void* kv = mem ? KeyValues_CtorInt2(mem, "OnCursorMoved", "x", x, "y", y) : nullptr;
    Panel_PostActionSignalSP3(self, kv);
    self->Repaint(0);
    self->InvalidateLayout(0, 0);
}

struct TickSignalEntry
{
    void* m_pPanel;
    uint8_t pad08[0x48];
};

struct CVGuiTickSP3
{
    uint8_t pad00[0x68];
    TickSignalEntry** m_pSignals; // +0x68
    uint8_t pad70[0x10];
    int32_t m_nSignalCount;       // +0x80
};

extern "C" void operator_delete_sized_sp3(void* p, size_t sz);

struct UtlLLNode8
{
    int32_t m_iValue;
    uint16_t m_iPrev;
    uint16_t m_iNext;
};

struct UtlLL8
{
    UtlLLNode8* m_pMemory; // +0x00
    uint8_t pad08[0x10];
    uint16_t m_iHead;      // +0x18
    uint16_t m_iTail;      // +0x1a
    uint16_t pad1c;
    uint16_t m_iCount;     // +0x1e
};

struct UtlLLNode16
{
    void* m_pValue;
    uint16_t m_iPrev;
    uint16_t m_iNext;
    uint32_t pad0c;
};

struct UtlLL16
{
    UtlLLNode16* m_pMemory; // +0x00
    uint8_t pad08[0x10];
    uint16_t m_iHead;       // +0x18
    uint16_t m_iTail;       // +0x1a
    uint16_t pad1c;
    uint16_t m_iCount;      // +0x1e
};

struct IInputVGuiSP3
{
    void** vtable;
    int CreateContext()
    {
        typedef int (*Fn)(IInputVGuiSP3*);
        return (*(Fn*)((uint8_t*)vtable + 0x2d0))(this);
    }
};

extern "C" IInputVGuiSP3 g_InputWin32;

struct CVGuiCtxSP3
{
    uint8_t pad00[0x88];
    UtlLL8 m_Contexts;    // +0x88
    uint8_t pad0a8[0xa0];
    UtlLL16 m_PreThink;   // +0x148
};

extern "C" uint16_t UtlLL8_AllocNode(UtlLL8* list);
extern "C" void UtlLL8_Unlink(UtlLL8* list, uint16_t idx);
extern "C" uint16_t UtlLL16_AllocNode(UtlLL16* list);
extern "C" void UtlLL16_Unlink(UtlLL16* list, uint16_t idx);

struct TreeNodeSP3
{
    uint8_t pad00[0x27c];
    int32_t m_iItemIndex;
};

struct UtlVecIntSP3
{
    int32_t* m_pMemory;        // +0x00
    int64_t m_nAllocationCount;// +0x08
    uint64_t pad10;            // +0x10
    int32_t m_Size;            // +0x18
};

struct CVGuiTreeSP3
{
    uint8_t pad000[0x2f0];
    TreeNodeSP3** m_pSelected; // +0x2f0
    uint8_t pad2f8[0x10];
    int32_t m_nSelectedCount;  // +0x308
};

extern "C" void UtlVecInt_EnsureCapacity(UtlVecIntSP3* vec, int64_t count);
extern "C" void UtlVecInt_GrowVector(UtlVecIntSP3* vec);

struct IPanelSP3
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void GetSize(void* vpanel, int* w, int* h); // 0x60
};

extern "C" IPanelSP3* g_pPanelSP3;

struct SectionedListSP3
{
    void** vtable;
    uint8_t pad008[0x350];
    int32_t m_iContentTall;  // +0x358
    uint8_t pad35c[0x15];
    uint8_t m_bNeedsLayout;  // +0x371

    void* GetVPanel()
    {
        typedef void* (*Fn)(SectionedListSP3*);
        return (*(Fn*)((uint8_t*)vtable + 0x00))(this);
    }
    bool IsLayoutInvalid()
    {
        typedef bool (*Fn)(SectionedListSP3*);
        return (*(Fn*)((uint8_t*)vtable + 0x2b8))(this);
    }
};

extern "C" void SectionedList_DoLayout(SectionedListSP3* self);
extern "C" void SectionedList_ComputeHeight(SectionedListSP3* self, int* pOutTall);

