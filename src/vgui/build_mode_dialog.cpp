// @decomp-ltcg
// VGUI: BuildModeDialog::CreateControls (6,173 B)
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include "tier0/index_bits.h"
#include "tier1/utl_tree_rotation32.h"
#include "tier0/pointer_bits.h"
#include <emmintrin.h>
#include <intrin.h>
#include <string.h>

#include <new>
#include <cassert>

extern "C" void* CopyBytes_14119E100(void* dst, const void* src, size_t n);
extern "C" void (*g_Sleep_1412968F8)(u32 ms);
extern "C" u32 (*g_TimeBeginPeriod_141296DE0)(u32 ms);

namespace BuildModeDlgNS
{
struct IMemAlloc
{
    virtual void v0();
    virtual void* Alloc(size_t nSize);
    virtual void v2();
    virtual void* Realloc(void*, size_t);
    virtual void v4();
    virtual void Free(void* pMem);
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" volatile long g_MemAllocInitLock_16721507C;
extern "C" IMemAlloc* g_MemAllocSingleton_16A27E000;
extern "C" u8 g_MemAllocSpinFlag_1696CC5B9;
extern "C" u8 g_MemAllocObj_167F4D240[];
extern "C" IMemAlloc* InitMemAllocObj_140461980(void* obj);

static FORCEINLINE IMemAlloc* GetMemAllocCall()
{
    IMemAlloc* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        a = CreateGlobalMemAlloc_140462930();
        g_pMemAlloc_14D40B538 = a;
    }
    return a;
}

static FORCEINLINE IMemAlloc* InitializeAllocator()
{
    IMemAlloc* a;
    if (_InterlockedCompareExchange(&g_MemAllocInitLock_16721507C, 1, 0) != 0)
    {
        while (!(a = g_MemAllocSingleton_16A27E000))
        {
            if (!g_MemAllocSpinFlag_1696CC5B9)
            {
                g_MemAllocSpinFlag_1696CC5B9 = 1;
                g_TimeBeginPeriod_141296DE0(1);
            }
            g_Sleep_1412968F8(0);
        }
    }
    else
    {
        a = InitMemAllocObj_140461980(g_MemAllocObj_167F4D240);
        g_MemAllocSingleton_16A27E000 = a;
    }
    return a;
}

static FORCEINLINE IMemAlloc* GetMemAllocInline()
{
    IMemAlloc* result = g_pMemAlloc_14D40B538;
    if (!result)
    {
        result = InitializeAllocator();
        g_pMemAlloc_14D40B538 = result;
    }
    return result;
}

static FORCEINLINE void* MemAllocCall(size_t sz)
{
    void* memory = GetMemAllocCall()->Alloc(sz);
    assert(memory);
    return memory;
}

static FORCEINLINE void* MemAllocInline(size_t sz)
{
    void* memory = GetMemAllocInline()->Alloc(sz);
    assert(memory);
    return memory;
}

static FORCEINLINE IMemAlloc* FreeAllocator()
{
    IMemAlloc* a = g_pMemAlloc_14D40B538;
    if (!a)
    {
        if (_InterlockedCompareExchange(&g_MemAllocInitLock_16721507C, 1, 0) != 0)
        {
            while (!(a = g_MemAllocSingleton_16A27E000))
            {
                if (!g_MemAllocSpinFlag_1696CC5B9)
                {
                    g_MemAllocSpinFlag_1696CC5B9 = 1;
                    g_TimeBeginPeriod_141296DE0(1);
                }
                g_Sleep_1412968F8(0);
            }
        }
        else
        {
            a = InitMemAllocObj_140461980(g_MemAllocObj_167F4D240);
            g_MemAllocSingleton_16A27E000 = a;
        }
        g_pMemAlloc_14D40B538 = a;
    }
    return a;
}

static FORCEINLINE void MemFreeInline(void* p)
{
    FreeAllocator()->Free(p);
}

struct IKeyValuesSystem
{
    struct Methods
    {
        void* slot0;
        void* (*AllocKeyValuesMemory)(IKeyValuesSystem*, size_t);
        void* slots2[2];
        const char* (*GetStringForSymbol)(IKeyValuesSystem*, s32);
        void* slots5[5];
        s32 (*GetSymbolForStringCaseSensitive)(IKeyValuesSystem*, s32*, const char*, bool);
    }* methods;
};
extern "C" IKeyValuesSystem g_KeyValuesSystem_141F105C0;

struct KeyValues
{
    u32 m_iKeyName : 24;
    u32 m_iKeyNameCaseSensitive1 : 8;
    u32 pad04;
    char* m_sValue;           // +0x08
    wchar_t* m_wsValue;       // +0x10
    union { s32 m_iValue; void* m_pValue; }; // +0x18
    u64 pad20;                // +0x20
    u8 m_iDataType;           // +0x28
    u8 m_bHasEscapeSequences; // +0x29
    u16 m_iKeyNameCaseSensitive2; // +0x2a
    u32 pad2c;                // +0x2c
    KeyValues* m_pPeer;       // +0x30
    KeyValues* m_pSub;        // +0x38
    KeyValues* m_pChain;      // +0x40
    u64 pad48;                // +0x48

