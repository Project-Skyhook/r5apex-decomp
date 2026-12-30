// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>
#include "vscript/script_numeric.h"
#include "vscript/script_instance.h"

// --- Merged from zqce_entity_release.cpp ---
namespace src_m0 {
namespace
{
struct Entity;
struct EntityList
{
    Entity** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(Entity* entity)
    {
        int i = 0;
        if (i >= count)
            return -1;
        Entity** current = entries;
        for (; i < count; ++i, ++current)
            if (*current == entity)
                return i;
        return -1;
    }
};
extern "C" EntityList g_Entities_16447CB48;
extern "C" EntityList g_Entities_16447CA40;
extern "C" void ReleaseBase_1406179B0(byte*);
extern "C" void* Move_14119E100(void*, const void*, size_t);
}

// @decomp va=0x1406c8810 symbol=ReleaseEntity_1406c8810 status=cleaned name=sub_1406c8810 subsys=client_entities
extern "C" void ReleaseEntity_1406c8810(byte* networkable)
{
    auto self = reinterpret_cast<Entity*>(networkable - 0x18);
    auto& entities = g_Entities_16447CB48;
    int index = entities.Find(self);
    if (index != -1)
    {
        s64 remaining = entities.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&entities.entries[index], &entities.entries[index + 1], remaining * sizeof(Entity*));
        --entities.count;
    }
    ReleaseBase_1406179B0(networkable);
}

// @decomp va=0x1406da710 symbol=ReleaseEntity_1406da710 status=cleaned name=sub_1406da710 subsys=client_entities
extern "C" void ReleaseEntity_1406da710(byte* networkable)
{
    auto self = reinterpret_cast<Entity*>(networkable - 0x18);
    auto& entities = g_Entities_16447CA40;
    int index = entities.Find(self);
    if (index != -1)
    {
        s64 remaining = entities.count - index - 1;
        if (remaining > 0)
            Move_14119E100(&entities.entries[index], &entities.entries[index + 1], remaining * sizeof(Entity*));
        --entities.count;
    }
    ReleaseBase_1406179B0(networkable);
}
} // namespace src_m0

// --- Merged from zqce_environment.cpp ---
namespace src_m1 {
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);

namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
    byte gap[0x38 - 0x2c];
    byte disabled;
    byte gap2[5];
    u16 handle;
};
struct ReleaseInterface
{
    struct Table { void* pad[2]; void (*Release)(ReleaseInterface*); }* vt;
};
struct Renderable { void* vt; };
struct Data { const char *text,*current,*next; };
struct ClientTarget
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(ClientTarget*,const char*,int);
    } *vt;
    void *handle;
    Renderable render;
    ReleaseInterface release;
    void *network, *think;
    byte pad[0x458 - 0x30];
    Collision collision;
    byte gap[0x518 - 0x498];
    const char* name;
    byte gap2[0x870-0x520];
    byte position[0xa80-0x870];
    void* scene;
    byte gap3[0xac0-0xa88];
    int environment;
    int brush;
    void* parent;
};
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct VolumeList
{
    ClientTarget** entries;
    s64 capacity, grow;
    int count;
};
extern "C" VolumeList g_Volumes_16447CA10;
extern "C" VolumeList g_ByIndex_16447AE00;
extern "C" void Grow_1401EE690(VolumeList*, int);
extern "C" void UpdatePosition_14061F810(ClientTarget*);
extern "C" void SetPosition_1402EC5A0(void*, void*, float);
extern "C" ClientTarget::Table g_Table_1413F2D10;
extern "C" void* g_Render_1413FA198;
extern "C" ReleaseInterface::Table g_Release_1413F6180;
extern "C" void* g_Net_1413F6FB8;
extern "C" void* g_Think_1413FB608;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Spawn_1406DA5F0(ClientTarget*, Data*);
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Tree g_StringPool_1647CCF48;
    extern const char g_EnvironmentName_1413AC5E0[];
    extern byte g_CollisionList_14C01BAA0[];
    void Construct_1406D9020(ClientTarget*);
    void Parse_1407D57A0(ClientTarget*,Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SolidChanged_1407F12F0(Collision*);
    void Disable_1407F15D0(Collision*, int);
    void Unlink_1402EE9D0(void*, u16);
    const char* Intern_14047BDA0(Tree*, const char*);
}
static FORCEINLINE void SetFlags(Collision& c, unsigned flags)
{
    if (flags != c.flags)
    {
        unsigned changed = c.flags ^ flags;
        c.flags = flags;
        if (changed & 0x80)
            SolidChanged_1407F12F0(&c);
    }
}

static FORCEINLINE const char* Lookup(Tree& pool, const char* name)
{
    u16 index = Find_140480FF0(&pool, name);
    if (index < u16(pool.capacity) && index <= pool.last && At_140481D30(&pool, index)->left != index)
    {
        return pool.nodes[index].item;
    }
    return nullptr;
}

static FORCEINLINE bool GetKey(const char* text, const char* key, char* value)
{
    char token[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,key))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(value,token,2048);
            value[2047] = 0;
            return true;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
    return false;
}
}

