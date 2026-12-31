#include <string.h>
#include "tier0/index_bits.h"
#include "mathlib/vector.h"

namespace HudMenuReset
{
struct PanelMgr
{
    u8  pad00[0x2e4];
    u16 sym_2e4;
    u16 pad2e6;
    u16 sym_2e8;
    u16 sym_2ea;
    u16 sym_2ec;
    u16 sym_2ee;
};

static_assert(sizeof(Color32) == 4, "Packed panel color");
struct VguiPanel;
extern "C" PanelMgr* GetPanelMgr_1404847A0();
extern "C" void NotifyPanel_140487C80(PanelMgr* mgr, VguiPanel* panel, u32 sym, u32 arg);
extern "C" void ReleaseEntity_1406207F0(void* ent);

struct HudElem;
extern "C" void HudElement_SetPos_140981580(HudElem* elem, s32 x, s32 y);
extern "C" void HudElement_SetSize_140982DA0(HudElem* elem, s32 w, s32 h);

struct CEntInfo
{
    void* entity;
    u32   serial;
    u32   pad0c;
    u8    pad10[0x10];
};
extern "C" CEntInfo g_EntList_141F33F58[];

struct Vec3 { float x, y, z; };
extern "C" Vec3 g_DefaultVec_167215060;

struct VguiPanel
{
    void** vtbl;
    u8     pad08[0x134];
    s32    posX;     // +0x13c
    s32    posY;     // +0x140
    s32    sizeW;    // +0x144
    s32    sizeH;    // +0x148

    FORCEINLINE void SetVisible(bool v)
    {
        using Fn = void (*)(VguiPanel*, bool);
        ((Fn)vtbl[0x130 / 8])(this, v);
    }
    FORCEINLINE bool IsVisible()
    {
        using Fn = bool (*)(VguiPanel*);
        return ((Fn)vtbl[0x138 / 8])(this);
    }
    FORCEINLINE void SetColor218(Color32 color)
    {
        using Fn = void (*)(VguiPanel*, Color32);
        ((Fn)vtbl[0x218 / 8])(this, color);
    }
    FORCEINLINE bool CheckFlag628()
    {
        using Fn = bool (*)(VguiPanel*);
        return ((Fn)vtbl[0x628 / 8])(this);
    }
    FORCEINLINE void SetColor798(Color32 color)
    {
        using Fn = void (*)(VguiPanel*, Color32);
        ((Fn)vtbl[0x798 / 8])(this, color);
    }
};

struct HudElem
{
    u8         pad00[0x28];
    VguiPanel* panel;      // +0x28
    u8         pad30[0x70];
    u8         active;     // +0xa0
    u8         padA1[0x93];
    Color32      color;      // +0x134
};

struct ElemSlot
{
    HudElem* elem;
    u8       pad08[0x10];
};

static FORCEINLINE void ResetElem(HudElem* elem)
{
    if (!elem)
        return;

    const Color32 color = elem->color;
    VguiPanel* p = elem->panel;
    PanelMgr* mgr = GetPanelMgr_1404847A0();
    NotifyPanel_140487C80(mgr, p, mgr->sym_2e4, 0xffff);
    if (elem->panel->CheckFlag628())
        elem->panel->SetColor798(color);
    else
        elem->panel->SetColor218(color);

    p = elem->panel;
    mgr = GetPanelMgr_1404847A0();
    NotifyPanel_140487C80(mgr, p, mgr->sym_2e4, 0xffff);
    HudElement_SetPos_140981580(elem, elem->panel->posX, elem->panel->posY);

    p = elem->panel;
    mgr = GetPanelMgr_1404847A0();
    NotifyPanel_140487C80(mgr, p, mgr->sym_2e8, 0xffff);

    p = elem->panel;
    mgr = GetPanelMgr_1404847A0();
    NotifyPanel_140487C80(mgr, p, mgr->sym_2ea, 0xffff);
    HudElement_SetSize_140982DA0(elem, elem->panel->sizeW, elem->panel->sizeH);

    p = elem->panel;
    mgr = GetPanelMgr_1404847A0();
    NotifyPanel_140487C80(mgr, p, mgr->sym_2ec, 0xffff);

    p = elem->panel;
    mgr = GetPanelMgr_1404847A0();
    NotifyPanel_140487C80(mgr, p, mgr->sym_2ee, 0xffff);

    elem->active = 0;
    if (elem->panel->IsVisible())
        elem->panel->SetVisible(false);
}

struct HudMenuRaw
{
    u8       active;           // +0x00
    u8       pad01[3];
    s32      field_04;         // +0x04
    s32      field_08;         // +0x08
    s32      state;            // +0x0c
    s32      curGroup;         // +0x10
    float    field_14;         // +0x14
    float    field_18;         // +0x18
    u8       pad1c[0x14];
    ElemSlot grid[4][8][36];   // +0x30 .. +0x6c30
    ElemSlot slots_6c30[2];    // +0x6c30
    ElemSlot slots_6c60[2];    // +0x6c60
    ElemSlot slots_6c90[2];    // +0x6c90
    ElemSlot slots_6cc0[18];   // +0x6cc0
    HudElem* elem_6e70;        // +0x6e70
    u8       pad6e78[0x10];
    ElemSlot slots_6e88[4];    // +0x6e88 .. +0x6ee8
    u8       pad6ee8[0x30];
    u8       pad6f18[0x58];
    Vec3     positions[3];
    u8       pad6f94[0x24];
    ElemSlot extras[9];
    ElemSlot tail[6];
    u8       pad7120[0x78];

