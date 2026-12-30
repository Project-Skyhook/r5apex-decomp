// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <float.h>
#include <string.h>
#include "vscript/script_numeric.h"

// --- Merged from zqui_hud_fraction.cpp ---
namespace src_m0 {
// HUD panels: updates a fraction value with panel index validation.
extern "C" void Warning_1408DDB70(const char*, ...);

namespace
{
struct PanelValues
{
    float values[5];
    bool dirty[5];
};

template<int offset>
FORCEINLINE void SetFraction(byte* self, int index, float value)
{
    if (unsigned(index) <= 4)
    {
        auto panels = reinterpret_cast<PanelValues*>(self + offset);
        auto low = _mm_max_ss(_mm_set_ss(value), _mm_setzero_ps());
        panels->values[index] = _mm_cvtss_f32(_mm_min_ss(low, _mm_set_ss(1.0f)));
        panels->dirty[index] = true;
    }
    else
        Warning_1408DDB70("Invalid panel index %d\n", index);
}
}

// @decomp va=0x14096c040 symbol=Hud_SetFraction_14096C040 status=cleaned name=Hud_SetFraction_96C040 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetFraction_14096C040(byte* self, int index, float value)
{
    SetFraction<0x14a4>(self, index, value);
}

// @decomp va=0x14096c0a0 symbol=Hud_SetFraction_14096C0A0 status=cleaned name=Hud_SetFraction_96C0A0 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_SetFraction_14096C0A0(byte* self, int index, float value)
{
    SetFraction<0x14c0>(self, index, value);
}
} // namespace src_m0

// --- Merged from zqui_hud_friendly.cpp ---
namespace src_m1 {
namespace {
struct Label;
struct Methods
{
    void* slots[5];
    void (*Repaint)(Label*);
    void* slots2[66];
    void (*Layout)(Label*, bool, bool);
    void* slots3[183];
    void (*SetHotkey)(Label*, u16);
    void* slots4[15];
    u16 (*FindWide)(Label*, const wchar_t*);
    u16 (*FindNarrow)(Label*, const char*);
};
struct Localize
{
    struct Table
    {
        void* slots[11];
        const wchar_t* (*Find)(Localize*, const char*);
    }* methods;
};
extern "C" Localize* g_Localize_14D40B388;
struct Image;
struct Label
{
    Methods* methods;
    byte pad[0x280];
    Image* text;
    void* images;
    s64 capacity, grow;
    int count;
    byte pad2[12];
    void* font;
    int style;
    int index;
    void* unused;
    s64 target;
    byte pad3[0x21];
    bool wrap, currentWrap, center, currentCenter;
};
extern "C" void SetText_1404FEE10(Image*, const char*, const char**, int);
extern "C" int Format_14047CBE0(char*, int, const char*, ...);
static FORCEINLINE void Update(Label* label, const char* token, const char** args, int count)
{
    const char* arg;
    if (count)
        arg = *args;
    SetText_1404FEE10(label->text, token, count ? &arg : nullptr, count);
    auto methods = label->methods;
    methods->SetHotkey(label, *token == '#'
        ? label->methods->FindWide(label, g_Localize_14D40B388->methods->Find(g_Localize_14D40B388, token))
        : label->methods->FindNarrow(label, token));
    label->currentWrap = label->wrap;
    label->currentCenter = label->center;
    label->methods->Layout(label, false, false);
    label->methods->Repaint(label);
}
struct Hud {
    byte pad[32];
    Label* label;
    int last;
    bool alternate;
};
struct Player {
    byte pad[0x3f0];
    int team;
};
struct Entry {
    Player* player;
    int serial;
    byte pad[20];
};
struct Handle {
    u16 id, serial;
};
struct Team {
    byte pad[0xa00];
    int score, alternate;
    byte unused[12];
    int id;
};
struct Scores {
    int score, alternate;
    byte unused[16];
};
extern "C" Handle local_14172E9CC;
extern "C" Entry entries_141F33F58[];
extern "C" Team** teams_16447CB18;
extern "C" int count_16447CB30;
extern "C" bool active_168590B18[];
extern "C" Scores scores_1681A0F30[];
static FORCEINLINE Team* Find(int id)
{
    for (int i = 0; i < count_16447CB30; ++i)
        if (teams_16447CB18[i]->id == id)
            return teams_16447CB18[i];
    return nullptr;
}
}

// @decomp va=0x140970360 symbol=Hud_Friendly_140970360 status=cleaned name=HudAutoText::UpdateFriendlyTeamScore subsys=hud_and_rui
extern "C" void Hud_Friendly_140970360(Hud* self)
{
    unsigned handle;
    memcpy(&handle, &local_14172E9CC, sizeof(handle));
    if (handle == ~0u)
        return;
    auto& entry = entries_141F33F58[u16(handle)];
    if (entry.serial != static_cast<volatile Handle&>(local_14172E9CC).serial || !entry.player)
        return;
    int localTeam = entry.player->team;
    int score = 0x7fffffff;
    _ReadWriteBarrier();
    if (auto team = Find(localTeam))
    {
        int id = team->id;
        int slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(id));
        if (self->alternate)
            score = unsigned(id) <= 3 && active_168590B18[slot] ? scores_1681A0F30[slot].alternate : team->alternate;
        else
            score = unsigned(id) <= 3 && active_168590B18[slot] ? scores_1681A0F30[slot].score : team->score;
    }
    if (self->last == score)
        return;
    self->last = score;
    if (score == 0x7fffffff)
        Update(self->label, "", nullptr, 0);
    else
    {
        char text[10];
        Format_14047CBE0(text, sizeof(text), "%d", score);
        const char* arg = text;
        Update(self->label, "#HudAutoText_FriendlyTeamScore", &arg, 1);
    }
}