// @decomp va=0x1406dad50 symbol=SpawnEnvironmentVolume_1406DAD50 status=cleaned name=SpawnEnvironmentVolume subsys=client_entities
extern "C" DECOMP_NOINLINE const char* SpawnEnvironmentVolume_1406DAD50(Data* data)
{
    ++g_Creating_14D4138EC;
    auto* self = static_cast<ClientTarget*>(GetMemAlloc()->Alloc(0xb00));
    memset(self,0,0xb00);
    if (self)
    {
        Construct_1406D9020(self);
        self->vt = &g_Table_1413F2D10;
        self->render.vt = &g_Render_1413FA198;
        self->release.vt = &g_Release_1413F6180;
        self->network = &g_Net_1413F6FB8;
        self->think = &g_Think_1413FB608;
    }
    else
        self = nullptr;
    --g_Creating_14D4138EC;
    int index = g_Volumes_16447CA10.count;
    Grow_1401EE690(&g_Volumes_16447CA10, 1);
    g_Volumes_16447CA10.entries[index] = self;
    Parse_1407D57A0(self, data);
    Collision& c = self->collision;
    SetFlags(c, c.flags | 0x4000);
    if (!c.disabled++ && c.handle)
        Disable_1407F15D0(&c, 0);
    if (c.handle)
    {
        Unlink_1402EE9D0(g_CollisionList_14C01BAA0, c.handle);
        c.handle = 0;
    }
    self->environment = -1;
    self->parent = nullptr;
    char text[2048];
    GetKey(data->text, "lightEnvironmentIndex", text);
    Scan_1401DBD60(text, "*%d", &self->environment);
    VolumeList& map = g_ByIndex_16447AE00;
    int old = map.count;
    int id = self->environment;
    if (id >= old)
    {
        int target = id + 1;
        int extra = target - old;
        if (extra)
        {
            Grow_1401EE690(&map, extra);
            s64 tail = _mm_cvtsi128_si32(_mm_cvtsi32_si128(map.count - old)) - extra;
            if (tail > 0 && extra > 0)
                memmove(map.entries + target, map.entries + old, tail * sizeof(ClientTarget*));
        }
        if (u32(old) < u32(id))
            __stosq(reinterpret_cast<u64*>(map.entries + old), 0, u32(id-old));
    }
    map.entries[self->environment] = self;
    if (GetKey(data->text, "parentBrushModel", text))
        Scan_1401DBD60(text, "*%d", &self->brush);
    else
        self->brush = 0;

    const char* name = g_EnvironmentName_1413AC5E0;
    const char* value = Lookup(g_StringPool_1647CCF48, name);
    if (value)
        self->name = value;
    else
        self->name = *name ? Intern_14047BDA0(&g_StringPool_1647CCF48, name) : nullptr;
    Spawn_1406DA5F0(self, data);
    UpdatePosition_14061F810(self);
    SetPosition_1402EC5A0(self->scene, self->position, 1.f);
    return data->next;
}
} // namespace src_m1

