// @decomp-ltcg
// Source Engine: vgui::BuildModeDialog::SetCurrentObject populates property editor controls for the selected panel.

#include <intrin.h>
#include <cassert>
#include <cstddef>
#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include "tier1/utlvector.h"
#include "tier1/stricmp.h"

namespace
{
struct Allocator
{
    void* vtable;
};

struct PanelMgr
{
    void* vtable;
};

struct SchemeMgr
{
    void* vtable;
};

struct ClassMap { u8 pad[0x28]; ClassMap* base; void (*fn)(); };
struct AnimationMap { u8 pad[0x20]; AnimationMap* base; void (*fn)(); };
struct VariableMap { u8 pad[0x28]; VariableMap* base; u8 pad2[0x40]; void (*fn)(); };

struct Panel
{
    void* vtable;
    u8 pad008[0xf8 - 8];
    u8 flags;
};

struct ComboBox : Panel
{
    u8 reserved[0x770 - sizeof(Panel)];
    Panel* m_pMenu;        // 0x770
};

static_assert(sizeof(Panel) == 0x100, "Panel prefix");
static_assert(sizeof(ComboBox) == 0x778, "ComboBox menu prefix");

struct ListItemNode
{
    u8 pad00[0x10];
    int m_nPrev;           // 0x10
    int m_nNext;           // 0x14
};
static_assert(sizeof(ListItemNode) == 0x18, "ListItemNode size");

struct PanelListPanel
{
    void* vtable;          // 0x000
    u8 pad008[0x278];
    ListItemNode* m_pMem;  // 0x280
    u8 pad288[0x10];
    int m_Head;            // 0x298
    int m_Tail;            // 0x29c
    int m_FirstFree;       // 0x2a0
    int m_NumElements;     // 0x2a4
    int m_LastAlloc;       // 0x2a8
    int m_MaxUsed;         // 0x2ac
    u8 pad2b0[0x20];
    int m_n2D0;            // 0x2d0
    u8 pad2d4[4];
    Panel* m_pScrollbar;   // 0x2d8
};

struct PropertyEntry
{
    Panel* m_pLabel;       // 0x00
    Panel* m_pControl;     // 0x08
    Panel* m_pCombo;       // 0x10
    Panel* m_pButton;      // 0x18
    char m_szName[0x40];   // 0x20
    int m_nType;           // 0x60
};
static_assert(sizeof(PropertyEntry) == 0x68, "PropertyEntry size");

struct PropertyVector
{
    PropertyEntry* m_pMemory;  // 0x00
    s64 m_nAllocationCount;    // 0x08
    s64 m_nGrowSize;           // 0x10
    int m_Size;                // 0x18
    u8 pad1c[0xc];
    PanelListPanel* m_pList;   // 0x28
};

struct StatusLabel
{
    void* vtable;          // 0x000
    u8 pad008[0x280];
    void* m_pTextImage;    // 0x288
    u8 pad290[0x69];
    u8 m_b2F9;             // 0x2f9
    u8 m_b2FA;             // 0x2fa
    u8 m_b2FB;             // 0x2fb
    u8 m_b2FC;             // 0x2fc
};

struct BuildModeDialog
{
    void* vtable;               // 0x000
    u8 pad008[0x3c0];
    Panel* m_pCurrentObject;    // 0x3c8
    Panel* m_pResourceFile;     // 0x3d0
    StatusLabel* m_pStatus;     // 0x3d8
    Panel* m_pResourceLabel;    // 0x3e0
    u8 pad3e8[8];
    PropertyVector* m_pProps;   // 0x3f0
    u8 pad3f8[8];
    Panel* m_pBtn400;           // 0x400
    u8 pad408[8];
    Panel* m_pCheck410;         // 0x410
};

extern "C"
{
    extern Allocator* g_Global_14D40B538;
    extern PanelMgr* g_Global_14D40B358;
    extern SchemeMgr* g_Global_14D40B3A8;
    extern void* g_SmallTextEntryVTable_141370028[];
    extern char g_Global_16A28AC50[];
    extern bool g_SmallClass_1696CC680;
    extern bool g_SmallAnim_1696CC69C;
    extern bool g_SmallVar_1696CC6AF;

    Allocator* GetAllocator_140462930();
    int isalnum_1411BAC6C(int);
    void TextImage_SetText_1404FEE10(void*, const char*, u8, u8);
    Panel* Label_Ctor_1404AAA00(void*, BuildModeDialog*, const char*, const char*);
    Panel* Button_Ctor_140496FF0(void*, BuildModeDialog*, const char*, const char*, void*, void*);
    ComboBox* ComboBox_Ctor_14049B3C0(void*, BuildModeDialog*, const char*, int, bool);
    Panel* TextEntry_Ctor_1404EF2C0(void*, BuildModeDialog*, const char*);
    void Panel_SetTall_1404C8D80(Panel*, int);
    void* Classes_1404D4770();
    ClassMap* FindClass_1404D4190(void*, const char*);
    void* Anims_140489E10();
    AnimationMap* FindAnim_140489AF0(void*, const char*);
    void* Vars_1404D4800();
    VariableMap* FindVar_1404D4540(void*, const char*);
    void SmallTextEntry_GetClassName_140490280();
    char* strncpy_1411BD6D0(char*, const char*, size_t);
}

static FORCEINLINE s64 IdCarry64(s64 v)
{
    unsigned long long o;
    _addcarry_u64(0, static_cast<unsigned long long>(v), 0, &o);
    return static_cast<s64>(o);
}

static FORCEINLINE void** VT(void* p) { return *reinterpret_cast<void***>(p); }

static FORCEINLINE void* Alloc(size_t size)
{
    Allocator* a = g_Global_14D40B538;
    if (!a)
    {
        a = GetAllocator_140462930();
        g_Global_14D40B538 = a;
    }
    return reinterpret_cast<void* (*)(Allocator*, size_t)>(VT(a)[1])(a, size);
}

static FORCEINLINE u64 ClearProperties(PropertyVector* props)
{
    for (int i = 0; i < props->m_Size; ++i)
    {
        PropertyEntry& e = props->m_pMemory[i];
        if (e.m_pLabel)
            reinterpret_cast<void (*)(Panel*, int)>(VT(e.m_pLabel)[0x128 / 8])(e.m_pLabel, 1);
        if (e.m_pControl)
            reinterpret_cast<void (*)(Panel*, int)>(VT(e.m_pControl)[0x128 / 8])(e.m_pControl, 1);
        if (e.m_pButton)
            reinterpret_cast<void (*)(Panel*, int)>(VT(e.m_pButton)[0x128 / 8])(e.m_pButton, 1);
    }
    props->m_Size = 0;
    _WriteBarrier();

    PanelListPanel* list = props->m_pList;
    if (list->m_MaxUsed != -1)
    {
        int i = list->m_Head;
        while (i != -1)
        {
            ListItemNode& node = list->m_pMem[i];
            int next = node.m_nNext;
            _ReadBarrier();
            node.m_nPrev = i;
            node.m_nNext = (next == -1) ? list->m_FirstFree : next;
            i = next;
        }
        if (list->m_Head != -1)
            list->m_FirstFree = list->m_Head;
        list->m_Head = -1;
        list->m_Tail = -1;
        list->m_NumElements = 0;
    }
    list->m_n2D0 = 0;
    PanelListPanel* l2 = PointerOps::ThroughSimd(list);
    reinterpret_cast<void (*)(Panel*, int)>(VT(l2->m_pScrollbar)[0x778 / 8])(l2->m_pScrollbar, 0);
    return reinterpret_cast<u64 (*)(PanelListPanel*, int, int)>(VT(list)[0x240 / 8])(list, 0, 0);
}

static FORCEINLINE void GrowPropertyVector(PropertyVector* props, s64 newCount, s64 allocCount)
{
    if (newCount - allocCount <= 0)
        return;

    s64 grow = props->m_nGrowSize;
    if (grow < 0)
        return;

    s64 nextAlloc = UtlMemory_CalcNewAllocationCount(allocCount, grow, newCount, static_cast<s64>(sizeof(PropertyEntry)));
    if (nextAlloc < newCount)
    {
        if (nextAlloc == 0 && newCount < 0)
        {
            nextAlloc = -1;
        }
        else
        {
            while (nextAlloc < newCount)
                nextAlloc = (nextAlloc + newCount) / 2;
        }
    }

    props->m_nAllocationCount = nextAlloc;
    PropertyEntry* mem = PointerOps::ThroughCarry(props)->m_pMemory;
    if (mem)
    {
        Allocator* a = g_Global_14D40B538;
        if (!a)
        {
            a = GetAllocator_140462930();
            nextAlloc = props->m_nAllocationCount;
            mem = props->m_pMemory;
            g_Global_14D40B538 = a;
        }
        props->m_pMemory = reinterpret_cast<PropertyEntry* (*)(Allocator*, PropertyEntry*, size_t)>(VT(a)[3])(
            a, mem, static_cast<size_t>(nextAlloc) * sizeof(PropertyEntry));
    }
    else
    {
        size_t bytes = static_cast<size_t>(nextAlloc) * sizeof(PropertyEntry);
        Allocator* a = g_Global_14D40B538;
        if (!a)
        {
            a = GetAllocator_140462930();
            g_Global_14D40B538 = a;
        }
        props->m_pMemory = reinterpret_cast<PropertyEntry* (*)(Allocator*, size_t)>(VT(a)[1])(a, bytes);
    }
}
}