template<bool Alternate>
FORCEINLINE float GetLocalScore()
{
    u32 handle;
    memcpy(&handle, &local_14172E9CC, sizeof(handle));
    if (handle == ~0u)
        return 0.0f;
    auto& entry = entries_141F33F58[u16(handle)];
    if (entry.serial != static_cast<volatile Handle&>(local_14172E9CC).serial || !entry.player)
        return 0.0f;

    // A local player in the match has an entry in the team list.
    const int localTeam = entry.player->team;
    Team* team = Find(localTeam);
    int id = team->id;
    int slot = _mm_cvtsi128_si32(_mm_cvtsi32_si128(id));
    int score;
    if (unsigned(id) <= 3 && active_168590B18[slot])
        score = Alternate ? scores_1681A0F30[slot].alternate : scores_1681A0F30[slot].score;
    else
        score = Alternate ? team->alternate : team->score;
    return _mm_cvtss_f32(_mm_cvtepi32_ps(_mm_cvtsi32_si128(score)));
}

// @decomp va=0x140905b30 symbol=LocalTeamScore status=cleaned name=LocalTeamScore subsys=client_entities
extern "C" float LocalTeamScore()
{
    return GetLocalScore<false>();
}

// @decomp va=0x140905c00 symbol=LocalTeamAlternateScore status=cleaned name=LocalTeamAlternateScore subsys=client_entities
extern "C" float LocalTeamAlternateScore()
{
    return GetLocalScore<true>();
}
} // namespace src_m1