// --- Merged from zqce_findname.cpp ---
namespace src_m2 {
// Client entities: script query that locates an entity by target name.

namespace
{
using namespace ScriptNumeric;
struct Entity
{
    byte pad[8];
    int handle;
    byte reserved[0x394 - 12];
    unsigned flags;
    byte reserved2[0x518 - 0x398];
    const char* name;
};
struct Handle
{
    struct Table { void* slots[6]; Entity* (*GetEntity)(Handle*); }* methods;
};
struct Slot
{
    Handle* handle;
    byte pad[16];
    Slot* next;
};
extern "C" Slot* g_First_142133F58;
extern "C" Slot g_Slots_141F33F58[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" byte g_Names_1647CCF48[];
extern "C" const char* Lookup_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" const Value* GetScriptObject_1407D9330(Entity*);
extern "C" void PushValue_141065150(VM*, Value*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


static FORCEINLINE Entity* Find(Slot* slot)
{
    while (slot)
    {
        if (auto* handle = slot->handle)
            if (auto* entity = handle->methods->GetEntity(handle))
                return entity;
        slot = slot->next;
    }
    return nullptr;
}

static FORCEINLINE Entity* Next(Entity* entity)
{
    int handle = entity->handle;
    int index = handle == -1 ? 0xffff : (handle & 0xffff);
    auto* slot = &g_Slots_141F33F58[index];
    if (!slot)
        return nullptr;
    slot = slot->next;
    while (slot)
    {
        if (auto* h = slot->handle)
            if (auto* e = h->methods->GetEntity(h))
                return e;
        slot = slot->next;
    }
    return nullptr;
}
}

// @decomp va=0x1408b2f50 symbol=ScriptFindByName_1408B2F50 status=cleaned name=ScriptFindByName subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptFindByName_1408B2F50(VM* vm)
{
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 2)
    {
        ReportError_1408DDB70("Function takes 1 parameter");
        return -1;
    }
    const char* name = nullptr;
    {
        Value type;
        StringAt(vm, 1, name, type);
    }
    const char* key = Lookup_14047BD30(g_Names_1647CCF48, name);
    NewArray_141062040(vm, 0);
    if (!key)
        return 1;
    {
        for (auto* entity = Find(g_First_142133F58); entity; entity = Next(entity))
        {
            if (key != entity->name || (u8(entity->flags >> 6) & 1))
                continue;
            if (auto* obj = GetScriptObject_1407D9330(entity))
            {
                alignas(16) Value value = *obj;
                PushValue_141065150(vm, &value);
                Append_1410621F0(vm, -2);
            }
        }
    }
    return 1;
}
} // namespace src_m2

// --- Merged from zqce_findtag.cpp ---
namespace src_m3 {
// Client entities: script query that locates an entity by name and tag.

namespace
{
using namespace ScriptNumeric;
struct Entity
{
    byte pad[8];
    int handle;
    byte reserved[0x394 - 12];
    unsigned flags;
    byte reserved2[0x518 - 0x398];
    const char* name;
    byte reserved3;
    char tag[1];
};
struct Handle
{
    struct Table { void* slots[6]; Entity* (*GetEntity)(Handle*); }* methods;
};
struct Slot
{
    Handle* handle;
    byte pad[16];
    Slot* next;
};
extern "C" Slot* g_First_142133F58;
extern "C" Slot g_Slots_141F33F58[];
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" byte g_Names_1647CCF48[];
extern "C" const char* Lookup_14047BD30(void*, const char*);
extern "C" void NewArray_141062040(VM*, int);
extern "C" const Value* GetScriptObject_1407D9330(Entity*);
extern "C" void PushValue_141065150(VM*, Value*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = vm->args + index;
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = nullptr;
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}


static FORCEINLINE Entity* Find(Slot* slot)
{
    while (slot)
    {
        if (auto* handle = slot->handle)
            if (auto* entity = handle->methods->GetEntity(handle))
                return entity;
        slot = slot->next;
    }
    return nullptr;
}

static FORCEINLINE Entity* Next(Entity* entity)
{
    int handle = entity->handle;
    int index = handle == -1 ? 0xffff : (handle & 0xffff);
    auto* slot = &g_Slots_141F33F58[index];
    if (!slot)
        return nullptr;
    slot = slot->next;
    while (slot)
    {
        if (auto* h = slot->handle)
            if (auto* e = h->methods->GetEntity(h))
                return e;
        slot = slot->next;
    }
    return nullptr;
}
}

// @decomp va=0x1408b3120 symbol=ScriptFindByNameAndTag_1408B3120 status=cleaned name=ScriptFindByNameAndTag subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptFindByNameAndTag_1408B3120(VM* vm)
{
    if (vm->top - *reinterpret_cast<u32*>(vm->pad + 0x54) != 3)
    {
        ReportError_1408DDB70("Function takes 2 parameter");
        return -1;
    }
    alignas(16) Value value;
    const char* name = nullptr;
    StringAt(vm, 1, name, value);
    const char* key = Lookup_14047BD30(g_Names_1647CCF48, name);
    const char* tag = nullptr;
    StringAt(vm, 2, tag, value);
    NewArray_141062040(vm, 0);
    for (auto* entity = Find(g_First_142133F58); entity; entity = Next(entity))
    {
        if (key != entity->name || strcmp(tag, entity->tag) || (u8(entity->flags >> 6) & 1))
            continue;
        if (auto* obj = GetScriptObject_1407D9330(entity))
        {
            value = *obj;
            PushValue_141065150(vm, &value);
            Append_1410621F0(vm, -2);
        }
    }
    return 1;
}
} // namespace src_m3

// --- Merged from zqce_footer_events.cpp ---
namespace src_m4 {
// Client UI: implements HasVisibleWindow, GetPriority, vfunc_128, vfunc_129.
namespace ClientFooterEvents
{
struct Panel
{
    struct Table
    {
        void* pad[39];
        bool (*IsVisible)(Panel*);
        void* pad2[88];
        void (*Pressed)(Panel*, int);
        void (*Released)(Panel*, int);
    }* methods;
    byte pad[0x714 - 8];
    int mode;
};
struct Registry
{
    struct Table
    {
        void* reserved[19];
        void* (*Find)(Registry*, s64);
    }* methods;
};
struct Surface
{
    struct Table
    {
        void* reserved[78];
        Panel* (*GetPanel)(Surface*, void*, const char*);
    }* methods;
};
struct GameUI
{
    byte pad[0x308];
    s64 handles[5];
    int priorities[7];
};
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" Registry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" int GetMode_14092B210(void*);
static FORCEINLINE Panel* Lookup(s64 handle)
{
    if (handle != -1)
    {
        auto* gui = g_VGui_14D40B3C0;
        void* entry = gui->methods->Find(gui, handle);
        if (entry)
        {
            auto* surface = g_PanelSurface_14D40B358;
            return surface->methods->GetPanel(surface, entry, g_Module_167F4FAF0);
        }
    }
    return nullptr;
}


// @decomp va=0x14092b170 symbol=HasVisibleWindow_14092B170 status=cleaned name=HasVisibleWindow subsys=client_entities
extern "C" DECOMP_NOINLINE bool HasVisibleWindow_14092B170(GameUI* ui)
{
    for (s64 i = 0; i < 4; ++i)
    {
        Panel* panel = Lookup(ui->handles[i]);
        if (i != 2 && panel && panel->methods->IsVisible(panel))
            return true;
    }
    return false;
}

// @decomp va=0x14092b2d0 symbol=GetPriority_14092B2D0 status=cleaned name=GetPriority subsys=client_entities
extern "C" DECOMP_NOINLINE int GetPriority_14092B2D0(GameUI* ui)
{
    const int* priorities = ui->priorities + 7;
    for (int i = 7; i > 0; )
    {
        int index = *--priorities;
        --i;
        if (index)
        {
            Panel* panel = Lookup(ui->handles[index]);
            if (panel && panel->methods->IsVisible(panel))
                return i;
        }
    }
    return 0;
}

// @decomp va=0x14093f9f0 symbol=FooterPressed_14093F9F0 status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_128 subsys=client_entities
extern "C" DECOMP_NOINLINE void FooterPressed_14093F9F0(Panel* self, int key)
{
    if (self->mode == 1)
    {
        int index = GetMode_14092B210(g_pGameUI_14D4DCFE8);
        if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[index]))
            panel->methods->Pressed(panel, key);
    }
}

// @decomp va=0x14093fa80 symbol=FooterReleased_14093FA80 status=cleaned name=BaseModUI::CBaseModFooterPanel::vfunc_129 subsys=client_entities
extern "C" DECOMP_NOINLINE void FooterReleased_14093FA80(Panel*, int key)
{
    int index = GetMode_14092B210(g_pGameUI_14D4DCFE8);
    if (auto* panel = Lookup(g_pGameUI_14D4DCFE8->handles[index]))
        panel->methods->Released(panel, key);
}
}
} // namespace src_m4