    DECOMP_NOINLINE void Reset();
};

static_assert(offsetof(HudMenuRaw, positions) == 0x6f70, "Menu positions");
static_assert(offsetof(HudMenuRaw, extras) == 0x6fb8, "Extra elements");
static_assert(offsetof(HudMenuRaw, tail) == 0x7090, "Tail elements");

template <typename Value>
static FORCEINLINE void StoreUnaligned(void* destination, Value value)
{
    memcpy(destination, &value, sizeof(value));
}

DECOMP_NOINLINE void HudMenuRaw::Reset()
{
    if (!active)
        return;

    s32 prevState = state;
    state = 7;
    active = 0;
    field_04 = 0;
    field_08 = -1;
    field_14 = -1.0f;
    field_18 = -1.0f;
    ((u8*)this)[0x6ed8] = 0;
    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x6f18, static_cast<s32>(0));
    ((u8*)this)[0x6f1c] = 0;

    const u64 selected = ((prevState == 5 || prevState == 6) ? 2 : 0);
    const s64 cursor = curGroup;
    u64 combined;
    _addcarry_u64(0, selected, static_cast<u64>(cursor), &combined);
    const s64 groupIdx = static_cast<s64>(combined);
    curGroup = -1;

    for (s32 g = 0; g < 8; ++g)
    {
        for (s32 k = 0; k < 36; ++k)
            ResetElem(grid[groupIdx][g][k].elem);
    }

    for (s32 k = 0; k < 2; ++k)
        ResetElem(slots_6c30[k].elem);
    for (s32 k = 0; k < 2; ++k)
        ResetElem(slots_6c60[k].elem);
    for (s32 k = 0; k < 2; ++k)
        ResetElem(slots_6c90[k].elem);
    for (s32 k = 0; k < 18; ++k)
        ResetElem(slots_6cc0[k].elem);

    ResetElem(elem_6e70);

    for (s32 k = 0; k < 4; ++k)
        ResetElem(slots_6e88[k].elem);

    u32 hInput;
    memcpy(&hInput, reinterpret_cast<const byte*>(this) + 0x6f5c, sizeof(hInput));
    const u32 h = IndexOps::ThroughCarry(hInput);
    if (h != 0xffffffffu)
    {
        u64 index;
        _addcarry_u64(0, static_cast<u16>(h), 0, &index);
        CEntInfo* info = &g_EntList_141F33F58[index];
        if (info->serial == (h >> 16) && info->entity)
            ReleaseEntity_1406207F0(info->entity);
    }
    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x6f5c, static_cast<s64>(-1));
    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x6f68, static_cast<s64>(-1));

    Vec3* v0 = &positions[0];
    v0->x = g_DefaultVec_167215060.x;
    v0->y = g_DefaultVec_167215060.y;
    v0->z = g_DefaultVec_167215060.z;
    Vec3* v1 = &positions[1];
    v1->x = g_DefaultVec_167215060.x;
    v1->y = g_DefaultVec_167215060.y;
    v1->z = g_DefaultVec_167215060.z;
    Vec3* v2 = &positions[2];
    v2->x = g_DefaultVec_167215060.x;
    v2->y = g_DefaultVec_167215060.y;
    v2->z = g_DefaultVec_167215060.z;

    HudElem* firstExtra = extras[0].elem;
    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x6f94, static_cast<s64>(-1));
    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x6f9c, static_cast<s32>(0));
    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x6fa0, static_cast<s64>(0));

    ResetElem(firstExtra);
    ResetElem(extras[1].elem);
    ResetElem(extras[2].elem);
    ResetElem(extras[3].elem);
    ResetElem(extras[4].elem);
    ResetElem(extras[5].elem);
    ResetElem(extras[6].elem);
    ResetElem(extras[7].elem);
    ResetElem(extras[8].elem);

    for (s32 k = 0; k < 6; ++k)
        ResetElem(tail[k].elem);

    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x7130, static_cast<s64>(0));
    StoreUnaligned(reinterpret_cast<byte*>(this) + 0x7158, static_cast<s64>(0));
}
} // namespace HudMenuReset

// @decomp va=0x140963a50 symbol=?Reset@HudMenuRaw@HudMenuReset@@QEAAXXZ status=cleaned name=HudMenu::Reset subsys=hud_and_rui