    static FORCEINLINE void* operator new(size_t n) noexcept
    {
        return g_KeyValuesSystem_141F105C0.methods->AllocKeyValuesMemory(&g_KeyValuesSystem_141F105C0, n);
    }

    FORCEINLINE void ResetFields()
    {
        m_iKeyName = 0;
        m_iKeyNameCaseSensitive1 = 0;
        m_iDataType = 0;
        m_bHasEscapeSequences = 0;
        m_iKeyNameCaseSensitive2 = 0;
        m_pSub = nullptr;
        m_pPeer = nullptr;
        m_pChain = nullptr;
        m_sValue = nullptr;
        m_wsValue = nullptr;
        m_pValue = nullptr;
    }

    enum class KeyKind { Plain, Reload, Clipboard };

    template<KeyKind Kind>
    FORCEINLINE void Initialize(const char* setName, s32& sym)
    {
        ResetFields();
        sym = -1;
        s32 cs = g_KeyValuesSystem_141F105C0.methods->GetSymbolForStringCaseSensitive(
            &g_KeyValuesSystem_141F105C0, &sym, setName, true);
        if (Kind == KeyKind::Clipboard)
            m_iKeyName = (u32)static_cast<volatile s32&>(sym);
        else if (Kind == KeyKind::Reload)
        {
            m_iKeyName = 0;
            m_iKeyName |= (u32)sym;
        }
        else
            m_iKeyName = (u32)sym;
        m_iKeyNameCaseSensitive1 = (u8)cs;
        m_iKeyNameCaseSensitive2 = (u16)(cs >> 8);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        s32 id;
        Initialize<KeyKind::Plain>(name, id);
    }

    FORCEINLINE KeyValues(const char* name, const char* field, s32 value) : KeyValues(name)
    {
        SetInt(field, value);
    }

    enum class ChildDirection : s32 { Previous = -1, Next = 1 };

    FORCEINLINE KeyValues(const char* name, const char* field, ChildDirection direction)
    {
        struct NameSymbols { s32 caseSensitive, folded; } ids;
        ResetFields();
        // The lookup writes the folded symbol and returns the case-sensitive one.
        unsigned char* symBytes = reinterpret_cast<unsigned char*>(&ids.folded);
        for (size_t i = 0; i < sizeof(ids.folded); ++i)
            symBytes[i] = 0xff;
        s32 cs = g_KeyValuesSystem_141F105C0.methods->GetSymbolForStringCaseSensitive(
            &g_KeyValuesSystem_141F105C0, &ids.folded, name, true);
        m_iKeyName = (u32)ids.folded;
        m_iKeyNameCaseSensitive1 = (u8)cs;
        m_iKeyNameCaseSensitive2 = (u16)(cs >> 8);
        SetInt(field, static_cast<s32>(direction));
    }

    FORCEINLINE KeyValues(s32& token, const char* name)
    {
        Initialize<KeyKind::Reload>(name, token);
    }

    FORCEINLINE KeyValues(s32& token, const char* name, const char* field, const char* value)
    {
        Initialize<KeyKind::Clipboard>(name, token);
        SetString(field, value);
    }

    static FORCEINLINE const char* GetName(KeyValues* node)
    {
        if (!node)
            return "";

        s32 sym = (s32)node->m_iKeyNameCaseSensitive1 | ((s32)node->m_iKeyNameCaseSensitive2 << 8);
        return g_KeyValuesSystem_141F105C0.methods->GetStringForSymbol(&g_KeyValuesSystem_141F105C0, sym);
    }