// --- Merged from zqce_frame.cpp ---
namespace src_m5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BaseModUI::CBaseModFrame::vfunc_110 (BaseModFrame_OnClose_140927DA0).
// ---------------------------------------------------------------------------

namespace {
struct Panel;
struct Flyout;
struct Child;
struct InputContext;
struct Surface;
struct PanelRegistry;
struct PanelMethods {
    void* pad00[0x78 / 8];
    void (*SetEnabled)(Panel*, bool);
    void* pad80[(0x138 - 0x80) / 8];
    bool (*IsVisible)(Panel*);
    void* pad140[(0x9e8 - 0x140) / 8];
    void (*SetFooterText)(Panel*, const char*);
};
struct ChildMethods {
    void* pad00[0x5d8 / 8];
    void (*Refresh)(Child*);
};
struct FlyoutMethods {
    void* pad00[0x138 / 8];
    bool (*IsOpen)(Flyout*);
};
struct InputMethods {
    void* pad00[0x240 / 8];
    void (*SetCapture)(InputContext*, void*);
};
struct SurfaceMethods {
    void* pad00[0x270 / 8];
    Panel* (*ResolvePanel)(Surface*, void*, const void*);
};
struct RegistryMethods {
    void* pad00[0x98 / 8];
    void* (*Find)(PanelRegistry*, long long);
};
struct Panel {
    PanelMethods* methods;
    unsigned char pad008[0x3b8 - 8];
    Child* child;
    unsigned char pad3c0[0x418 - 0x3c0];
    int mode;
    unsigned char pad41c[0x6e8 - 0x41c];
    void* footerText;
};
struct Flyout {
    FlyoutMethods* methods;
    unsigned char pad008[0x2d8 - 8];
    Panel* owner;
};
struct Child { ChildMethods* methods; };
struct InputContext { InputMethods* methods; };
struct Surface { SurfaceMethods* methods; };
struct PanelRegistry { RegistryMethods* methods; };
struct GameUI {
    unsigned char pad000[0x308];
    long long handles[5];
};
}
extern "C" InputContext g_InputContext_1422D0710;
extern "C" Flyout* g_ActiveFlyout_14D4DCFD8;
extern "C" GameUI* g_pGameUI_14D4DCFE8;
extern "C" PanelRegistry* g_VGui_14D40B3C0;
extern "C" Surface* g_PanelSurface_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" const char* GetFooterText_140929BF0();
extern "C" void CloseFlyout_14093BD40(Flyout*, Panel*);
extern "C" int GetMode_14092B210(void*);
extern "C" void Panel_OnClose_1404A7610(Panel*, int);

// @decomp va=0x140927da0 symbol=BaseModFrame_OnClose_140927DA0 status=cleaned name=BaseModUI::CBaseModFrame::vfunc_110 subsys=client_entities
extern "C" void BaseModFrame_OnClose_140927DA0(Panel* panel, int reason) {
    g_InputContext_1422D0710.methods->SetCapture(&g_InputContext_1422D0710, nullptr);
    if (panel->footerText) {
        const char* text = GetFooterText_140929BF0();
        panel->methods->SetFooterText(panel, text);
    }
    if (Flyout* flyout = g_ActiveFlyout_14D4DCFD8) {
        Panel* owner = flyout->owner;
        if (flyout->methods->IsOpen(flyout)) {
            Flyout* active = g_ActiveFlyout_14D4DCFD8;
            g_ActiveFlyout_14D4DCFD8 = nullptr;
            CloseFlyout_14093BD40(active, owner);
        }
    }
    const int mode = panel->mode;
    if (GetMode_14092B210(g_pGameUI_14D4DCFE8) == mode) {
        panel->methods->SetEnabled(panel, false);
        if (Child* child = panel->child) {
            child->methods->Refresh(child);
        }
    }
    Panel_OnClose_1404A7610(panel, reason);
}
} // namespace src_m5

// --- Merged from zqce_global24.cpp ---
namespace src_m6 {
// ---------------------------------------------------------------------------
// Source Engine global CUtlLinkedList<T, unsigned short>::AllocInternal
// ---------------------------------------------------------------------------

struct ClientLinkedAlloc_IMemAlloc
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t nSize) = 0;               // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* pMem) = 0;                   // +0x28
};