// --- Merged from zqui_hud_handle.cpp ---
namespace src_m2 {
// Client UI: releases a script handle stored in HUD state.

namespace
{
struct HudState
{
    byte reserved[0x224];
    unsigned handle;
};
struct ClientEntity
{
    byte reserved[0x58];
    byte flags;
};
struct EntitySlot
{
    ClientEntity* entity;
    unsigned serial;
    byte reserved[20];
};
struct ScriptArgument
{
    void* instance;
    unsigned data;
    u16 flags;
    u16 type;
};
extern "C" EntitySlot g_Entities_141F33F58[];
extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_Callback_1417223A8;
extern "C" void* T13_7D9330(ClientEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x14099e310 symbol=ReleaseHandle_14099E310 status=cleaned name=ReleaseHandle subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ReleaseHandle_14099E310(HudState* state)
{
    unsigned handle = state->handle;
    if (handle == ~0u)
        return;

    EntitySlot& slot = g_Entities_141F33F58[u16(handle)];
    void* instance = (slot.serial == handle >> 16 && slot.entity && !(slot.entity->flags & 1))
        ? T13_7D9330(slot.entity) : nullptr;

    if (void* callback = g_Callback_1417223A8)
    {
        ScriptArgument arg;
        arg.flags = 0;
        arg.type = 0x23;
        arg.instance = instance;
        CallScript_141055BF0(g_ClientVM_14D4D9700, callback, &arg, 1, nullptr, nullptr);
    }
    state->handle = ~0u;
}
} // namespace src_m2

// --- Merged from zqui_hud_items.cpp ---
namespace src_m3 {
// HUD panels: allocates a HUD item and unlinks a listener node.
namespace
{
struct Item
{
    const void* methods;
    int handle, id;
    s16 index;
    byte pad[14];
    void* owner;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual Item* Allocate(size_t) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" const void* g_ItemTable_141494180[];

struct Listener
{
    const void* methods;
    void* owner;
    Listener* next;
    Listener* previous;
};
extern "C" Listener* g_Head_14D4E6D00;
extern "C" const void* g_ListenerTable_141491D48[];
}

// @decomp va=0x140969a20 symbol=Hud_NewItem_140969A20 status=cleaned name=Hud_NewItem subsys=hud_and_rui
extern "C" DECOMP_NOINLINE Item* Hud_NewItem_140969A20()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc();
    Item* item = g_Allocator_14D40B538->Allocate(sizeof(Item));
    if (item)
    {
        item->methods = g_ItemTable_141494180;
        item->handle = -1;
        item->id = -1;
        item->index = -1;
        item->owner = nullptr;
        return item;
    }
    return nullptr;
}

// @decomp va=0x140973670 symbol=Hud_UnlinkListener_140973670 status=cleaned name=Hud_UnlinkListener subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void Hud_UnlinkListener_140973670(Listener* self)
{
    self->methods = g_ListenerTable_141491D48;
    _ReadWriteBarrier();
    if (self->next || self->previous || g_Head_14D4E6D00 == self)
    {
        if (auto next = self->next)
            next->previous = self->previous;
        if (auto prev = self->previous)
            prev->next = self->next;
        if (g_Head_14D4E6D00 == self)
            g_Head_14D4E6D00 = self->next;
        self->next = nullptr;
        self->previous = nullptr;
    }
}
} // namespace src_m3

// --- Merged from zqui_hud_listfocus.cpp ---
namespace src_m4 {
namespace {
struct Item {
    struct Methods {
        void* (*Handle)(Item*);
        void* slots1[28];
        void* slots29[158];
        void (*Focus)(Item*);
    }* methods;
};
struct Listener {
    struct Methods {
        void* slot;
        void (*Notify)(Listener*, int);
    }* methods;
};
struct List {
    struct Methods {
        void* slots[24];
        const char* (*Name)(List*);
        void* slots25[47];
        void (*InvalidateLayout)(List*, bool, bool);
        void* slots73[196];
        bool (*Select)(List*, u16, int, bool, bool, bool);
    }* methods;
    byte pad0[16];
    int direction;
    byte pad[0x134];
    Listener* listeners[2];
    byte pad2[0x178];
    int depth;
    int unused;
    s64 saved;
    Item** items;
    byte pad3[16];
    int count;
    byte pad4[0x8c];
    Item* selected;
};
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[78];
        Item* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" PanelSystem* panels_14D40B358;
extern "C" void BaseFocus_1404D3460(List*);
extern "C" List* Up_1404D3A90(List*);
extern "C" List* Down_1404D3930(List*);
extern "C" List* Left_1404D3E40(List*, bool);
extern "C" List* Right_1404D3BF0(List*, bool);
struct Input { byte pad[0x34c]; int user; };
extern "C" Input* input_14D4DCFE8;
extern "C" int Convert_140229970(int, int);
extern "C" void Key_1404C72B0(List*, int);
}

// @decomp va=0x1409438c0 symbol=List_Focus_1409438C0 status=cleaned name=PanelList::NavigateTo subsys=hud_and_rui
extern "C" void List_Focus_1409438C0(List* self)
{
    if (self->depth++ < 1)
    {
        s64 saved;
        if (!self->selected)
            saved = -1;
        else
        {
            void* handle = self->selected->methods->Handle(self->selected);
            saved = vgui_14D40B3C0->methods->MakeHandle(vgui_14D40B3C0, handle);
        }
        self->saved = saved;
    }
    BaseFocus_1404D3460(self);
    if (self->selected)
    {
        for (int i = 0; i < self->count; ++i)
        {
            if (self->selected == self->items[i])
            {
                self->methods->Select(self, i, 1, true, true, false);
                self->selected->methods->Focus(self->selected);
                goto done;
            }
        }
    }
    self->selected = nullptr;
    {
        int direction = self->direction;
        int key;
        if (self->count > 0)
        {
            if (direction)
            {
                if (self->methods->Select(self, 0, 1, true, true, false) || Up_1404D3A90(self) == self)
                    goto done;
                key = 0x105;
            }
            else
            {
                if (self->methods->Select(self, self->count - 1, 0, true, true, false) || Down_1404D3930(self) == self)
                    goto done;
                key = 0x106;
            }
        }
        else
        {
            switch (direction)
            {
            case 0:
                if (Down_1404D3930(self) && Down_1404D3930(self) != self)
                    key = 0x106;
                else if (Up_1404D3A90(self) && Up_1404D3A90(self) != self)
                    key = 0x105;
                else
                    key = 0x106;
                break;
            case 2:
                if (Right_1404D3BF0(self, false) && Right_1404D3BF0(self, false) != self)
                    key = 0x104;
                else if (Left_1404D3E40(self, false) && Left_1404D3E40(self, false) != self)
                    key = 0x103;
                else
                    key = 0x104;
                break;
            case 3:
                if (Left_1404D3E40(self, false) && Left_1404D3E40(self, false) != self)
                    key = 0x103;
                else if (Right_1404D3BF0(self, false) && Right_1404D3BF0(self, false) != self)
                    key = 0x104;
                else
                    key = 0x103;
                break;
            default:
                if (Up_1404D3A90(self) && Up_1404D3A90(self) != self)
                    key = 0x105;
                else if (Down_1404D3930(self) && Down_1404D3930(self) != self)
                    key = 0x106;
                else
                    key = 0x105;
                break;
            }
        }
        Key_1404C72B0(self, Convert_140229970(key, input_14D4DCFE8->user));
    }
done:
    if (--self->depth <= 0)
    {
        void* handle = vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, self->saved);
        Item* previous = !handle ? nullptr : panels_14D40B358->methods->GetPanel(panels_14D40B358, handle, "ClientDLL");
        if (self->selected != previous)
        {
            for (int i = 0; i < 2; ++i)
            {
                auto listener = self->listeners[i];
                if (listener)
                    listener->methods->Notify(listener, 3);
            }
        }
    }
}
} // namespace src_m4

// --- Merged from zqui_hud_offset.cpp ---
namespace src_m5 {
// ---------------------------------------------------------------------------
// HUD element position, size, and Squirrel array getters
// ---------------------------------------------------------------------------

namespace HudOffsetApi
{

struct SQArrayHandle
{
    void* pObj;
    u32   pad0;
    u32   flags;
};

struct IVGuiPanel
{
    virtual void vf000() = 0;
    virtual void vf008() = 0;
    virtual void SetPos(void* vp, int x, int y) = 0;         // +0x10
    virtual void GetPos(void* vp, int& x, int& y) = 0;       // +0x18
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0;
    virtual void SetSize(void* vp, int w, int h) = 0;        // +0x58
    virtual void GetSize(void* vp, int& w, int& h) = 0;      // +0x60
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void GetMinSize(void* vp, int& w, int& h) = 0;   // +0x98
    virtual void GetMaxSize(void* vp, int& w, int& h) = 0;   // +0xa0
};

struct PanelBase
{
    virtual void* GetVPanel() = 0;                           // +0x000
    virtual void vf008() = 0; virtual void vf010() = 0; virtual void vf018() = 0;
    virtual void vf020() = 0; virtual void vf028() = 0; virtual void vf030() = 0;
    virtual void vf038() = 0; virtual void vf040() = 0; virtual void vf048() = 0;
    virtual void vf050() = 0; virtual void vf058() = 0; virtual void vf060() = 0;
    virtual void vf068() = 0; virtual void vf070() = 0; virtual void vf078() = 0;
    virtual void vf080() = 0; virtual void vf088() = 0; virtual void vf090() = 0;
    virtual void vf098() = 0; virtual void vf0a0() = 0; virtual void vf0a8() = 0;
    virtual void vf0b0() = 0; virtual void vf0b8() = 0; virtual void vf0c0() = 0;
    virtual void vf0c8() = 0;
    virtual u32 GetScheme() = 0;                             // +0x0d0