    FORCEINLINE void SetInt(const char* keyName, s32 value);
    FORCEINLINE void SetString(const char* keyName, const char* value);
};

extern "C" KeyValues* KV_FindKey_1404744E0(KeyValues* kv, const char* keyName, bool bCreate);

FORCEINLINE void KeyValues::SetInt(const char* keyName, s32 value)
{
    KeyValues* dat = KV_FindKey_1404744E0(this, keyName, true);
    if (dat)
    {
        dat->m_iValue = value;
        dat->m_iDataType = 2;
    }
}

FORCEINLINE void KeyValues::SetString(const char* keyName, const char* value)
{
    KeyValues* dat = KV_FindKey_1404744E0(this, keyName, true);
    if (dat)
    {
        MemFreeInline(dat->m_sValue);
        dat->m_sValue = nullptr;
        MemFreeInline(dat->m_wsValue);
        dat->m_wsValue = nullptr;
        size_t len = strlen(value);
        char* copy = (char*)MemAllocInline(len + 1);
        dat->m_sValue = copy;
        CopyBytes_14119E100(copy, value, len + 1);
        dat->m_iDataType = 1;
    }
}

static FORCEINLINE KeyValues* AllocKV(const char* name)
{
    return new KeyValues(name);
}

struct IPanelMgr
{
    struct Methods
    {
        void* reserved[11];
        void (*SetSize)(IPanelMgr*, u64, int, int);
        void (*GetSize)(IPanelMgr*, u64, int*, int*);
    }* methods;
};
extern "C" IPanelMgr* g_pVGuiPanel_14D40B358;

struct PanelBase
{
    void** vtbl;
    FORCEINLINE u64 GetVPanel()
    {
        using Fn = u64 (*)(PanelBase*);
        return ((Fn)vtbl[0x00 / 8])(this);
    }
    FORCEINLINE void SetEnabled(bool b)
    {
        using Fn = void (*)(PanelBase*, bool);
        ((Fn)vtbl[0x1f0 / 8])(this, b);
    }
    FORCEINLINE void SetTabPosition(s32 pos)
    {
        using Fn = void (*)(PanelBase*, s32);
        ((Fn)vtbl[0x248 / 8])(this, pos);
    }
    FORCEINLINE void SetTextColorState(s32 a)
    {
        using Fn = void (*)(PanelBase*, s32);
        ((Fn)vtbl[0x7c8 / 8])(this, a);
    }
    FORCEINLINE void SetCommand(KeyValues* kv)
    {
        using Fn = void (*)(PanelBase*, KeyValues*);
        ((Fn)vtbl[0x9d8 / 8])(this, kv);
    }
    FORCEINLINE void SetCommandStr(const char* cmd)
    {
        using Fn = void (*)(PanelBase*, const char*);
        ((Fn)vtbl[0x9e0 / 8])(this, cmd);
    }
    FORCEINLINE void SetMenu(PanelBase* menu)
    {
        using Fn = void (*)(PanelBase*, PanelBase*);
        ((Fn)vtbl[0xa20 / 8])(this, menu);
    }
    FORCEINLINE void SetOpenDirection(s32 dir)
    {
        using Fn = void (*)(PanelBase*, s32);
        ((Fn)vtbl[0xa48 / 8])(this, dir);
    }
    FORCEINLINE s32 AddItem(const char* text, void* userData)
    {
        using Fn = s32 (*)(PanelBase*, const char*, void*);
        return ((Fn)vtbl[0xa70 / 8])(this, text, userData);
    }
    FORCEINLINE s32 GetItemCount()
    {
        using Fn = s32 (*)(PanelBase*);
        return ((Fn)vtbl[0xa78 / 8])(this);
    }
    FORCEINLINE void ActivateItem(s32 idx)
    {
        using Fn = void (*)(PanelBase*, s32);
        ((Fn)vtbl[0xac0 / 8])(this, idx);
    }
    FORCEINLINE void SetNumberOfEditLines(s32 n)
    {
        using Fn = void (*)(PanelBase*, s32);
        ((Fn)vtbl[0xaf8 / 8])(this, n);
    }
    FORCEINLINE void AddMenuItemKV(const char* itemText, KeyValues* kv, void* target, void* userData)
    {
        using Fn = void (*)(PanelBase*, const char*, KeyValues*, void*, void*);
        ((Fn)vtbl[0x790 / 8])(this, itemText, kv, target, userData);
    }
};

static FORCEINLINE void ResizePanel(PanelBase* control, int w, int h)
{
    IPanelMgr* panel = g_pVGuiPanel_14D40B358;
    auto methods = panel->methods;
    methods->SetSize(panel, control->GetVPanel(), w, h);
}

struct PanelListData
{
    void** vtbl;
    u8 pad08[0x90];
    void* m_pRTTI; // +0x98
    u8 padA0[0x88];
    u16* m_pHandleIds; // +0x128
    u8 pad130[0x10];
    s32 m_nHandleCount; // +0x140
};

struct BuildData
{
    void* m_p00;
    void* m_p08;
    void* m_p10;
    s32 m_n18;
    s32 m_pad1c;
    KeyValues* m_pKV;    // +0x20
    PanelBase* m_pPanel; // +0x28

    FORCEINLINE BuildData() : m_p00(nullptr), m_p08(nullptr), m_p10(nullptr), m_n18(0) {}
};

struct BuildModeDialog
{
    u8 pad000[0x3d0];
    PanelListData* m_pCurrentPanel; // +0x3d0
    PanelBase* m_pStatusLabel;      // +0x3d8
    PanelBase* m_pFileSelectionCombo; // +0x3e0
    PanelBase* m_pDivider;          // +0x3e8
    BuildData* m_pBuildData;        // +0x3f0
    PanelBase* m_pSaveButton;       // +0x3f8
    PanelBase* m_pApplyButton;      // +0x400
    PanelBase* m_pExitButton;       // +0x408
    PanelBase* m_pDeleteButton;     // +0x410
    PanelBase* m_pReloadLocButton;  // +0x418
    PanelBase* m_pVarsButton;       // +0x420
    u64 pad428;
    PanelBase* m_pAddPropertiesCombo; // +0x430
    u8 pad438[0x120];
    PanelBase* m_pAddControlButton; // +0x558
    PanelBase* m_pAddControl2;      // +0x560
    PanelBase* m_pNextChild;        // +0x568
    PanelBase* m_pPrevChild;        // +0x570