extern ClientLinkedAlloc_IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" ClientLinkedAlloc_IMemAlloc* CreateGlobalMemAlloc_140462930(void);

struct ClientLinkedAlloc_Iterator
{
    u16 index;

    ClientLinkedAlloc_Iterator(u16 i) : index(i) {}
};

template<typename Elem>
struct ClientLinkedAlloc_List
{
    Elem* m_pMemory;        // +0x00
    s64 m_nAllocationCount; // +0x08
    typename Elem::GrowthType m_nGrowSize;        // +0x10
    u16 m_Head;             // +0x18
    u16 m_Tail;             // +0x1a
    u16 m_FirstFree;        // +0x1c
    u16 m_ElementCount;     // +0x1e
    u16 m_TotalElements;    // +0x20
    ClientLinkedAlloc_Iterator m_LastAlloc;     // +0x22
    u8 pad_24[4];
    Elem* m_pElements;      // +0x28

    FORCEINLINE bool valid(const ClientLinkedAlloc_Iterator& i) const
    {
        return i.index < u16(m_nAllocationCount);
    }

    FORCEINLINE ClientLinkedAlloc_Iterator next(const ClientLinkedAlloc_Iterator& i) const
    {
        u16 idx = i.index;
        ++idx;
        return valid(idx) ? ClientLinkedAlloc_Iterator(idx) : ClientLinkedAlloc_Iterator(0xffff);
    }

    FORCEINLINE ClientLinkedAlloc_Iterator first() const
    {
        return !valid(0) ? ClientLinkedAlloc_Iterator(0xffff) : ClientLinkedAlloc_Iterator(0);
    }
};

struct ClientLinkedAlloc_Elem24
{
    using GrowthType = s64;
    static constexpr bool cacheFirst = false;
    u64 m_Data[2];
    u16 m_Previous;
    u16 m_Next;
    u32 m_pad;
};
static_assert(sizeof(ClientLinkedAlloc_Elem24) == 24, "List record size");

template<typename Elem, s64 MinGrow>
static __forceinline void ClientLinkedAlloc_Grow(ClientLinkedAlloc_List<Elem>* self)
{
    s64 nGrowSize = self->m_nGrowSize;

    if (nGrowSize < 0)
        return;
    s64 nNewAlloc = 0;
    s64 nNewSize = self->m_nAllocationCount + 1;
    if (nGrowSize)
    {
        s64 current = nNewSize - 1;
        nNewAlloc = current - current % nGrowSize + nGrowSize;
    }
    else
    {
        nNewAlloc = self->m_nAllocationCount;
        if (!nNewAlloc)
            nNewAlloc = MinGrow;
        while (nNewAlloc < nNewSize)
            nNewAlloc *= 2;
    }
    if ((u16)nNewAlloc < nNewSize)
    {
        if ((u16)nNewAlloc == 0 && nNewSize <= 0xFFFF)
        {
            --nNewAlloc;
        }
        else
        {
            if ((u16)nNewSize != nNewSize)
                return;
            while ((u16)nNewAlloc < nNewSize)
                nNewAlloc = (nNewAlloc + nNewSize) / 2;
        }
    }
    self->m_nAllocationCount = nNewAlloc;
    if (self->m_pMemory)
    {
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Realloc(self->m_pMemory, (size_t)self->m_nAllocationCount * sizeof(Elem));
    }
    else
    {
        size_t bytes = nNewAlloc * sizeof(Elem);
        if (!g_pMemAlloc_14D40B538)
            g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
        self->m_pMemory = (Elem*)g_pMemAlloc_14D40B538->Alloc(bytes);
    }
}

template<typename Elem, s64 MinGrow>
static __forceinline u16 ClientLinkedAlloc_AllocInternal(ClientLinkedAlloc_List<Elem>* self, int& overflow, int& invalid)
{
    u16 elem;
    u16 first = self->m_FirstFree;
    if (first == 0xFFFF)
    {
        ClientLinkedAlloc_Iterator candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
        if (!self->valid(candidate))
        {
            ClientLinkedAlloc_Grow<Elem, MinGrow>(self);

            self->m_pElements = self->m_pMemory;
            candidate = self->valid(self->m_LastAlloc) ? self->next(self->m_LastAlloc) : self->first();
            if (!self->valid(candidate))
            {
                if (overflow < 10)
                    ++overflow;
                return 0xFFFF;
            }
        }

        if (candidate.index == 0xFFFF)
        {
            if (invalid < 10)
                ++invalid;
            return 0xFFFF;
        }
        ++self->m_TotalElements;
        self->m_LastAlloc = candidate;
        elem = candidate.index;
    }
    else
    {
        elem = Elem::cacheFirst ? first : self->m_FirstFree;
        self->m_FirstFree = self->m_pMemory[elem].m_Next;
    }

    self->m_pMemory[elem].m_Next = elem;
    self->m_pMemory[elem].m_Previous = elem;
    return elem;
}

extern ClientLinkedAlloc_List<ClientLinkedAlloc_Elem24> g_list_1422CDE10;
extern int g_overflow_1696DE498;
extern int g_invalid_1696DDA60;