    inline void GetPosV(int& x, int& y);
    inline void SetPosV(int x, int y);
    inline void GetSizeV(int& w, int& h);
    inline void GetMinSizeV(int& w, int& h);
    inline void GetMaxSizeV(int& w, int& h);
};

struct AnimSystem
{
    u8  pad_00[0x2e8];
    u16 symXPos; // +0x2e8
    u16 symYPos; // +0x2ea
};

struct HudCtx
{
    u8    pad_00[0xfa20];
    void* m_pScriptMgr; // +0xfa20
};

struct HudElement
{
    u8         pad_00[0x28];
    PanelBase* m_pPanel; // +0x28
    u8         pad_30[0x08];
    HudCtx*    m_pCtx;   // +0x38
};

} // namespace HudOffsetApi

using namespace HudOffsetApi;

extern "C"
{
    extern IVGuiPanel* g_PanelManager_14D40B358;

    AnimSystem* GetHudAnimSystem_1404847A0();
    void CancelHudAnim_140487C80(AnimSystem* sys, PanelBase* panel, u16 sym, u16 flags);
    void SQ_CreateArray_hg(void* mgr, SQArrayHandle* out, bool flag);
    void SQ_PushIntPair_hg(void* mgr, SQArrayHandle* arr, int a, int b);
}

inline void PanelBase::GetPosV(int& x, int& y)
{
    IVGuiPanel* pV = g_PanelManager_14D40B358;
    pV->GetPos(GetVPanel(), x, y);
}

inline void PanelBase::SetPosV(int x, int y)
{
    IVGuiPanel* pV = g_PanelManager_14D40B358;
    pV->SetPos(GetVPanel(), x, y);
}

// @decomp va=0x140981c40 symbol=HudElement_OffsetY status=cleaned name=HudElement_OffsetY subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElement_OffsetY(HudElement* self, int newY)
{
    int x, y;
    self->m_pPanel->GetPosV(x, y);
    self->m_pPanel->SetPosV(x, y + newY);
    PanelBase* p = self->m_pPanel;
    AnimSystem* sys = GetHudAnimSystem_1404847A0();
    CancelHudAnim_140487C80(sys, p, sys->symYPos, 0xffff);
}
} // namespace src_m5

// --- Merged from zqui_hud_point.cpp ---
namespace src_m6 {
// HUD entities: updates a point push state from globals.
namespace
{
struct Globals
{
    byte pad[0x10];
    float time;
};
struct PointPush
{
    struct Methods
    {
        void* reserved[116];
        void (*SetNextThink)(PointPush*, float);
    }* methods;
};
extern "C" Globals* g_Globals_14171F448;
extern "C" void BaseUpdate_14061DE50(byte*, int);
}

// @decomp va=0x140951c90 symbol=PointPush_Update_140951C90 status=cleaned name=PointPush_Update subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void PointPush_Update_140951C90(byte* networkable, int type)
{
    BaseUpdate_14061DE50(networkable, type);
    if (type == 1)
    {
        auto entity = reinterpret_cast<PointPush*>(networkable - 0x18);
        entity->methods->SetNextThink(entity, g_Globals_14171F448->time + 0.05f);
    }
}
} // namespace src_m6

// --- Merged from zqui_hud_record.cpp ---
namespace src_m7 {
// Source Tier1: CUtlVector typed growth and insertion template instantiations


namespace
{

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc;
extern "C" IMemAlloc* CreateGlobalMemAlloc();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlMemory
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = InitCount;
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
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, m_nAllocationCount * sizeof(T));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }
};