    DECOMP_NOINLINE void CreateControls();
};

struct ListNode
{
    ListNode* next; // +0x00
    u64 pad08;      // +0x08
    const char* name; // +0x10
};
extern "C" ListNode* g_FactoryList_14D40E7F8;
extern "C" void* g_StrTable_14D40E7D0;
extern "C" void* g_RTTI_1428825B0;
extern "C" void* g_RTTI_1428825D8;

extern "C" PanelBase* PanelCtor_1404D6400(void* mem, BuildModeDialog* parent);
extern "C" PanelBase* ComboBoxCtor_14049B3C0(void* mem, BuildModeDialog* parent, const char* name, s32 lines, bool edit);
extern "C" PanelBase* LabelCtor_1404AAA00(void* mem, BuildModeDialog* parent, const char* name, const char* text);
extern "C" PanelBase* DividerCtor_14049E3A0(void* mem, BuildModeDialog* parent, const char* name);

namespace vgui {
struct PanelMap3 {
    u8 pad00[0x20];
    PanelMap3* m_pBase20;
    PanelMap3* m_pBase28;
    void* m_pClassFn30;
    u8 pad38[0x38];
    void* m_pClassFn70;
};

struct PanelMapData3 {
    u8 pad00[0x20];
    PanelMapData3* m_pBase20;
    void* m_pClassFn28;
};

struct PanelBase3 : PanelBase { u8 data[0x228]; };
struct NavCombo3 : PanelBase3 {
    u8 m_pad230[0x540];
    void* m_pField770;             // +0x770
    PanelBase3* m_pSubPanel778;    // +0x778
    u8 m_pad780[0x13];
    bool m_b793;                   // +0x793
    u8 m_pad794[4];
    s64 m_hTarget798;              // +0x798
};

}
extern "C" {
extern void* g_Vtbl_NavCombo3;
const char* CBuildModeNavCombo_GetClassName();
void VPanelHandle_Set3(s64* h, void* panel);
void* Panel_GetMsgMapMgr3();
vgui::PanelMap3* Panel_FindMsgMap3(void* mgr, const char* name);
void* GetAnimations_140489E10();
vgui::PanelMapData3* FindAnimations_140489AF0(void* mgr, const char* name);
void* Panel_GetKbMapMgr3();
vgui::PanelMap3* Panel_FindKbMap3(void* mgr, const char* name);
}
#define INIT_VGUI_MAPS(clsName, baseName, fnRef) \
    do { \
        static bool s_msgInit = false; \
        if (!s_msgInit) { \
            s_msgInit = true; \
            vgui::PanelMap3* m = Panel_FindMsgMap3(Panel_GetMsgMapMgr3(), clsName); \
            m->m_pClassFn30 = (void*)&fnRef; \
            m->m_pBase28 = Panel_FindMsgMap3(Panel_GetMsgMapMgr3(), baseName); \
        } \
        static bool s_dataInit = false; \
        if (!s_dataInit) { \
            s_dataInit = true; \
            vgui::PanelMapData3* d = FindAnimations_140489AF0(GetAnimations_140489E10(), clsName); \
            d->m_pClassFn28 = (void*)&fnRef; \
            d->m_pBase20 = FindAnimations_140489AF0(GetAnimations_140489E10(), baseName); \
        } \
        static bool s_kbInit = false; \
        if (!s_kbInit) { \
            s_kbInit = true; \
            vgui::PanelMap3* k = Panel_FindKbMap3(Panel_GetKbMapMgr3(), clsName); \
            k->m_pClassFn70 = (void*)&fnRef; \
            k->m_pBase28 = Panel_FindKbMap3(Panel_GetKbMapMgr3(), baseName); \
        } \
    } while (0)

// Both navigation lists use fifteen visible rows and a fixed selection.
static DECOMP_NOINLINE PanelBase* NavComboCtor_140491260(void* mem, BuildModeDialog* parent, const char*, int, bool, bool flag, void* target)
{
    auto self = new (mem) vgui::NavCombo3;
    ComboBoxCtor_14049B3C0(self, parent, nullptr, 15, false);
    self->vtbl = &g_Vtbl_NavCombo3;
    INIT_VGUI_MAPS("CBuildModeNavCombo", "ComboBox", CBuildModeNavCombo_GetClassName);
    self->m_b793 = flag;
    self->m_hTarget798 = -1;
    VPanelHandle_Set3(&self->m_hTarget798, target);
    return self;
}
#undef INIT_VGUI_MAPS

extern "C" PanelBase* ButtonCtor_140496FF0(void* mem, BuildModeDialog* parent, const char* name, const char* text, void* target, const char* cmd);
extern "C" PanelBase* MenuButtonCtor_1404BB600(void* mem, BuildModeDialog* parent, const char* name, const char* text);
extern "C" PanelBase* MenuCtor_14050C1B0(void* mem, PanelBase* parent, const char* name);

extern "C" void EnsureStrTable_14047FDC0();
extern "C" const char* LookupStr_14033D690(void* tbl, u16* sym);
extern "C" void* DynamicCast_14119FA5C(void* p, s32 vfdelta, void* srcType, void* dstType, s32 isRef);
extern "C" KeyValues* GetPanelSettings_1404A07C0(void* p);
extern "C" int FormatStr_14047CBE0(char* dst, size_t sz, const char* fmt, ...);

struct CUtlVectorPtr
{
    const char** m_pMemory;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Size;
    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = 4;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (const char**)GetMemAllocCall()->Realloc(m_pMemory, m_nAllocationCount * sizeof(const char*));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(const char*);
            m_pMemory = (const char**)GetMemAllocCall()->Alloc(nBytes);
        }
    }

};
// Keep the original shared CUtlVector growth ABI when linking this unit.
extern "C" __declspec(dllexport) DECOMP_NOINLINE void UtlVecGrow_1401EE690(CUtlVectorPtr* vec, s32 num)
{
    const s64 needed = vec->m_Size + num;
    if (needed > vec->m_nAllocationCount)
        vec->EnsureCapacity(needed);
    vec->m_Size += num;
}