// @decomp va=0x14070ea00 symbol=UtlLinkedList24_AllocGlobal_1422CDE10 status=cleaned name=UtlLinkedList24_AllocGlobal_1422CDE10 subsys=client_entities
extern "C" DECOMP_NOINLINE u16 UtlLinkedList24_AllocGlobal_1422CDE10()
{
    return ClientLinkedAlloc_AllocInternal<ClientLinkedAlloc_Elem24, 2>(&g_list_1422CDE10, g_overflow_1696DE498, g_invalid_1696DDA60);
}
} // namespace src_m6

// --- Merged from zqce_grid_create.cpp ---
namespace src_m7 {
// Client UI: constructs and initializes a GridButton panel control.

namespace
{
using Factory = void* (*)();
extern "C" void* ClientEnt_lea_global_92e9f0();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    Factory factory;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    Factory factory;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    Factory factory;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

struct PanelMethod
{
    void (*callback)();
    int adjustment;
    int vbptrOffset;
    int vbaseOffset;
};

struct PanelMessage
{
    const char* name;
    int id;
    PanelMethod method;
    int count;
    int type1;
    const char* key1;
    int type2;
    const char* key2;
    int index1, index2, flags;
};

extern "C" void AddMessage_1402227B0(void*, PanelMessage*);

static FORCEINLINE void Install(bool& installed, const char* event, void (*handler)())
{
    struct Registration
    {
        const char* event;
        bool* installed;
        PanelMethod method;
    } registration;
    registration.event = event;
    registration.installed = &installed;
    if (*registration.installed)
        return;
    *registration.installed = true;
    auto& raw = registration.method;
    raw.callback = handler;
    raw.adjustment = 0;
    raw.vbptrOffset = 0;
    raw.vbaseOffset = 0;
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), "GridButton");
    PanelMessage message;
    message.name = registration.event;
    message.method = raw;
    message.count = 0;
    message.type1 = 0;
    message.key1 = nullptr;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct GridButton {
    const void* methods;
    byte pad008[0x778 - 8];
    int index;
    bool placeholder;
};
extern "C" void RuiButton_Create_140938BD0(GridButton*, void*, const char*, const char*);
extern "C" const char g_EmptyString_141324120[];
extern "C" const byte g_GridButtonMethods_141484800[];
extern "C" void OnSetFocus_1404D6260();
extern "C" void OnButtonSelected_140496BF4();
static bool g_MessagesRegistered_1696E98A2;
extern "C" bool g_AnimationsRegistered_1696E9B01;
extern "C" bool g_VariablesRegistered_1696E98CC;
extern "C" bool g_SetFocusRegistered_1696E9B29;
extern "C" bool g_ButtonSelectedRegistered_1696E98A3;
}

// @decomp va=0x14092ea00 symbol=GridButton_Create status=cleaned name=GridButton_Create subsys=client_entities
extern "C" DECOMP_NOINLINE GridButton* GridButton_Create(GridButton* button, void* parent, const char* name, int index, bool placeholder) {
    RuiButton_Create_140938BD0(button, parent, name, g_EmptyString_141324120);
    button->methods = g_GridButtonMethods_141484800;
    const Factory factory = ClientEnt_lea_global_92e9f0;
    if (!g_MessagesRegistered_1696E98A2) {
        g_MessagesRegistered_1696E98A2 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "GridButton");
        entry->factory = factory;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "RuiButton");
    }
    if (!g_AnimationsRegistered_1696E9B01) {
        g_AnimationsRegistered_1696E9B01 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "GridButton");
        entry->factory = factory;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "RuiButton");
    }
    if (!g_VariablesRegistered_1696E98CC) {
        g_VariablesRegistered_1696E98CC = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "GridButton");
        entry->factory = factory;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "RuiButton");
    }
    Install(g_SetFocusRegistered_1696E9B29, "SetFocus", OnSetFocus_1404D6260);
    Install(g_ButtonSelectedRegistered_1696E98A3, "ButtonSelected", OnButtonSelected_140496BF4);
    button->placeholder = placeholder;
    button->index = index;
    return button;
}
} // namespace src_m7

// --- Merged from zqce_impact.cpp ---
namespace src_m8 {
// Squirrel binding dispatching client impact effects for a receiver entity and hit arguments.

namespace
{
using namespace ScriptBinding;
struct Vector { float x, y, z; };
extern "C" SQTypeTag g_EntityTag_141F30CF0;
extern "C" void DispatchImpactEffects_1407D6EB0(void*, void*, Vector*, Vector*, Vector*, int, int, int, int, void*, int);

static FORCEINLINE int ReadInt(Value& value)
{
    return value.type == 0x5000002 ? value.integer : static_cast<int>(value.number);
}

static FORCEINLINE Vector* ReadVector(Value& value)
{
    return reinterpret_cast<Vector*>(reinterpret_cast<byte*>(&value) + 4);
}
}

// @decomp va=0x1406a7900 symbol=ScriptDispatchImpactEffects_1406A7900 status=cleaned name=ScriptDispatchImpactEffects subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptDispatchImpactEffects_1406A7900(VM* vm)
{
    void* self;
    if (!SQ_GetReceiver_1410586E0(vm, &self))
        return -1;

    int last = ReadInt(vm->args[10]);
    Value arg = vm->args[9];
    void* other = CastType(arg.tagLane, &arg, &g_EntityTag_141F30CF0);
    Value* args = vm->args;
    int eighth;
    if (args[8].type == 0x5000002)
        eighth = _mm_cvtsi128_si32(_mm_cvtsi32_si128(args[8].integer));
    else
        eighth = static_cast<int>(args[8].number);
    int seventh = ReadInt(args[7]);
    int sixth = ReadInt(args[6]);
    int fifth = ReadInt(args[5]);
    arg = args[1];
    void* entity = CastType(arg.tagLane, &arg, &g_EntityTag_141F30CF0);
    DispatchImpactEffects_1407D6EB0(self, entity, ReadVector(args[2]), ReadVector(args[3]),
        ReadVector(args[4]), fifth, sixth, seventh, eighth, other, last);
    return Finish(vm, 0);
}
} // namespace src_m8