template <typename T, s64 InitCount = (31 + (s64)sizeof(T)) / (s64)sizeof(T)>
struct CUtlVector
{
    CUtlMemory<T, InitCount> m_Memory; // +0x00
    s32                      m_Size;   // +0x18

    FORCEINLINE s32 AddToTailNoInit()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        m_Size++;
        return elem;
    }
};

struct HudRecord
{
    u64 fields[8];
    bool active;
};
static_assert(sizeof(HudRecord) == 72, "HudRecord size");
}

// @decomp va=0x140950310 symbol=AppendHudRecord_140950310 status=cleaned name=AppendHudRecord subsys=hud_and_rui
extern "C" DECOMP_NOINLINE int AppendHudRecord_140950310(CUtlVector<HudRecord>* self)
{
    int index = self->AddToTailNoInit();
    HudRecord& record = self->m_Memory.m_pMemory[index];
    record.fields[3] = record.fields[2] = record.fields[1] = record.fields[0] = 0;
    record.fields[7] = record.fields[6] = record.fields[5] = record.fields[4] = 0;
    record.active = true;
    return index;
}
} // namespace src_m7

// --- Merged from zqui_hud_removeitem.cpp ---
namespace src_m8 {
namespace {
struct Item {
    struct Methods {
        void* (*Handle)(Item*);
        void* slots1[28];
        void (*Delete)(Item*);
    }* methods;
};
struct Listener {
    struct Methods {
        void* slot;
        void (*Notify)(Listener*, int);
    }* methods;
};
struct List {
    struct Methods {
        void* slots[24];
        const char* (*Name)(List*);
        void* slots25[47];
        void (*InvalidateLayout)(List*, bool, bool);
        void* slots73[196];
        bool (*Select)(List*, u16, int, bool, bool, bool);
    }* methods;
    byte pad[0x148];
    Listener* listeners[2];
    byte pad2[0x178];
    int depth;
    int unused;
    s64 saved;
    Item** items;
    byte pad3[16];
    int count;
    byte pad4[0x8c];
    Item* selected;
};
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[78];
        Item* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};
struct KeySystem {
    struct Methods {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
    }* methods;
};
struct KeyValues;
extern "C" VGui* vgui_14D40B3C0;
extern "C" PanelSystem* panels_14D40B358;
extern "C" KeySystem keys_141F105C0;
extern "C" KeyValues* Message_140472DC0(void*, const char*, const char*, const char*);
extern "C" void Post_1404C4FB0(List*, KeyValues*);
extern "C" void Update_1409442B0(List*);
}