struct RBNode
{
    s32 m_Left;
    s32 m_Right;
    s32 m_Parent;
    s32 m_Tag;
    const char* elem;
};

struct RBTree
{
    bool (*m_LessFunc)(const char* const&, const char* const&);
    RBNode* m_pElements;
    s64 m_nAllocationCount;
    s64 m_nGrowSize;
    s32 m_Root;
    s32 m_NumElements;
    s32 m_FirstFree;
    s32 m_LastAlloc;
    RBNode* m_pDebugElements;
};

extern "C" bool StrLess_1401B33E0(const char* const& a, const char* const& b);

static_assert(sizeof(RBNode) == 24, "Panel tree element");
static_assert(sizeof(RBTree) == 56, "Panel tree");
static_assert(sizeof(KeyValues) == 80, "KeyValues");
static_assert(sizeof(vgui::NavCombo3) == 0x7a0, "Navigation combo");

struct InvalidNode
{
    RBNode node;
    InvalidNode()
    {
        _ReadWriteBarrier();
        _mm_storeu_si128((__m128i*)&node, _mm_setr_epi32(-1, -1, -1, 1));
    }
};

static FORCEINLINE RBNode* InvalidLinks()
{
    static InvalidNode s_Invalid;
    return &s_Invalid.node;
}
static FORCEINLINE RBNode* GetNode(RBNode* nodes, s32 idx)
{
    RBNode* invalid = InvalidLinks();
    return (idx != -1) ? &nodes[idx] : invalid;
}

// Invalid links point at the shared black sentinel during tree traversal.
static DECOMP_NOINLINE RBNode* Links_1404966D0(RBTree* tree, int idx)
{
    return GetNode(tree->m_pElements, idx);
}

static DECOMP_NOINLINE int RBTreeNextInorder_1404965A0(RBTree* tree, int idx)
{
    return UtlTree::NextInorder<RBTree, RBNode, Links_1404966D0>(tree, idx);
}

static DECOMP_NOINLINE void RotateLeft_1404969A0(RBTree* tree, int idx)
{
    UtlTree::RotateLeft32<RBTree, RBNode, Links_1404966D0>(tree, idx);
}

static DECOMP_NOINLINE void RotateRight_140496AC0(RBTree* tree, int idx)
{
    UtlTree::RotateRight32<RBTree, RBNode, Links_1404966D0>(tree, idx);
}

static DECOMP_NOINLINE void Rebalance_140496760(RBTree* tree, int idx)
{
    UtlTree::InsertRebalance<RBTree, RBNode, int, Links_1404966D0,
        RotateLeft_1404969A0, RotateRight_140496AC0>(tree, idx);
}
static __forceinline void Grow(RBTree& list)
{
    long long step = list.m_nGrowSize;
    if (step < 0)
        return;
    long long requested = list.m_nAllocationCount + 1;
    long long capacity = list.m_nAllocationCount;
    if (step)
    {
        capacity = requested - 1;
        capacity -= capacity % step;
        unsigned __int64 result;
        _addcarry_u64(0, capacity, step, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 2;
        while (capacity < requested)
            capacity *= 2;
    }
    if ((int)capacity < requested)
    {
        if (!(int)capacity && requested <= -1)
            --capacity;
        else
        {
            if ((int)requested != requested)
                return;
            while ((int)capacity < requested)
            {
                unsigned __int64 sum;
                _addcarry_u64(0, capacity, requested, &sum);
                capacity = (long long)sum / 2;
            }
        }
    }

    if (list.m_pElements)
    {
        IMemAlloc* allocator = g_pMemAlloc_14D40B538;
        RBNode* memory = list.m_pElements;
        long long size = capacity;
        list.m_nAllocationCount = capacity;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc_140462930();
            size = list.m_nAllocationCount;
            memory = list.m_pElements;
            g_pMemAlloc_14D40B538 = allocator;
        }
        list.m_pElements = static_cast<RBNode*>(allocator->Realloc(memory, size * sizeof(RBNode)));
    }
    else
    {
        unsigned long long size = capacity * sizeof(RBNode);
        IMemAlloc* allocator = g_pMemAlloc_14D40B538;
        list.m_nAllocationCount = capacity;
        if (!allocator)
            g_pMemAlloc_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
        list.m_pElements = static_cast<RBNode*>(allocator->Alloc(size));
    }
}