// --- Merged from zqce_instance.cpp ---
namespace src_m9 {
// Squirrel binding collecting client entities matching a script name within a named instance.

namespace
{
using namespace ScriptNumeric;
struct Entity
{
    byte pad[8];
    int handle;
    byte reserved[0x394 - 12];
    unsigned flags;
    byte reserved2[0x630 - 0x398];
    char scriptName[64];
    char instance[64];
};
struct Registry
{
    byte pad[0x200050];
    Entity* entries[65536];
    s64 count;
};
extern "C" Registry g_Registry_141F33F50;
extern "C" byte g_Lock_142133F78[];
extern "C" s64 g_Count_1421B3FA0;
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" Entity* FindFirst_140801EB0(Registry*, const char*, int*);
extern "C" void ReportError_1408DDB70(const char*, ...);
extern "C" void SQ_TypeName_14109AED0(VM*, Value*, Value*);
extern "C" void SQ_ThrowError_1410833A0(VM*, const char*, ...);
extern "C" void NewArray_141062040(VM*, int);
extern "C" const Value* GetScriptObject_1407D9330(Entity*);
extern "C" void PushValue_141065150(VM*, Value*);
extern "C" void Append_1410621F0(VM*, int);

static FORCEINLINE bool StringAt(VM* vm, int index, const char*& out, Value& type)
{
    Value* arg = reinterpret_cast<Value*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(vm->args + index))));
    if (arg->type != 0x08000010)
    {
        type.tag = 0x01000001;
        type.object = reinterpret_cast<decltype(type.object)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(0)));
        SQ_TypeName_14109AED0(vm, arg, &type);
        SQ_ThrowError_1410833A0(vm, "wrong argument type, expected '%s' got '%.50s'", "string", type.stringObject + 0x40);
        if ((type.type & 0x08000000) && --type.object->refs == 0)
            type.object->Release();
        return false;
    }
    out = arg->stringObject + 0x40;
    return true;
}

static FORCEINLINE bool Match(const char* name, const char* script)
{
    s64 count = 260;
    while (count-- > 0)
    {
        if (*name != *script)
            return false;
        if (!*name)
            return true;
        ++name;
        ++script;
    }
    return true;
}

static FORCEINLINE Entity* Next(Registry* list, const char* name, int& index)
{
    EnterCriticalSection(g_Lock_142133F78);
    if (++index < g_Count_1421B3FA0)
    {
        Entity** it = list->entries + index;
        do
        {
            Entity* entity = *it;
            if (Match(name, entity->scriptName))
            {
                LeaveCriticalSection(g_Lock_142133F78);
                return entity;
            }
            ++it;
        } while (++index < g_Count_1421B3FA0);
    }
    LeaveCriticalSection(g_Lock_142133F78);
    return nullptr;
}
}

// @decomp va=0x140773120 symbol=GetEntArrayByScriptNameInInstance_140773120 status=cleaned name=GetEntArrayByScriptNameInInstance subsys=client_entities
extern "C" DECOMP_NOINLINE int GetEntArrayByScriptNameInInstance_140773120(VM* vm)
{
    alignas(16) Value type;
    const char* name = nullptr;
    StringAt(vm, 1, name, type);
    if (!name || !*name)
    {
        ReportError_1408DDB70("GetEntArrayByScriptNameInInstance: Empty or null script name given.\n");
        return 0;
    }
    const char* instance = nullptr;
    StringAt(vm, 2, instance, type);
    if (!instance || !*instance)
    {
        ReportError_1408DDB70("GetEntArrayByScriptNameInInstance: Empty or null instance name given.\n");
        return 0;
    }
    NewArray_141062040(vm, 0);
    int first = -1;
    Registry* list = &g_Registry_141F33F50;
    Entity* entity = FindFirst_140801EB0(list, name, &first);
    if (entity)
    {
        for (int index = first; entity; entity = Next(list, name, index))
        {
            if (const Value* obj = entity ? GetScriptObject_1407D9330(entity) : nullptr)
            {
                if (!(u8(entity->flags >> 6) & 1) && !strcmp(entity->instance, instance))
                {
                    type = *obj;
                    PushValue_141065150(vm, &type);
                    Append_1410621F0(vm, -2);
                }
            }
        }
    }
    return 1;
}
} // namespace src_m9