// @decomp va=0x140941750 symbol=List_RemoveItem_140941750 status=cleaned name=PanelList::RemoveItem subsys=hud_and_rui
extern "C" bool List_RemoveItem_140941750(List* self, u16 index, bool destroy)
{
    if (index >= self->count)
        return false;
    if (self->selected == self->items[index])
    {
        _ReadWriteBarrier();
        if (self->depth++ < 1)
        {
            s64 saved;
            if (!self->selected)
                saved = -1;
            else
            {
                void* handle = self->selected->methods->Handle(self->selected);
                saved = vgui_14D40B3C0->methods->MakeHandle(vgui_14D40B3C0, handle);
            }
            self->saved = saved;
        }
        if (!self->methods->Select(self, 0 < index ? index - 1 : 0, 1, true, false, false) &&
            !self->methods->Select(self, index < self->count - 1 ? index + 1 : self->count - 1, 0, true, false, false))
            self->selected = nullptr;
        if (--self->depth <= 0)
        {
            void* handle = vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, self->saved);
            Item* previous = !handle ? nullptr : panels_14D40B358->methods->GetPanel(panels_14D40B358, handle, "ClientDLL");
            if (self->selected != previous)
            {
                for (int i = 0; i < 2; ++i)
                {
                    auto listener = self->listeners[i];
                    if (listener)
                        listener->methods->Notify(listener, 3);
                }
            }
        }
    }
    Update_1409442B0(self);
    if (destroy)
        self->items[index]->methods->Delete(self->items[index]);
    ptrdiff_t remaining = self->count - index - 1;
    if (remaining > 0)
        memmove(&self->items[_mm_cvtsi128_si32(_mm_cvtsi32_si128(index))], &self->items[index + 1], remaining * sizeof(Item*));
    --self->count;
    self->methods->InvalidateLayout(self, false, false);
    void* memory = keys_141F105C0.methods->Allocate(&keys_141F105C0, 80);
    auto message = memory ? Message_140472DC0(memory, "OnItemRemoved", "panelName", self->methods->Name(self)) : nullptr;
    Post_1404C4FB0(self, message);
    return true;
}
} // namespace src_m8

// --- Merged from zqui_hud_reset.cpp ---
namespace src_m9 {
// Client UI: clears all HUD entry slots and resets global HUD state.

namespace
{
struct HudEntries
{
    byte active[80];
    byte records[0x2d0];
    float value;
    float state[3];

    FORCEINLINE void Reset();
};

struct HudState
{
    byte reserved[0x224];
    int handle;
};

extern "C" HudEntries g_Entries_1655B7EC0[3];
extern "C" HudState g_State_1423356E0;
extern "C" void ReleaseHandle_14099E310(HudState*);

FORCEINLINE void HudEntries::Reset()
{
    memset(active, 0, sizeof(active));
    state[0] = 0.0f;
    state[1] = 0.0f;
    state[2] = 0.0f;
    value = 0.0f;
}
}

// @decomp va=0x14099e3b0 symbol=ResetHudEntries_14099E3B0 status=cleaned name=ResetHudEntries subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void ResetHudEntries_14099E3B0()
{
    g_Entries_1655B7EC0[0].Reset();
    g_Entries_1655B7EC0[1].Reset();
    g_Entries_1655B7EC0[2].Reset();
    ReleaseHandle_14099E310(&g_State_1423356E0);
    g_State_1423356E0.handle = -1;
}
} // namespace src_m9

// --- Merged from zqui_hud_select.cpp ---
namespace src_m10 {
namespace
{
struct KeySystem
{
    struct Methods
    {
        void* slot;
        void* (*Allocate)(KeySystem*, size_t);
        void* slots[8];
        int (*InternName)(KeySystem*, int*, const char*, bool);
    }* methods;
};
extern "C" KeySystem g_KeySystem_141F105C0;

struct KeyValues
{
    u32 keyName;
    u32 reserved;
    void* narrowValue;
    void* wideValue;
    void* data;
    u64 reserved2;
    u32 type;
    u32 reserved3;
    KeyValues* child;
    KeyValues* sibling;
    KeyValues* chain;
    u64 reserved4;

    FORCEINLINE static void* operator new(size_t size)
    {
        return g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, size);
    }