static DECOMP_NOINLINE int NewTreeNode_1401F88A0(RBTree* tree)
{
    int index;
    if (tree->m_FirstFree == -1)
    {
        index = tree->m_LastAlloc + 1;
        if (index >= tree->m_nAllocationCount)
            Grow(*tree);
        assert(index < tree->m_nAllocationCount);
        tree->m_LastAlloc = index;
    }
    else
    {
        index = tree->m_FirstFree;
        tree->m_FirstFree = tree->m_pElements[index].m_Right;
    }
    tree->m_pDebugElements = tree->m_pElements;
    return index;
}
static DECOMP_NOINLINE int RBTreeInsert_1404964A0(RBTree* tree, const char* const* entry)
{
    int parent = -1;
    int index = tree->m_Root;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        if (tree->m_LessFunc(*entry, tree->m_pElements[index].elem))
        {
            index = Links_1404966D0(tree, index)->m_Left;
            left = true;
        }
        else
        {
            index = Links_1404966D0(tree, index)->m_Right;
            left = false;
        }
    }
    index = NewTreeNode_1401F88A0(tree);
    RBNode& node = tree->m_pElements[index];
    node.m_Parent = parent;
    node.m_Left = node.m_Right = -1;
    node.m_Tag = 0;
    if (parent != -1)
    {
        RBNode& branch = tree->m_pElements[parent];
        if (left)
            branch.m_Left = index;
        else
            branch.m_Right = index;
    }
    else
        tree->m_Root = index;
    Rebalance_140496760(tree, index);
    ++tree->m_NumElements;
    tree->m_pElements[index].elem = *entry;
    return index;
}

static FORCEINLINE PanelBase* MakeButton(BuildModeDialog* self, const char* name, const char* text, void* target, const char* cmd)
{
    void* m = MemAllocInline(0x468);
    if (m)
    {
        return ButtonCtor_140496FF0(m, self, name, text, target, cmd);
    }
    else
    {
        return nullptr;
    }
}