// --- Merged from zqce_interfaces.cpp ---
namespace src_m10 {
// Client entities: compact interface dispatch, index storage, and query helpers.

extern "C" {
    extern void* g_ClientInterface_0x14d4138f0;
    extern void* g_ClientInterface_0x14d415040;
    extern void* g_ClientInterface_0x14d40b380;
    extern void* g_ClientObject_1422D0710;
    extern void* g_ClientObject_1417406D0;
    extern int g_ClientCounter_14D4138D4;
    extern u8 (*g_ClientQuery_14D410A80)();
}

namespace
{
    template<unsigned Offset, typename... Args>
    inline void Invoke(void* self, Args... args)
    {
        using Method = void (*)(void*, Args...);
        auto methods = *static_cast<Method**>(self);
        methods[Offset / sizeof(Method)](self, args...);
    }
}

// @decomp va=0x1405f0b50 symbol=ClientStorePreviousIndex status=cleaned subsys=client_entities
extern "C" void ClientStorePreviousIndex(int* self)
{
    self[0xe94 / sizeof(int)] = g_ClientCounter_14D4138D4 - 1;
}

// @decomp va=0x140759460 symbol=ClientDispatch_759460 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_759460()
{
    Invoke<0xf0>(g_ClientInterface_0x14d4138f0, 3.0f);
}

// @decomp va=0x1407729d0 symbol=ClientDispatch_7729D0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_7729D0(float value)
{
    Invoke<0x248>(&g_ClientObject_1422D0710, value);
}

// @decomp va=0x140786660 symbol=ClientDispatch_786660 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_786660(u8 value)
{
    Invoke<0x138>(g_ClientInterface_0x14d40b380, int(value));
}

// @decomp va=0x140787bd0 symbol=ClientDispatch_787BD0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_787BD0(int value)
{
    Invoke<0x398>(g_ClientInterface_0x14d415040, value);
}

// @decomp va=0x140789700 symbol=ClientDispatch_789700 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_789700(int value)
{
    Invoke<0x270>(g_ClientInterface_0x14d415040, __int64(value));
}

// @decomp va=0x140789de0 symbol=ClientDispatch_789DE0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_789DE0(int value)
{
    Invoke<0x118>(g_ClientInterface_0x14d415040, value);
}

// @decomp va=0x1407915b0 symbol=ClientDispatch_7915B0 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_7915B0(int value)
{
    Invoke<0xdd0>(g_ClientInterface_0x14d415040, value);
}

// @decomp va=0x14082d790 symbol=ClientDispatch_82D790 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_82D790(int first, int second)
{
    Invoke<0x4a0>(g_ClientInterface_0x14d415040, first, second);
}

// @decomp va=0x14083c370 symbol=ClientDispatch_83C370 status=cleaned subsys=client_entities
extern "C" void ClientDispatch_83C370(void* first, void* second)
{
    Invoke<0x70>(&g_ClientObject_1417406D0, first, second);
}

// @decomp va=0x140722950 symbol=ClientQuery_722950 status=cleaned subsys=client_entities
extern "C" bool ClientQuery_722950()
{
    return g_ClientQuery_14D410A80() != 0;
}
} // namespace src_m10

// --- Merged from zqce_legendary_models.cpp ---
namespace src_m11 {
// Client set legendary models.

namespace ClientLegendaryModels
{
struct WeaponInfo
{
    u8 pad[6];
    char name[80];
    u8 gap[0x579d8 - 86];
    char view[8][256];
    char world[8][256];
};
extern "C" WeaponInfo* FindWeapon_1408E3B70(const char*);
extern "C" void PrecacheWeapon_1405C37E0(const char*);
struct ModelSystem
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Precache(const char*) = 0;
};
extern "C" ModelSystem* g_Models_14D413E20;
extern "C" void ReportError_1408DDB70(const char*, ...);
}
using namespace ClientLegendaryModels;

// @decomp va=0x1408d5a40 symbol=SetLegendaryModels_1408D5A40 status=cleaned name=SetLegendaryModels subsys=client_entities
extern "C" DECOMP_NOINLINE void SetLegendaryModels_1408D5A40(
    const char* weapon, int index, const char* view, const char* world)
{
    if (!weapon || !*weapon)
    {
        ReportError_1408DDB70("Weapon name for setting legendary model is invalid!");
        return;
    }

    WeaponInfo* info = FindWeapon_1408E3B70(weapon);
    if (!info)
    {
        PrecacheWeapon_1405C37E0(weapon);
        info = FindWeapon_1408E3B70(weapon);
        if (!info)
        {
            ReportError_1408DDB70(" Could not find weapon info for %s. Trying to set legendary models for weapon. ", weapon);
            return;
        }
    }

    if (!view || !world)
    {
        ReportError_1408DDB70(" Model names not defined while setting legendary models for %s. World model name: %s ; View model name : %s ", weapon, world, view);
        return;
    }
    if (index >= 8)
    {
        ReportError_1408DDB70(" Legendary index invalid. Trying to set for index %d when max is %d. ", index, 8);
        return;
    }
    if (*view)
        g_Models_14D413E20->Precache(view);
    if (*world)
        g_Models_14D413E20->Precache(world);
    if (strlen(view) > 256 || strlen(world) > 256)
        ReportError_1408DDB70("Model name too long. Setting legendary model for weapon %s.", info->name);
    strcpy(info->view[index], view);
    strcpy(info->world[index], world);
}
} // namespace src_m11