    FORCEINLINE KeyValues(const char* name)
    {
        keyName &= 0xff000000u;
        reinterpret_cast<byte*>(&keyName)[3] = 0;
        type = 0;
        sibling = nullptr;
        child = nullptr;
        chain = nullptr;
        narrowValue = nullptr;
        wideValue = nullptr;
        data = nullptr;
        int foldedSymbol = -1;
        int symbol = g_KeySystem_141F105C0.methods->InternName(&g_KeySystem_141F105C0, &foldedSymbol, name, true);
        keyName = (keyName & 0xff000000u) | (foldedSymbol & 0xffffff);
        reinterpret_cast<byte*>(&keyName)[3] = static_cast<byte>(symbol);
        reinterpret_cast<u16*>(&type)[1] = static_cast<u16>(symbol >> 8);
    }
};

struct Item {
    struct Methods {
        void* (*Handle)(Item*);
        void* slots1[37];
        void (*Show)(Item*, bool);
        void* slots39[24];
        bool (*Enabled)(Item*);
        void* slots64[123];
        void (*Focus)(Item*);
        void (*Blur)(Item*);
        void* slots189[50];
        void (*Scroll)(Item*, int);
    }* methods;
};
struct Listener {
    struct Methods {
        void* slot;
        void (*Notify)(Listener*, int);
    }* methods;
};
struct List {
    struct Methods {
        void* slots[24];
        const char* (*Name)(List*);
        void* slots25[19];
        void (*Post)(List*, void*, KeyValues*, float);
        void* slot45;
        Item* (*Parent)(List*);
        void* slots47[224];
        void (*Selected)(List*, u16);
    }* methods;
    byte pad0[16];
    int direction;
    byte pad[0x134];
    Listener* listeners[2];
    byte pad2[0x178];
    int depth;
    int unused;
    s64 saved;
    Item** items;
    byte pad3[16];
    int count;
    byte pad4[0x84];
    Item* viewport;
    Item* selected;
    Item* scrollbar;
    byte pad5[0x18];
    int gap;
};
struct VGui {
    struct Methods {
        void* slots[18];
        s64 (*MakeHandle)(VGui*, void*);
        void* (*Resolve)(VGui*, s64);
    }* methods;
};
struct PanelSystem {
    struct Methods {
        void* slots[3];
        void (*Pos)(PanelSystem*, void*, int&, int&);
        void* slots4[8];
        void (*Size)(PanelSystem*, void*, int&, int&);
        void* slots13[65];
        Item* (*GetPanel)(PanelSystem*, void*, const char*);
    }* methods;
};
extern "C" VGui* vgui_14D40B3C0;
extern "C" PanelSystem* panels_14D40B358;
struct Input {
    struct Methods {
        void* slots[21];
        void* (*Focused)(Input*);
        void* slots22[10];
        const char* (*Module)(Input*);
    }* methods;
};
struct Engine {
    struct Methods {
        void* slots[282];
        bool (*CanPlay)(Engine*);
    }* methods;
};
struct Surface {
    struct Methods {
        void* slots[103];
        void (*Play)(Surface*, const char*);
    }* methods;
};
extern "C" Input* input_14D4DCFE8;
extern "C" Engine* engine_14D415040;
extern "C" Surface* surface_14D40B3B0;
extern "C" KeyValues* Message_140472DC0(void*, const char*, const char*, const char*);
extern "C" KeyValues* Find_1404744E0(KeyValues*, const char*, bool);
extern "C" void Post_1404C4FB0(List*, KeyValues*);

static FORCEINLINE void Bounds(Item* panel, int& x, int& y, int& w, int& h)
{
    auto panels = panels_14D40B358;
    panels->methods->Pos(panels, panel->methods->Handle(panel), x, y);
    panels = panels_14D40B358;
    panels->methods->Size(panels, panel->methods->Handle(panel), w, h);
}
}