// Local LTCG helper matching V_stricmp (0x140466d30) for interprocedural register preservation.
extern "C" DECOMP_NOINLINE int V_stricmp_140466D30(const char* left, const char* right)
{
    return V_stricmp_Unrolled(left, right);
}

// Local LTCG helper matching vgui::BuildModeDialog::NextPropToken (0x140493930).
extern "C" DECOMP_NOINLINE const char* NextPropToken_140493930(const char** pCursor)
{
    const char* p = *pCursor;
    g_Global_16A28AC50[0] = '\0';
    while (!isalnum_1411BAC6C(*p) && *p != '\0')
        ++p;
    int len = 0;
    while (isalnum_1411BAC6C(p[len]))
    {
        g_Global_16A28AC50[len] = p[len];
        ++len;
    }
    g_Global_16A28AC50[len] = '\0';
    *pCursor = p + len;
    return g_Global_16A28AC50;
}

// @decomp va=0x140493a10 symbol=BuildModeDialog_v307_140493A10 status=cleaned name=vgui::BuildModeDialog::vfunc_307 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE u64 BuildModeDialog_v307_140493A10(BuildModeDialog* self, Panel* obj)
{
    if (self->m_pCurrentObject == obj)
    {
        if (self->m_pCurrentObject)
            return reinterpret_cast<u64 (*)(BuildModeDialog*, Panel*)>(VT(self)[0x9a0 / 8])(self, self->m_pCurrentObject);
        return reinterpret_cast<u64>(obj);
    }

    self->m_pCurrentObject = obj;
    ClearProperties(self->m_pProps);
    Panel* sb = self->m_pProps->m_pList->m_pScrollbar;
    reinterpret_cast<void (*)(Panel*, int)>(VT(sb)[0x778 / 8])(sb, 0);

    if (!self->m_pCurrentObject)
    {
        StatusLabel* st = self->m_pStatus;
        TextImage_SetText_1404FEE10(st->m_pTextImage, "[nothing currently selected]", 0, 0);
        void** svt = VT(st);
        u16 sym = reinterpret_cast<u16 (*)(StatusLabel*, const char*)>(svt[0x888 / 8])(st, "[nothing currently selected]");
        reinterpret_cast<void (*)(StatusLabel*, u16)>(svt[0x800 / 8])(st, sym);
        st->m_b2FA = st->m_b2F9;
        st->m_b2FC = st->m_b2FB;
        reinterpret_cast<void (*)(StatusLabel*, int, int)>(VT(st)[0x240 / 8])(st, 0, 0);
        reinterpret_cast<void (*)(StatusLabel*)>(VT(st)[0x28 / 8])(st);
        reinterpret_cast<void (*)(StatusLabel*, int)>(VT(self->m_pStatus)[0x7c8 / 8])(self->m_pStatus, 1);
        return ClearProperties(self->m_pProps);
    }

    const char* cursor = reinterpret_cast<const char* (*)(Panel*)>(VT(self->m_pCurrentObject)[0x308 / 8])(self->m_pCurrentObject);
    int tabPos = 1;
    const char* typeStr = NextPropToken_140493930(&cursor);
    while (*typeStr != '\0')
    {
        int type;
        if (V_stricmp_140466D30(typeStr, "int") == 0)
            type = 0;
        else if (V_stricmp_140466D30(typeStr, "alignment") == 0)
            type = 3;
        else if (V_stricmp_140466D30(typeStr, "autoresize") == 0)
            type = 4;
        else if (V_stricmp_140466D30(typeStr, "corner") == 0)
            type = 5;
        else
            type = (V_stricmp_140466D30(typeStr, "localize") == 0) ? 6 : 0;

        const char* propName = NextPropToken_140493930(&cursor);

        void* labelMem = Alloc(0x318);
        Panel* label = labelMem ? Label_Ctor_1404AAA00(labelMem, self, nullptr, propName) : nullptr;
        assert(label);
        PanelMgr* mgr = g_Global_14D40B358;
        void** mvt = VT(mgr);
        reinterpret_cast<void (*)(PanelMgr*, void*, int, int)>(mvt[0x58 / 8])(
            mgr,
            reinterpret_cast<void* (*)(Panel*)>(VT(label)[0])(label),
            0x60, 0x12);
        reinterpret_cast<void (*)(Panel*, int)>(VT(label)[0x790 / 8])(label, 5);

        Panel* ctrl = nullptr;
        ComboBox* combo = nullptr;
        Panel* button = nullptr;

        if (type == 3)
        {
            void* mem = Alloc(0x790);
            combo = mem ? ComboBox_Ctor_14049B3C0(mem, self, nullptr, 9, false) : nullptr;
            assert(combo);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "north-west", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "north", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "north-east", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "west", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "center", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "east", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "south-west", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "south", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "south-east", 0);
            ctrl = combo;
        }
        else if (type == 4)
        {
            void* mem = Alloc(0x790);
            combo = mem ? ComboBox_Ctor_14049B3C0(mem, self, nullptr, 4, false) : nullptr;
            assert(combo);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "0 - no auto-resize", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "1 - resize right", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "2 - resize down", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "3 - down & right", 0);
            ctrl = combo;
        }
        else if (type == 5)
        {
            void* mem = Alloc(0x790);
            combo = mem ? ComboBox_Ctor_14049B3C0(mem, self, nullptr, 5, false) : nullptr;
            assert(combo);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "0 - top-left", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "1 - top-right", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "2 - bottom-left", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "3 - bottom-right", 0);
            reinterpret_cast<void (*)(Panel*, const char*, int)>(VT(combo)[0xa70 / 8])(combo, "4 - no pin", 0);
            reinterpret_cast<void (*)(Panel*, int)>(VT(combo->m_pMenu)[0x8c0 / 8])(combo->m_pMenu, 4);
            ctrl = combo;
        }
        else if (type == 6)
        {
            void* mem = Alloc(0x468);
            button = mem ? Button_Ctor_140496FF0(mem, self, nullptr, "...", nullptr, nullptr) : nullptr;
            assert(button);
            reinterpret_cast<void (*)(Panel*, BuildModeDialog*)>(VT(button)[0x188 / 8])(button, self);
            reinterpret_cast<void (*)(Panel*, BuildModeDialog*)>(VT(button)[0x1b0 / 8])(button, self);
            reinterpret_cast<void (*)(Panel*, int)>(VT(button)[0x248 / 8])(button, tabPos++);
            Panel_SetTall_1404C8D80(button, 0x12);
            reinterpret_cast<void (*)(Panel*, Panel*)>(VT(label)[0x810 / 8])(label, button);
            _WriteBarrier();
            goto apply_font;
        }
        else
        {
            Panel* entry = reinterpret_cast<Panel*>(Alloc(0x770));
            if (entry)
            {
                TextEntry_Ctor_1404EF2C0(entry, self, nullptr);
                entry->vtable = g_SmallTextEntryVTable_141370028;
                if (!g_SmallClass_1696CC680)
                {
                    g_SmallClass_1696CC680 = true;
                    ClassMap* map = FindClass_1404D4190(Classes_1404D4770(), "CSmallTextEntry");
                    map->fn = SmallTextEntry_GetClassName_140490280;
                    map->base = FindClass_1404D4190(Classes_1404D4770(), "TextEntry");
                }
                if (!g_SmallAnim_1696CC69C)
                {
                    g_SmallAnim_1696CC69C = true;
                    AnimationMap* map = FindAnim_140489AF0(Anims_140489E10(), "CSmallTextEntry");
                    map->fn = SmallTextEntry_GetClassName_140490280;
                    map->base = FindAnim_140489AF0(Anims_140489E10(), "TextEntry");
                }
                if (!g_SmallVar_1696CC6AF)
                {
                    g_SmallVar_1696CC6AF = true;
                    VariableMap* map = FindVar_1404D4540(Vars_1404D4800(), "CSmallTextEntry");
                    map->fn = SmallTextEntry_GetClassName_140490280;
                    map->base = FindVar_1404D4540(Vars_1404D4800(), "TextEntry");
                }
                ctrl = entry;
            }
            else
            {
                ctrl = nullptr;
            }
        }

        if (ctrl)
        {
            Panel_SetTall_1404C8D80(ctrl, 0x12);
            reinterpret_cast<void (*)(Panel*, BuildModeDialog*)>(VT(ctrl)[0x188 / 8])(ctrl, self);
            reinterpret_cast<void (*)(Panel*, BuildModeDialog*)>(VT(ctrl)[0x1b0 / 8])(ctrl, self);
            reinterpret_cast<void (*)(Panel*, int)>(VT(ctrl)[0x248 / 8])(ctrl, tabPos++);
            reinterpret_cast<void (*)(Panel*, Panel*)>(VT(label)[0x810 / 8])(label, ctrl);
        }

    apply_font:
        SchemeMgr* sm = g_Global_14D40B3A8;
        void** svt = VT(sm);
        void* scheme = reinterpret_cast<void* (*)(SchemeMgr*, u32)>(svt[0x48 / 8])(
            sm,
            reinterpret_cast<u32 (*)(BuildModeDialog*)>(VT(self)[0xd0 / 8])(self));
        u32 font = reinterpret_cast<u32 (*)(void*, const char*, int)>(VT(scheme)[0x18 / 8])(scheme, "DefaultVerySmall", 0);
        reinterpret_cast<void (*)(Panel*, u32)>(VT(label)[0x7f0 / 8])(label, font);
        if (ctrl)
            reinterpret_cast<void (*)(Panel*, u32)>(VT(ctrl)[0x8b8 / 8])(ctrl, font);
        if (combo)
            reinterpret_cast<void (*)(Panel*, u32)>(VT(combo)[0x8b8 / 8])(combo, font);
        if (button)
            reinterpret_cast<void (*)(Panel*, u32)>(VT(button)[0x7f0 / 8])(button, font);

        PropertyVector* props = self->m_pProps;
        alignas(16) PropertyEntry item;
        item.m_pLabel = label;
        item.m_pControl = ctrl;
        strncpy_1411BD6D0(item.m_szName, propName, 0x40);
        s64 allocCount = props->m_nAllocationCount;
        item.m_pCombo = combo;
        int idx = props->m_Size;
        item.m_szName[0x3f] = '\0';
        item.m_nType = type;
        item.m_pButton = button;

        GrowPropertyVector(props, IdCarry64(idx + 1), allocCount);
        ++props->m_Size;
        props->m_pMemory[idx] = item;

        if (ctrl)
            reinterpret_cast<void (*)(Panel*, Panel*, Panel*)>(VT(self->m_pProps->m_pList)[0x778 / 8])(reinterpret_cast<Panel*>(self->m_pProps->m_pList), label, ctrl);
        else
            reinterpret_cast<void (*)(Panel*, Panel*, Panel*)>(VT(self->m_pProps->m_pList)[0x778 / 8])(reinterpret_cast<Panel*>(self->m_pProps->m_pList), label, button);

        typeStr = NextPropToken_140493930(&cursor);
    }

    Panel* chk = self->m_pCheck410;
    auto setChk = reinterpret_cast<void (*)(Panel*, bool)>(VT(chk)[0x1f0 / 8]);
    _ReadBarrier();
    u8 vis;
    _addcarry_u8(0, static_cast<u8>(obj->flags >> 1), 0, &vis);
    if (vis & 1)
        setChk(chk, true);
    else
        setChk(chk, false);
    reinterpret_cast<void (*)(BuildModeDialog*, Panel*)>(VT(self)[0x9a0 / 8])(self, self->m_pCurrentObject);

    const char* res = reinterpret_cast<const char* (*)(Panel*)>(VT(self->m_pResourceFile)[0x58 / 8])(self->m_pResourceFile);
    Panel* resLabel = self->m_pResourceLabel;
    void** rvt = VT(resLabel);
    if (res)
        reinterpret_cast<void (*)(Panel*, const char*)>(rvt[0x778 / 8])(
            self->m_pResourceLabel,
            reinterpret_cast<const char* (*)(Panel*)>(VT(self->m_pResourceFile)[0x58 / 8])(self->m_pResourceFile));
    else
        reinterpret_cast<void (*)(Panel*, const char*)>(rvt[0x778 / 8])(
            resLabel, "[ no resource file associated with dialog ]");
    reinterpret_cast<void (*)(Panel*, int)>(VT(self->m_pBtn400)[0x1f0 / 8])(self->m_pBtn400, 0);
    reinterpret_cast<void (*)(BuildModeDialog*, int, int)>(VT(self)[0x240 / 8])(self, 0, 0);
    reinterpret_cast<void (*)(BuildModeDialog*)>(VT(self)[0x28 / 8])(self);
    PanelMgr* mgr = g_Global_14D40B358;
    void** mvt = VT(mgr);
    return reinterpret_cast<u64 (*)(PanelMgr*, void*, int)>(mvt[0xf0 / 8])(
        mgr,
        reinterpret_cast<void* (*)(BuildModeDialog*)>(VT(self)[0])(self),
        0);
}