DECOMP_NOINLINE void BuildModeDialog::CreateControls()
{
    // Panel constructors require the engine allocator to succeed.
    struct CommandSymbols { s32 reload, clipboard; } labels;

    void* bdMem = MemAllocCall(sizeof(BuildData));
    m_pBuildData = bdMem ? new (bdMem) BuildData() : nullptr;

    m_pBuildData->m_pKV = AllocKV("BuildDialog");

    void* pMem = MemAllocCall(0x308);
    if (pMem)
    {
        pMem = PanelCtor_1404D6400(pMem, this);
    }
    else
    {
        pMem = nullptr;
    }
    m_pBuildData->m_pPanel = (PanelBase*)pMem;

    void* fcMem = MemAllocCall(0x790);
    if (fcMem)
    {
        fcMem = ComboBoxCtor_14049B3C0(fcMem, this, "FileSelectionCombo", 10, false);
    }
    else
    {
        fcMem = nullptr;
    }
    m_pFileSelectionCombo = (PanelBase*)fcMem;

    for (s32 i = 0; i < m_pCurrentPanel->m_nHandleCount; ++i)
    {
        u16 sym = m_pCurrentPanel->m_pHandleIds[i];
        EnsureStrTable_14047FDC0();
        const char* str = LookupStr_14033D690(g_StrTable_14D40E7D0, &sym);
        m_pFileSelectionCombo->AddItem(str, nullptr);
    }

    if (m_pFileSelectionCombo->GetItemCount() < 2)
        m_pFileSelectionCombo->SetEnabled(false);

    void* slMem = MemAllocCall(0x318);
    if (slMem)
    {
        slMem = LabelCtor_1404AAA00(slMem, this, "StatusLabel", "[nothing currently selected]");
    }
    else
    {
        slMem = nullptr;
    }
    m_pStatusLabel = (PanelBase*)slMem;
    m_pStatusLabel->SetTextColorState(1);

    s32 w, h;
    PanelBase* status = m_pStatusLabel;
    IPanelMgr* panel = g_pVGuiPanel_14D40B358;
    auto get = panel->methods;
    get->GetSize(panel, status->GetVPanel(), &w, &h);
    int width = w;
    auto set = panel->methods;
    set->SetSize(panel, status->GetVPanel(), width, 18);

    void* dvMem = MemAllocCall(0x280);
    if (dvMem)
    {
        dvMem = DividerCtor_14049E3A0(dvMem, this, "Divider");
    }
    else
    {
        dvMem = nullptr;
    }
    m_pDivider = (PanelBase*)dvMem;

    void* acMem = MemAllocCall(0x790);
    if (acMem)
    {
        acMem = ComboBoxCtor_14049B3C0(acMem, this, nullptr, 30, false);
    }
    else
    {
        acMem = nullptr;
    }
    m_pAddPropertiesCombo = (PanelBase*)acMem;
    ResizePanel(m_pAddPropertiesCombo, 116, 18);
    m_pAddPropertiesCombo->SetNumberOfEditLines(3);

    void* c1Mem = MemAllocCall(0x7a0);
    if (c1Mem)
    {
        void* target = ((void* (*)(PanelListData*))m_pCurrentPanel->vtbl[0x50 / 8])(m_pCurrentPanel);
        c1Mem = NavComboCtor_140491260(c1Mem, this, nullptr, 15, false, true, target);
    }
    else
    {
        c1Mem = nullptr;
    }
    m_pAddControlButton = (PanelBase*)c1Mem;
    ResizePanel(m_pAddControlButton, 116, 18);
    m_pAddControlButton->SetNumberOfEditLines(3);

    void* c2Mem = MemAllocCall(0x7a0);
    if (c2Mem)
    {
        void* target = ((void* (*)(PanelListData*))m_pCurrentPanel->vtbl[0x50 / 8])(m_pCurrentPanel);
        c2Mem = NavComboCtor_140491260(c2Mem, this, nullptr, 15, false, false, target);
    }
    else
    {
        c2Mem = nullptr;
    }
    m_pAddControl2 = (PanelBase*)c2Mem;
    ResizePanel(m_pAddControl2, 116, 18);
    m_pAddControl2->SetNumberOfEditLines(3);

    void* ncMem = MemAllocCall(0x468);
    if (ncMem)
    {
        ncMem = ButtonCtor_140496FF0(ncMem, this, "NextChild", "Next", this, nullptr);
    }
    else
    {
        ncMem = nullptr;
    }
    m_pNextChild = (PanelBase*)ncMem;
    KeyValues* kvNext = new KeyValues("OnChangeChild", "direction", static_cast<s32>(KeyValues::ChildDirection::Next));
    m_pNextChild->SetCommand(kvNext);

    void* pcMem = MemAllocCall(0x468);
    if (pcMem)
    {
        pcMem = ButtonCtor_140496FF0(pcMem, this, "PrevChild", "Prev", this, nullptr);
    }
    else
    {
        pcMem = nullptr;
    }
    m_pPrevChild = (PanelBase*)pcMem;
    KeyValues* kvPrev = new KeyValues("OnChangeChild", "direction", KeyValues::ChildDirection::Previous);
    m_pPrevChild->SetCommand(kvPrev);

    s32 noneIdx = m_pAddPropertiesCombo->AddItem("None", nullptr);

    // Gather the registered factory names before sorting the add-control menu.
    CUtlVectorPtr names;
    _mm_storeu_si128((__m128i*)&names, _mm_setzero_si128());
    names.m_nGrowSize = 0;
    names.m_Size = 0;
    s32 count = 0;
    for (ListNode* node = g_FactoryList_14D40E7F8; node; node = node->next)
    {
        const char* n = node->name;
        s32 idx = count;
        UtlVecGrow_1401EE690(&names, 1);
        const char** namesBase = names.m_pMemory;
        auto& entry = namesBase[idx];
        count = names.m_Size;
        entry = n;
    }

    RBTree sorted;
    const auto indices = _mm_setr_epi32(-1, 0, -1, -1);
    sorted.m_LessFunc = StrLess_1401B33E0;
    _mm_storeu_si128((__m128i*)&sorted.m_pElements, _mm_castps_si128(_mm_setzero_ps()));
    sorted.m_nGrowSize = 0;
    sorted.m_pDebugElements = nullptr;
    _mm_storeu_si128((__m128i*)&sorted.m_Root, indices);

    if (count > 0)
    {
        const char** entry = names.m_pMemory;
        for (size_t i = static_cast<unsigned>(count); i; --i)
            RBTreeInsert_1404964A0(&sorted, entry++);
    }

    s32 it = sorted.m_Root;
    RBNode* const nodes = sorted.m_pElements;
    while (GetNode(nodes, it)->m_Left != -1)
        it = GetNode(nodes, it)->m_Left;

    while (it != -1)
    {
        auto* combo = m_pAddPropertiesCombo;
        auto table = combo->vtbl;
        reinterpret_cast<s32 (*)(PanelBase*, const char*, void*)>(table[0xa70 / 8])(combo, nodes[it].elem, nullptr);
        it = RBTreeNextInorder_1404965A0(&sorted, it);
    }

    m_pAddPropertiesCombo->ActivateItem(noneIdx);

    m_pExitButton = MakeButton(this, "ExitButton", "&Exit", nullptr, nullptr);
    ResizePanel(m_pExitButton, 64, 18);

    m_pSaveButton = MakeButton(this, "SaveButton", "&Save", nullptr, nullptr);
    ResizePanel(m_pSaveButton, 64, 18);

    m_pApplyButton = MakeButton(this, "ApplyButton", "&Apply", nullptr, nullptr);
    ResizePanel(m_pApplyButton, 64, 18);

    m_pReloadLocButton = MakeButton(this, "Localization", "&Reload Localization", nullptr, nullptr);
    ResizePanel(m_pReloadLocButton, 100, 18);

    m_pExitButton->SetCommandStr("Exit");
    m_pSaveButton->SetCommandStr("Save");
    m_pApplyButton->SetCommandStr("Apply");
    m_pReloadLocButton->SetCommand(new KeyValues(labels.reload, "ReloadLocalization"));

    m_pDeleteButton = MakeButton(this, "DeletePanelButton", "Delete", nullptr, nullptr);
    ResizePanel(m_pDeleteButton, 64, 18);
    m_pDeleteButton->SetCommandStr("DeletePanel");

    void* vbMem = MemAllocInline(0x498);
    if (vbMem)
    {
        vbMem = MenuButtonCtor_1404BB600(vbMem, this, "VarsButton", "Variables");
    }
    else
    {
        vbMem = nullptr;
    }
    m_pVarsButton = (PanelBase*)vbMem;
    ResizePanel(m_pVarsButton, 72, 18);
    m_pVarsButton->SetOpenDirection(2);

    // Expose the panel variables as clipboard commands when available.
    void* rttiObj = DynamicCast_14119FA5C(m_pCurrentPanel->m_pRTTI, 0, &g_RTTI_1428825B0, &g_RTTI_1428825D8, 0);
    KeyValues* varsRoot = nullptr;
    if (rttiObj && (varsRoot = GetPanelSettings_1404A07C0(rttiObj)) != nullptr && varsRoot->m_pSub != nullptr)
    {
        m_pVarsButton->SetEnabled(true);
        void* mMem = MemAllocInline(0x598);
        PanelBase* menu = nullptr;
        if (mMem)
        {
            mMem = MenuCtor_14050C1B0(mMem, m_pVarsButton, "VarsMenu");
            menu = (PanelBase*)mMem;
        }
        else
        {
            menu = nullptr;
        }
        for (KeyValues* kv = varsRoot->m_pSub; kv; kv = kv ? kv->m_pPeer : nullptr)
        {
            char buf[32];
            const char* keyStr = KeyValues::GetName(kv);
            FormatStr_14047CBE0(buf, 32, "%%%s%%", keyStr);
            KeyValues* cmd = new KeyValues(labels.clipboard, "SetClipboardText", "text", buf);
            const char* itemText = kv ? KeyValues::GetName(kv) : "";
            menu->AddMenuItemKV(itemText, cmd, this, nullptr);
        }
        m_pVarsButton->SetMenu(menu);
    }
    else
    {
        m_pVarsButton->SetEnabled(false);
    }

    m_pApplyButton->SetTabPosition(1);
    m_pBuildData->m_pPanel->SetTabPosition(2);
    m_pVarsButton->SetTabPosition(3);
    m_pDeleteButton->SetTabPosition(4);
    m_pAddPropertiesCombo->SetTabPosition(5);
    m_pSaveButton->SetTabPosition(6);
    m_pExitButton->SetTabPosition(7);
    m_pAddControlButton->SetTabPosition(8);
    m_pAddControl2->SetTabPosition(9);
    m_pPrevChild->SetTabPosition(10);
    m_pNextChild->SetTabPosition(11);
    m_pReloadLocButton->SetTabPosition(12);

    // Unlink active nodes before purging the tree storage.
    const int last = sorted.m_LastAlloc;
    if (last != -1)
    {
        const u32 capacity = static_cast<u32>(sorted.m_nAllocationCount);
        if (capacity != 0)
        {
            s32 head = sorted.m_FirstFree;
            s32 i = 0;
            do
            {
                if ((u32)i < (u32)capacity)
                {
                    if (i <= last)
                    {
                        auto* invalid = InvalidLinks();
                        const s64 index = static_cast<s64>(i);
                        RBNode* links = i != -1 ? &sorted.m_pElements[index] : invalid;
                        if (links->m_Left != i)
                        {
                            sorted.m_pElements[index].m_Right = head;
                            head = i;
                            sorted.m_pElements[index].m_Left = i;
                        }
                    }
                }
                if (i == last)
                    break;
                s32 next = i + 1;
                i = ((u32)next < (u32)capacity) ? next : -1;
            } while (i != -1);
            _addcarry_u32(0, head, 0, reinterpret_cast<unsigned*>(&sorted.m_FirstFree));
        }
    }
    if (sorted.m_nGrowSize >= 0 && sorted.m_pElements)
    {
        FreeAllocator()->Free(sorted.m_pElements);
        sorted.m_pElements = nullptr;
    }
    // The underlying CUtlMemory destructor checks for owned storage after Purge.
    if (sorted.m_nGrowSize >= 0 && PointerOps::ThroughSimd(sorted.m_pElements))
    {
        FreeAllocator()->Free(sorted.m_pElements);
    }
    if (names.m_nGrowSize >= 0 && names.m_pMemory)
    {
        FreeAllocator()->Free(names.m_pMemory);
        names.m_pMemory = nullptr;
    }
    // The vector uses the same two-step teardown as the tree.
    if (names.m_nGrowSize >= 0 && PointerOps::ThroughSimd(names.m_pMemory))
    {
        FreeAllocator()->Free(names.m_pMemory);
    }
}
} // namespace BuildModeDlgNS

// @decomp va=0x140491960 symbol=?CreateControls@BuildModeDialog@BuildModeDlgNS@@QEAAXXZ status=cleaned name=vgui::BuildModeDialog::CreateControls subsys=vgui_and_input
