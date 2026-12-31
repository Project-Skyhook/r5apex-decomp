#include <new>
// @decomp-ltcg
// @decomp va=0x1407508c0 symbol=VideoPanel_Ctor_1407508C0 size=1018 subsys=client_entities
// Constructs a VideoPanel instance, registers its VGUI maps, configures display defaults, and tracks it globally.

#include "tier0/platform.h"
#include "tier0/pointer_bits.h"
#include <cstddef>

namespace VideoPanel_1407508C0
{

struct IMemAlloc { void** vtable; };
struct IPanel { void** vtable; };
struct ISurface { void** vtable; };
struct ISchemeManager { void** vtable; };
struct IVGui { void** vtable; };

struct PanelMap { u8 pad00[0x28]; void* baseMap; void* getPanelName; };
struct KBMap { u8 pad00[0x20]; void* baseMap; void* getPanelName; };
struct P3Map { u8 pad00[0x28]; void* baseMap; u8 pad30[0x40]; void* getPanelName; };

struct PanelList
{
    void** m_pMemory;       // +0x00
    s64 m_nAllocCount;      // +0x08
    s64 m_nGrowSize;        // +0x10
    s32 m_nSize;            // +0x18
    u32 pad1c;              // +0x1c
};

#pragma pack(push, 1)
struct VideoPanel
{
    void** vtable;          // +0x000
    u8 pad008[0x60];
    void* m_pVPanel;        // +0x068
    u8 pad070[0x28];
    u32 m_nFlags;           // +0x098
    u8 pad09c[0x238];
    u16 m_h2d4;             // +0x2d4
    u8 pad2d6[0x0a];
    u64 m_q2e0;             // +0x2e0
    u64 m_q2e8;             // +0x2e8
    u64 m_q2f0;             // +0x2f0
    u64 m_q2f8;             // +0x2f8
    u64 m_q300;             // +0x300
    u8 pad308[0x14c];
    u64 m_q454;             // +0x454
    u64 m_q45c;             // +0x45c
    u32 m_d464;             // +0x464
    u64 m_q468;             // +0x468
    u8 pad470[0x04];
    u8 m_b474;              // +0x474
    u8 m_b475;              // +0x475
    u8 m_b476;              // +0x476
    u32 m_d477;             // +0x477
    u8 pad47b;              // +0x47b
    u32 m_d47c;             // +0x47c
    u64 m_q480;             // +0x480
};
#pragma pack(pop)
static_assert(offsetof(VideoPanel, m_pVPanel) == 0x68, "m_pVPanel");
static_assert(offsetof(VideoPanel, m_nFlags) == 0x98, "m_nFlags");
static_assert(offsetof(VideoPanel, m_h2d4) == 0x2d4, "m_h2d4");
static_assert(offsetof(VideoPanel, m_q454) == 0x454, "m_q454");
static_assert(offsetof(VideoPanel, m_b474) == 0x474, "m_b474");
static_assert(offsetof(VideoPanel, m_b476) == 0x476, "m_b476");
static_assert(offsetof(VideoPanel, m_d477) == 0x477, "m_d477");
static_assert(offsetof(VideoPanel, m_q480) == 0x480, "m_q480");

extern "C" void* g_vtbl_VideoPanel_141424398[];
extern "C" u8 g_bPanelMapInit_1696E26E5;
extern "C" u8 g_bKBMapInit_1696E2CC1;
extern "C" u8 g_bP3MapInit_1696E26E4;
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IPanel* g_pIPanel_14D40B358;
extern "C" ISurface* g_pISurface_14D40B3B0;
extern "C" ISchemeManager* g_pISchemeMgr_14D40B3A8;
extern "C" IVGui* g_pIVGui_14D40B3C0;
struct IVideoFactory { virtual void dtor() = 0; virtual void* Create(s32 id) = 0; };
extern "C" IVideoFactory* g_pVideoFactory_14D4EC358;
extern "C" PanelList g_VideoPanels_1647B4FB8;

extern "C" void EditablePanel_Ctor_14049E5B0(VideoPanel* self, void* parent, const char* name);
extern "C" void* VideoPanel_GetName_1407504C0();
extern "C" void* PanelMap_GetMgr_1404D4770();
extern "C" PanelMap* PanelMap_FindOrCreate_1404D4190(void* mgr, const char* name);
extern "C" void* KBMap_GetMgr_140489E10();
extern "C" KBMap* KBMap_FindOrCreate_140489AF0(void* mgr, const char* name);
extern "C" void* P3Map_GetMgr_1404D4800();
extern "C" P3Map* P3Map_FindOrCreate_1404D4540(void* mgr, const char* name);
extern "C" IMemAlloc* MemAlloc_Get_140462930();
extern "C" void Panel_SetBgColor_1404C49B0(VideoPanel* self, void* obj);
extern "C" void Panel_SetPaintBg_1404CE0C0(VideoPanel* self, bool enabled);
extern "C" void Panel_SetBoundsW_1404C8D80(VideoPanel* self, s32 w);
extern "C" void Panel_SetBoundsH_1404C8CD0(VideoPanel* self, s32 h);
extern "C" void Panel_SetMouseInput_1404CDFD0(VideoPanel* self, bool enabled);

static FORCEINLINE s64 UtlMemCalcAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
{
    if (nGrowSize)
    {
        s64 nTmp = nNewSize - 1;
        nAllocationCount = nTmp - (nTmp % nGrowSize) + nGrowSize;
    }
    else
    {
        if (!nAllocationCount)
            nAllocationCount = (31 + 8) / 8;
        while (nAllocationCount < nNewSize)
            nAllocationCount *= 2;
    }
    return nAllocationCount;
}

static FORCEINLINE void TrackPanel(VideoPanel* panel)
{
    s32 oldSize = g_VideoPanels_1647B4FB8.m_nSize;
    s64 nGrow = static_cast<s64>(oldSize + 1) - g_VideoPanels_1647B4FB8.m_nAllocCount;
    if (nGrow > 0 && g_VideoPanels_1647B4FB8.m_nGrowSize >= 0)
    {
        s64 nAllocationRequested = g_VideoPanels_1647B4FB8.m_nAllocCount + nGrow;
        s64 nNewAllocationCount = UtlMemCalcAlloc(
            g_VideoPanels_1647B4FB8.m_nAllocCount, g_VideoPanels_1647B4FB8.m_nGrowSize, nAllocationRequested);
        if (nNewAllocationCount < nAllocationRequested)
        {
            if (nNewAllocationCount == 0 && nAllocationRequested < 0)
            {
                nNewAllocationCount = -1;
            }
            else
            {
                while (nNewAllocationCount < nAllocationRequested)
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }
        g_VideoPanels_1647B4FB8.m_nAllocCount = nNewAllocationCount;
        if (g_VideoPanels_1647B4FB8.m_pMemory)
        {
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = MemAlloc_Get_140462930();
            using FnRealloc = void** (*)(IMemAlloc*, void**, size_t);
            g_VideoPanels_1647B4FB8.m_pMemory = reinterpret_cast<FnRealloc>(g_pMemAlloc_14D40B538->vtable[3])(
                g_pMemAlloc_14D40B538, g_VideoPanels_1647B4FB8.m_pMemory, static_cast<size_t>(g_VideoPanels_1647B4FB8.m_nAllocCount) * 8);
        }
        else
        {
            size_t bytes = static_cast<size_t>(nNewAllocationCount) * 8;
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = MemAlloc_Get_140462930();
            using FnAlloc = void** (*)(IMemAlloc*, size_t);
            g_VideoPanels_1647B4FB8.m_pMemory = reinterpret_cast<FnAlloc>(g_pMemAlloc_14D40B538->vtable[1])(
                g_pMemAlloc_14D40B538, bytes);
        }
    }
    void** base = g_VideoPanels_1647B4FB8.m_pMemory;
    ++g_VideoPanels_1647B4FB8.m_nSize;
    base[oldSize] = panel;
}

} // namespace VideoPanel_1407508C0

extern "C" DECOMP_NOINLINE VideoPanel_1407508C0::VideoPanel* VideoPanel_Ctor_1407508C0(
    VideoPanel_1407508C0::VideoPanel* self,
    s32 x,
    s32 y,
    s32 w,
    s32 h)
{
    using namespace VideoPanel_1407508C0;
    using FnGetVPanel = void* (*)(VideoPanel*);
    using FnSetFlag = void (*)(IPanel*, void*, bool);
    using FnSetPos = void (*)(IPanel*, void*, s32, s32);
    using FnGetScheme = u32 (*)(ISchemeManager*, const char*);
    using FnApplyScheme = void (*)(VideoPanel*, u32);
    using FnAddTick = void (*)(IVGui*, void*, s32);
    using FnCreateObj = void* (*)(void**, s32);
    using FnSurfaceVoid = void (*)(ISurface*);

    EditablePanel_Ctor_14049E5B0(self, nullptr, "VideoPanel");
    self->vtable = g_vtbl_VideoPanel_141424398;

    if (!g_bPanelMapInit_1696E26E5)
    {
        g_bPanelMapInit_1696E26E5 = 1;
        PanelMap* m = PanelMap_FindOrCreate_1404D4190(PanelMap_GetMgr_1404D4770(), "VideoPanel");
        m->getPanelName = reinterpret_cast<void*>(&VideoPanel_GetName_1407504C0);
        m->baseMap = PanelMap_FindOrCreate_1404D4190(PanelMap_GetMgr_1404D4770(), "vgui::EditablePanel");
    }
    if (!g_bKBMapInit_1696E2CC1)
    {
        g_bKBMapInit_1696E2CC1 = 1;
        KBMap* m = KBMap_FindOrCreate_140489AF0(KBMap_GetMgr_140489E10(), "VideoPanel");
        m->getPanelName = reinterpret_cast<void*>(&VideoPanel_GetName_1407504C0);
        m->baseMap = KBMap_FindOrCreate_140489AF0(KBMap_GetMgr_140489E10(), "vgui::EditablePanel");
    }
    if (!g_bP3MapInit_1696E26E4)
    {
        g_bP3MapInit_1696E26E4 = 1;
        P3Map* m = P3Map_FindOrCreate_1404D4540(P3Map_GetMgr_1404D4800(), "VideoPanel");
        m->getPanelName = reinterpret_cast<void*>(&VideoPanel_GetName_1407504C0);
        m->baseMap = P3Map_FindOrCreate_1404D4540(P3Map_GetMgr_1404D4800(), "vgui::EditablePanel");
    }

    self->m_h2d4 = 0xffffu;
    self->m_q2e0 = 0;
    self->m_q2e8 = 0;
    self->m_q2f0 = 0;
    self->m_q2f8 = 0;
    self->m_q300 = 0;
    self->m_q468 = 0;
    struct P474 { u8 a, b; FORCEINLINE P474() : a(0), b(1) {} };
    new (&self->m_b474) P474();
    self->m_d477 = 0;
    self->m_q454 = 0;
    self->m_q45c = 0;
    self->m_d464 = 0;
    self->m_d47c = 0;
    struct P476 { u8 c; FORCEINLINE P476() : c(1) {} };
    new (&self->m_b476) P476();
    self->m_q480 = 0;

    void* obj = g_pVideoFactory_14D4EC358->Create(5);
    Panel_SetBgColor_1404C49B0(self, obj);

    IPanel* ip1 = g_pIPanel_14D40B358;
    void** ipV1 = ip1->vtable;
    void* vp1 = reinterpret_cast<FnGetVPanel>(self->vtable[0])(self);
    reinterpret_cast<FnSetFlag>(ipV1[0xf0 / 8])(ip1, vp1, false);
    Panel_SetPaintBg_1404CE0C0(self, true);

    IPanel* ip2 = g_pIPanel_14D40B358;
    void** ipV2 = ip2->vtable;
    void* vp2 = reinterpret_cast<FnGetVPanel>(self->vtable[0])(self);
    reinterpret_cast<FnSetFlag>(ipV2[0x1a8 / 8])(ip2, vp2, false);
    reinterpret_cast<FnSurfaceVoid>(g_pISurface_14D40B3B0->vtable[0x3b8 / 8])(g_pISurface_14D40B3B0);
    IPanel* ip3 = g_pIPanel_14D40B358;
    void** ipV3 = ip3->vtable;
    void* vp3 = reinterpret_cast<FnGetVPanel>(self->vtable[0])(self);
    reinterpret_cast<FnSetFlag>(ipV3[0xf0 / 8])(ip3, vp3, true);

    self->m_nFlags = (self->m_nFlags & ~0x0cu) | 0x20u;
    Panel_SetBoundsW_1404C8D80(self, w);
    Panel_SetBoundsH_1404C8CD0(self, h);
    IPanel* ip4 = g_pIPanel_14D40B358;
    void** ipV4 = ip4->vtable;
    void* vp4 = reinterpret_cast<FnGetVPanel>(self->vtable[0])(self);
    reinterpret_cast<FnSetPos>(ipV4[0x10 / 8])(ip4, vp4, x, y);

    if (reinterpret_cast<FnGetScheme>(g_pISchemeMgr_14D40B3A8->vtable[0x28 / 8])(
            g_pISchemeMgr_14D40B3A8, "basemodui_scheme"))
    {
        ISchemeManager* sm = g_pISchemeMgr_14D40B3A8;
        void** vtbl = self->vtable;
        u32 scheme = reinterpret_cast<FnGetScheme>(sm->vtable[0x28 / 8])(sm, "basemodui_scheme");
        reinterpret_cast<FnApplyScheme>(vtbl[0x2d0 / 8])(self, scheme);
    }

    Panel_SetMouseInput_1404CDFD0(self, true);
    reinterpret_cast<FnAddTick>(g_pIVGui_14D40B3C0->vtable[0xa8 / 8])(
        g_pIVGui_14D40B3C0, self->m_pVPanel, 0);

    TrackPanel(self);
    return self;
}