// @decomp va=0x140941b10 symbol=List_Select_140941B10 status=cleaned name=PanelList::SelectItem subsys=hud_and_rui
extern "C" bool List_Select_140941B10(List* self, u16 index, int, bool notify, bool force, bool silent)
{
    bool changed = false;
    if (self->depth++ < 1)
    {
        s64 saved;
        if (!self->selected)
            saved = -1;
        else
        {
            void* handle = self->selected->methods->Handle(self->selected);
            saved = vgui_14D40B3C0->methods->MakeHandle(vgui_14D40B3C0, handle);
        }
        self->saved = saved;
    }
    Item* item = self->items[index];
    if (item)
    {
        Item* previous = self->selected;
        if (item != previous && item->methods->Enabled(item))
        {
            changed = true;
            if (self->selected)
            {
                auto unselect = new KeyValues("PanelUnSelected");
                self->methods->Post(self, self->selected->methods->Handle(self->selected), unselect, 0.0f);
            }
            self->selected = self->items[index];
            self->selected->methods->Show(self->selected, true);
            int i = 0;
            if (self->count != _mm_cvtsi128_si32(_mm_cvtsi32_si128(0)))
            {
                do
                {
                    if (i != _mm_cvtsi128_si32(_mm_cvtsi32_si128(index)))
                        self->items[i]->methods->Blur(self->items[i]);
                } while (++i != self->count);
            }

            Item* active = self->selected;
            if (!active)
                active = self->methods->Parent(self);
            if (!previous)
                previous = self->methods->Parent(self);
            auto input = input_14D4DCFE8;
            auto panels = panels_14D40B358;
            auto focus = panels->methods->GetPanel(panels, input->methods->Focused(input), input->methods->Module(input));
            bool other = focus && focus != previous;
            bool restore = !force && other && previous != active;
            active->methods->Focus(active);
            if (restore)
            {
                active->methods->Blur(active);
                focus->methods->Focus(focus);
            }
            if (notify)
                self->methods->Selected(self, index);

            int x, y, w, h, ix, iy, iw, ih;
            Bounds(self->viewport, x, y, w, h);
            Bounds(self->selected, ix, iy, iw, ih);
            if (h > 0)
            {
                if (iy < y)
                    self->scrollbar->methods->Scroll(self->scrollbar, index * (ih + self->gap));
                else if (iy + ih > y + h)
                {
                    int offset = (index + 1) * (ih + self->gap) - h;
                    self->scrollbar->methods->Scroll(self->scrollbar, offset <= 0 ? 0 : offset);
                }
            }
            if (!silent && engine_14D415040->methods->CanPlay(engine_14D415040))
                surface_14D40B3B0->methods->Play(surface_14D40B3B0, "UI_Menu_Focus");
            auto select = new KeyValues("PanelSelected");
            self->methods->Post(self, self->selected->methods->Handle(self->selected), select, 0.0f);
            void* memory = g_KeySystem_141F105C0.methods->Allocate(&g_KeySystem_141F105C0, 80);
            auto message = memory ? Message_140472DC0(memory, "OnItemSelected", "panelName", self->methods->Name(self)) : nullptr;
            if (auto field = Find_1404744E0(message, "index", true))
            {
                *reinterpret_cast<int*>(&field->data) = index;
                *reinterpret_cast<byte*>(&field->type) = 2;
            }
            Post_1404C4FB0(self, message);
        }
    }
    if (--self->depth <= 0)
    {
        void* handle = vgui_14D40B3C0->methods->Resolve(vgui_14D40B3C0, self->saved);
        Item* previous = !handle ? nullptr : panels_14D40B358->methods->GetPanel(panels_14D40B358, handle, "ClientDLL");
        if (self->selected != previous)
        {
            for (int i = 0; i < 2; ++i)
            {
                auto listener = self->listeners[i];
                if (listener)
                    listener->methods->Notify(listener, 3);
            }
        }
    }
    return changed;
}
} // namespace src_m10

// --- Merged from zqui_hud_single.cpp ---
namespace src_m11 {
using namespace ScriptNumeric;

namespace {
extern "C" void Apply_140986330(void*, int, int, int, int, float, float, int);

static FORCEINLINE void Read(const Value& arg, int& value)
{
    if (arg.type & 0x4000000)
        value = arg.type == 0x5000004 ? int(arg.number) : arg.integer;
}

static FORCEINLINE void Read(const Value& arg, float& value)
{
    if (arg.type & 0x4000000)
        value = arg.type == 0x5000002 ? float(arg.integer) : arg.number;
}

static FORCEINLINE void Pop(VM* vm)
{
    auto& value = vm->stack[--vm->top];
    auto type = value.type;
    value.tag = 0x1000001;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x8000000)))
    {
        auto old = value.object;
        value.object = nullptr;
        if (!--old->refs)
            old->Release();
    }
    else
        value.object = nullptr;
}
}

// @decomp va=0x140985E20 symbol=Hud_Apply_140985E20 status=cleaned name=HudWidget::ScriptApplySingle subsys=hud_and_rui
extern "C" int Hud_Apply_140985E20(void* self, VM* vm)
{
    // The binding takes four integers, one float and an optional mode.
    int a, b, c, d;
    float x;
    int mode = 0;
    Read(vm->args[1], a);
    Read(vm->args[2], b);
    Read(vm->args[3], c);
    Read(vm->args[4], d);
    Read(vm->args[5], x);
    if (int(vm->top) - *reinterpret_cast<int*>(vm->pad + 0x54) >= 7)
    {
        Read(vm->args[6], mode);
        Pop(vm);
    }
    Apply_140986330(self, a, b, c, d, x, 0.0f, mode);
    return 0;
}
} // namespace src_m11
