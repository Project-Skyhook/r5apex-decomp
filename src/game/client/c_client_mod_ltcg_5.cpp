// @decomp-ltcg
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_numeric.h"
#include <intrin.h>

// --- Merged from zqce_post_effects.cpp ---
namespace src_m0 {
// Client rendering: executes screen-space post-processing effects.

namespace
{
struct ClientMode
{
    byte data[48];
    float blur;
};
struct ConVar
{
    byte data[0x6c];
    int value;
};
struct Context
{
    struct Methods
    {
        void* slot0;
        void (*Release)(Context*);
        void* reserved02[61];
        void (*GetViewport)(Context*, int&, int&, int&, int&);
        void* reserved64[17];
        void (*Push)(Context*, int);
        void (*Pop)(Context*);
        void* reserved83[60];
        void (*Begin)(Context*);
        void (*End)(Context*);
        void* reserved145[10];
        void (*BeginEvent)(Context*, int, const char*);
        void (*EndEvent)(Context*);
    }* methods;
};
static_assert(offsetof(Context::Methods, BeginEvent) == 0x4d8, "context layout");
struct MaterialSystem
{
    struct Methods
    {
        void* slots[126];
        Context* (*GetContext)(MaterialSystem*);
    }* methods;
};

extern "C" ConVar* g_DisableEffects_1417322D8;
extern "C" ConVar* g_EnableBlur_1422DB448;
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" int g_BlurX_14D423B04;
extern "C" int g_BlurY_14D423B08;
extern "C" int g_BlurWidth_14D423B0C;
extern "C" int g_BlurHeight_14D423B10;
extern "C" float g_BlurAmount_14D423B14;
extern "C" float g_Blend_14D40B2A0;
extern "C" void DrawBlur_140756A00(Context*);

static FORCEINLINE Context* GetContext()
{
    return g_Materials_14D40B378->methods->GetContext(g_Materials_14D40B378);
}
}

// @decomp va=0x1405cdf20 symbol=DoPostScreenSpaceEffects_1405CDF20 status=cleaned name=ClientModeShared::DoPostScreenSpaceEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void DoPostScreenSpaceEffects_1405CDF20(ClientMode* mode, const void* view)
{
    if (g_DisableEffects_1417322D8->value)
        return;
    struct RenderContext
    {
        Context* ptr;
        ~RenderContext() { ptr->methods->Release(ptr); }
    };
    RenderContext mainContext = {GetContext()};
    Context* context = mainContext.ptr;
    int x, y;
    struct alignas(16) { int width, height; } area;
    context->methods->GetViewport(context, x, y, area.width, area.height);
    const float blurAmount = mode->blur;
    g_BlurX_14D423B04 = x;
    g_BlurY_14D423B08 = y;
    g_BlurWidth_14D423B0C = area.width;
    g_BlurHeight_14D423B10 = area.height;
    g_BlurAmount_14D423B14 = blurAmount;
    context->methods->BeginEvent(context, -1, "DoBlurFade");
    if (!g_EnableBlur_1422DB448->value)
        g_Blend_14D40B2A0 = 0.0f;
    else
    {
        RenderContext blurContext = {GetContext()};
        Context* blur = blurContext.ptr;
        blur->methods->Push(blur, 1);
        blur->methods->Begin(blur);
        DrawBlur_140756A00(blur);
        blur->methods->End(blur);
        blur->methods->Pop(blur);
        g_Blend_14D40B2A0 = 1.0f;
    }
    context->methods->EndEvent(context);
}
} // namespace src_m0

// --- Merged from zqce_rui2.cpp ---
namespace src_m1 {
// Client UI: script binding that sets a float2 argument on an RUI panel.
extern "C" __declspec(selectany) int _fltused = 0x9875;

namespace ClientPairRui
{
using namespace ScriptNumeric;

struct Definition { const char* name; };
struct Instance { Definition* definition; };
struct ArgumentList { Instance* instance; void* data; };
struct Panel
{
    byte pad[6];
    u8 group;
    byte flags;
    Instance* instance;
    void* reserved;
    bool deferred;
    byte padding[15];
};

struct Block { byte pad[12]; int used; };
struct Queue { byte pad[24]; Block* block; };

extern "C" Panel g_Panels_1646E4680[];
extern "C" unsigned GetPanelHandle_140720A20(VM*, int);
extern "C" void* (*FindArgument_14D4109F0)(ArgumentList*, const char*, int, u8);
extern "C" const char* g_ArgumentTypeNames_141319FA0[];
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" Queue g_MainQueue_164713340;
extern "C" Queue g_DrawQueue_164713320;
extern "C" byte* Allocate_140437FB0(Queue*, int);
struct Vector2 { float x, y; };
struct Vector3 { float x, y, z; };
extern "C" byte* Apply_1407B5000(byte*);
extern "C" byte* Apply_1407B5030(byte*);

static FORCEINLINE bool Invalid(const float& value)
{
    return (*reinterpret_cast<const u32*>(&value) & 0x7f800000) == 0x7f800000;
}

// @decomp va=0x1407a4df0 symbol=RuiSetFloat2_1407A4DF0 status=cleaned name=RuiSetFloat2 subsys=client_entities
extern "C" DECOMP_NOINLINE int RuiSetFloat2_1407A4DF0(VM* vm)
{
    unsigned handle = GetPanelHandle_140720A20(vm, 0);
    Panel* panel = handle == ~0u ? nullptr : &g_Panels_1646E4680[handle & 0xfff];
    int result;
    if (panel)
    {
        ArgumentList args = {panel->instance, nullptr};
        const char* name = vm->args[2].stringObject + 0x40;
        Vector2* output = static_cast<Vector2*>(FindArgument_14D4109F0(&args, name, 0, 6));
        if (!output)
        {
            ScriptError_1408DDB70("UI %s doesn't expose argument %s as %s\n", args.instance->definition->name, name, g_ArgumentTypeNames_141319FA0[6]);
            result = -1;
        }
        else
        {
            result = 0;
            const auto& value = *reinterpret_cast<const Vector3*>(reinterpret_cast<const byte*>(&vm->args[3]) + 4);
            if (Invalid(value.x) || Invalid(value.y))
            {
                ScriptError_1408DDB70("Tried to set a NAN.");
                result = -1;
            }
            else if (!panel->deferred)
            {
                Vector2 copy = {value.x, value.y};
                *reinterpret_cast<u64*>(output) = *reinterpret_cast<u64*>(&copy);
            }
            else
            {
                Queue* queue = panel->group < 2 ? &g_MainQueue_164713340 : &g_DrawQueue_164713320;
                float x = value.x;
                float y = value.y;
                byte* command = Allocate_140437FB0(queue, 24);
                u32 address;
                _addcarry_u32(0, u32(reinterpret_cast<u64>(command)), 8, &address);
                *reinterpret_cast<decltype(&Apply_1407B5000)*>(command) = Apply_1407B5000;
                _WriteBarrier();
                unsigned offset = -address & 7;
                byte* data = command + offset + 8;
                *reinterpret_cast<float*>(data + 16) = x;
                *reinterpret_cast<float*>(data + 20) = y;
                *reinterpret_cast<Vector2**>(data + 8) = output;
                queue->block->used += offset + 32;
            }
        }
    }
    else
        result = -1;
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        return -1;
    }
    return result;
}
}
} // namespace src_m1

// --- Merged from zqce_shutdown_panels.cpp ---
namespace src_m2 {
// Client UI: tears down the root, active, and viewport VGui panels on shutdown.

namespace
{
struct Panel
{
    struct Methods
    {
        void* reserved[39];
        bool (*IsVisible)(Panel*);
    }* methods;
};
struct ClientPanel
{
    struct Methods
    {
        void* reserved[268];
        void (*Close)(ClientPanel*);
    }* methods;
    byte reserved08[0x414];
    int kind;
};
struct Viewport
{
    byte reserved00[0x308];
    s64 children[4];
    byte reserved328[0x10];
    int active;
    byte reserved33C[4];
    int specialPanelA;
    int specialPanelB;
    byte reserved348[0x33];
    bool updating;
};
struct VGui
{
    struct Methods
    {
        void* reserved[19];
        void* (*ResolveHandle)(VGui*, s64);
    }* methods;
};
struct PanelManager
{
    struct Methods
    {
        void* reserved[78];
        ClientPanel* (*Resolve)(PanelManager*, void*, const char*);
    }* methods;
};
extern "C" Viewport* g_Viewport_14D4DCFE8;
extern "C" Panel* g_ActivePanel_14D4DCFD8;
extern "C" Panel* g_RootPanel_14D4DCFE8;
extern "C" VGui* g_VGui_14D40B3C0;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" char g_Module_167F4FAF0[];
extern "C" bool g_SuppressShutdownCallbacks_14D46CBD9;
extern "C" void* g_OnClose_14171FF68;
extern "C" void* g_OnShutdown_14171FF48;
extern "C" void* g_VM_14D4151F0;
extern "C" void CloseActivePanel_14093BD40(Panel*, bool);
extern "C" bool CallScript_141055BF0(void*, void*, const void*, int, void*, void*);
extern "C" void NotifyRootPanel_14092B8C0(Panel*);
}

// @decomp va=0x1405c2890 symbol=ShutdownClientPanels_1405C2890 status=cleaned name=CHLClient::ShutdownClientPanels subsys=client_entities
extern "C" DECOMP_NOINLINE void ShutdownClientPanels_1405C2890(void*)
{
    Viewport* viewport = g_Viewport_14D4DCFE8;
    Panel* active = g_ActivePanel_14D4DCFD8;
    const bool wasUpdating = viewport->updating;
    viewport->updating = true;
    if (active && active->methods->IsVisible(active))
    {
        active = g_ActivePanel_14D4DCFD8;
        g_ActivePanel_14D4DCFD8 = nullptr;
        CloseActivePanel_14093BD40(active, false);
    }

    s64* child = viewport->children;
    for (size_t remaining = 4; remaining; --remaining, ++child)
    {
        const s64 handle = *child;
        if (handle == -1)
            continue;
        void* item = g_VGui_14D40B3C0->methods->ResolveHandle(g_VGui_14D40B3C0, handle);
        if (!item)
            continue;
        ClientPanel* panel = g_PanelManager_14D40B358->methods->Resolve(g_PanelManager_14D40B358, item, g_Module_167F4FAF0);
        if (!panel)
            continue;

        switch (panel->kind)
        {
        case 1:
            goto closePanel;
        case 4:
            viewport->specialPanelA = 0;
            break;
        case 5:
            viewport->specialPanelB = 0;
            break;
        default:
        closePanel:
            panel->methods->Close(panel);
            *child = -1;
            break;
        }
    }

    Panel* root = g_RootPanel_14D4DCFE8;
    viewport->active = 0;
    viewport->updating = wasUpdating;
    if (!g_SuppressShutdownCallbacks_14D46CBD9)
    {
        if (void* script = g_OnClose_14171FF68)
        {
            CallScript_141055BF0(g_VM_14D4151F0, script, nullptr, 0, nullptr, nullptr);
            if (g_SuppressShutdownCallbacks_14D46CBD9)
                goto notifyRoot;
        }
        if (void* script = g_OnShutdown_14171FF48)
            CallScript_141055BF0(g_VM_14D4151F0, script, nullptr, 0, nullptr, nullptr);
    }

notifyRoot:
    NotifyRootPanel_14092B8C0(root);
}
} // namespace src_m2

// --- Merged from zqce_weapon_name.cpp ---
namespace src_m3 {
// Client entities: sets the weapon name index on a C_PropSurvival prop.

namespace
{
struct SurvivalProp
{
    byte pad[0x1310];
    u16 weaponName;
    int attachmentMask;
    u16 weaponIndex;
};

struct StringTable
{
    struct Methods
    {
        void* reserved[9];
        unsigned int (*FindStringIndex)(StringTable*, const char*);
    }* methods;
};

extern "C" const u16 g_InvalidWeaponIndex;
extern "C" StringTable* g_WeaponNameTable;
extern "C" const u16* FindWeapon_1408E3B70(const char*);
extern "C" void ClientScriptError_1408DDB70(const char*, ...);
}

// @decomp va=0x140883a40 symbol=SurvivalProp_SetWeaponName status=cleaned name=C_PropSurvival::SetWeaponName subsys=client_entities
extern "C" DECOMP_NOINLINE void SurvivalProp_SetWeaponName(SurvivalProp* prop, const char* name)
{
    if (!name || !*name)
    {
        ClientScriptError_1408DDB70("Tried to set survival prop name to an empty string!");
        return;
    }

    prop->attachmentMask = 0;
    prop->weaponName = 255;
    prop->weaponIndex = g_InvalidWeaponIndex;
    unsigned int index = g_WeaponNameTable->methods->FindStringIndex(g_WeaponNameTable, name);
    if (index == 0xffff)
    {
        ClientScriptError_1408DDB70("Client script tried to survival prop to weapon name %s, which was not precached on the server. Make sure it is precached (PrecacheWeapon()) on the server.", name);
        return;
    }
    prop->weaponName = static_cast<u16>(index);
    if (const u16* weaponIndex = FindWeapon_1408E3B70(name))
        prop->weaponIndex = *weaponIndex;
}
} // namespace src_m3

// --- Merged from zqnt_poseh.cpp ---
namespace src_m4 {
namespace WeaponPose
{
struct Renderable
{
    struct Functions
    {
        void *pad[11];
        void *(*GetModel)(Renderable*);
    } *vt;
};
struct Animating
{
    byte pad[0xf0c];
    int sequence;
};
struct Owner
{
    struct Functions
    {
        void *pad[34];
        Animating *(*GetAnimating)(Owner*);
    } *vt;
};
struct Handle
{
    unsigned value;
    Owner *Get() const;
};
struct Weapon
{
    byte pad[0x1300];
    Handle owner;
};
struct Entry
{
    Owner *entity;
    unsigned serial;
    byte pad[20];
};
struct Clone
{
    void *vt;
    unsigned handle;
    int reserved;
    Renderable render;
    byte pad[0xf0c - 24];
    int sequence;
    byte pad2[0x10e0 - 0xf10];
    void *studio;
    byte pad3[0x1338 - 0x10e8];
    Weapon *weapon;
    byte pad4[0x1374 - 0x1340];
    bool usesPose;
    int ads, crouch, oneHand, pitch, yaw, charge;
};


extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern byte g_Manager_1422C1330[];
    void BaseUpdate_1405FC7D0(Clone*);
    void UpdateStudio_1407CA870(Clone*);
    int StudioPoseIndex(void*, const char*);
    void Schedule_1405D6990(void*, unsigned*, float);
}

static DECOMP_NOINLINE int LookupPose_1405FA2B0(Clone*, void *studio, const char *name)
{
    return StudioPoseIndex(studio, name);
}

FORCEINLINE Owner *Handle::Get() const
{
    if (value == ~0u)
        return nullptr;
    int index = value == ~0u ? 65535 : int(value & 65535);
    Entry *entry = &g_Entities_141F33F58[index];
    return entry->serial == (value >> 16) ? entry->entity : nullptr;
}

// @decomp va=0x14062cd40 symbol=UpdateClonePose_14062CD40 status=cleaned name=C_CombatWeaponClone::vfunc_75 subsys=client_entities
extern "C" void UpdateClonePose_14062CD40(Clone *self)
{
    BaseUpdate_1405FC7D0(self);
    if (!self->studio && self->render.vt->GetModel(&self->render))
        UpdateStudio_1407CA870(self);
    auto studio = self->studio;
    if (studio)
    {
        self->ads = LookupPose_1405FA2B0(self, studio, "ads_blend");
        self->crouch = LookupPose_1405FA2B0(self, studio, "crouchFraction");
        self->oneHand = LookupPose_1405FA2B0(self, studio, "oneHandFraction");
        self->pitch = LookupPose_1405FA2B0(self, studio, "aimPitch");
        self->yaw = LookupPose_1405FA2B0(self, studio, "aimYaw");
        self->charge = LookupPose_1405FA2B0(self, studio, "chargeFraction");
        if (auto owner = self->weapon->owner.Get())
            if (auto anim = owner->vt->GetAnimating(owner))
                self->sequence = anim->sequence;
        self->usesPose = self->ads >= 0 || self->crouch >= 0 || self->oneHand >= 0 ||
                         self->pitch >= 0 || self->yaw >= 0 || self->charge >= 0;
        unsigned handle = self->handle;
        Schedule_1405D6990(g_Manager_1422C1330, &handle, 0.0f);
    }
    else
    {
        self->ads = -1;
        self->crouch = -1;
        self->oneHand = -1;
        self->pitch = -1;
        self->yaw = -1;
        self->charge = -1;
        self->usesPose = false;
    }
}
}
} // namespace src_m4

// --- Merged from zqnt_surfaceinit.cpp ---
namespace src_m5 {
namespace Breakable
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual byte *Alloc(size_t) = 0;
};
struct Methods
{
    void *pad[32];
    void (*Init)(byte*, int, int, bool);
};
extern "C"
{
    extern Allocator *g_Allocator_14D40B538;
    Allocator *Create_140462930();
    void InitBase_1406161B0(byte*);
    void *Clear_14119FFD0(void*, int, size_t);
    extern Methods g_Table_1413D3528;
    extern byte g_Table_1413E0CC8[], g_Table_1413E4E38[], g_Table_1413E21B8[];
    extern byte g_Table_1413D6268[], g_Table_1413DEF78[];
}

template<typename T>
static FORCEINLINE T& Field(byte *self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}

struct Base { byte pad[24]; };
struct Networkable { byte pad2[0xf00 - 24]; };
struct Surface : Base, Networkable
{
    static FORCEINLINE void *operator new(size_t size) noexcept
    {
        if (!g_Allocator_14D40B538)
            g_Allocator_14D40B538 = Create_140462930();
        byte *self = g_Allocator_14D40B538->Alloc(0xf00);
        Clear_14119FFD0(self, 0, 0xf00);
        return self;
    }
    FORCEINLINE Surface()
    {
        auto self = reinterpret_cast<byte*>(this);
        InitBase_1406161B0(self);
        auto networkable = reinterpret_cast<byte*>(static_cast<Networkable*>(this));
        Field<Methods*>(self, 0) = &g_Table_1413D3528;
        Field<byte*>(self, 0x10) = g_Table_1413E0CC8;
        Field<byte*>(networkable, 0) = g_Table_1413E4E38;
        Field<byte*>(self, 0x20) = g_Table_1413E21B8;
        Field<byte*>(self, 0x28) = g_Table_1413D6268;
        Field<byte*>(self, 0xa00) = g_Table_1413DEF78;
        Field<s64>(reinterpret_cast<byte*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)self))), 0xa58) = 0;
        Field<s64>(self, 0xa60) = 0;
        Field<s64>(self, 0xa68) = 0;
        Field<unsigned>(self, 0xa78) = 0xffff0000;
        Field<int>(self, 0xa70) = -1;
        Field<int>(self, 0xa74) = 0xffff;
        Field<s64>(self, 0xa80) = 0;
        Field<void*>(self, 0xd88) = nullptr;
        Field<void*>(self, 0xda0) = nullptr;
        Field<void*>(self, 0xdb8) = nullptr;
        Field<void*>(self, 0xdd0) = nullptr;
        Field<void*>(self, 0xde8) = nullptr;
        Field<void*>(self, 0xe00) = nullptr;
        Field<void*>(self, 0xe18) = nullptr;
        Field<void*>(self, 0xe30) = nullptr;
        Field<void*>(self, 0xe48) = nullptr;
        Field<void*>(self, 0xe60) = nullptr;
        Field<s64>(self, 0xa18) = 0;
        Field<s64>(self, 0xa20) = 0;
        Field<void*>(self, 0xe78) = nullptr;
        Field<s64>(self, 0xa28) = 0;
        Field<void*>(self, 0xe90) = nullptr;
        Field<void*>(self, 0xea8) = nullptr;
        Field<s64>(self, 0xa30) = 0;
        Field<s64>(self, 0xa38) = 0;
        Field<void*>(self, 0xec0) = nullptr;
        Field<s64>(self, 0xa40) = 0;
        Field<int>(self, 0x4dc) |= 0x800;
        self[0xa48] = 0;
        Field<int>(self, 0xa50) = 0;
        Clear_14119FFD0(self + 0xb88, 0xff, 256);
    }
};

// @decomp va=0x140638450 symbol=CreateSurface_140638450 status=cleaned name=CreateSurface subsys=client_entities
extern "C" byte *CreateSurface_140638450(int index, int serial)
{
    auto surface = new Surface;
    auto self = reinterpret_cast<byte*>(surface);
    if (!self)
        return nullptr;
    Field<Methods*>(self, 0)->Init(self, index, serial, true);
    return reinterpret_cast<byte*>(static_cast<Networkable*>(surface));
}
}
} // namespace src_m5

// --- Merged from zqsclient_animation_history.cpp ---
namespace src_m6 {
namespace
{
struct Entity;
struct EntityVtable
{
    void* reserved[0x3f8 / sizeof(void*)];
    void (*enable)(Entity*, bool);
};

struct Sample
{
    bool valid;
    byte reserved[3];
    int sequence;
    byte* data;
};

struct History
{
    Sample samples[750];
    byte reserved2EE0[8];
    byte* primary;
    int head, count;
    int bytesPerSample;
    int padding;
    byte* storage;
};

struct Entity
{
    EntityVtable* vtable;
    byte reserved8[0x38 - 8];
    int index;
    byte reserved3C[0x764 - 0x3c];
    int order;
    byte reserved768[0x808 - 0x768];
    int group;
    byte reserved80C[0x8a0 - 0x80c];
    bool initialized;
    byte reserved8A1[7];
    History* history;
};

struct Owner;
struct OwnerVtable
{
    void* reserved[0x550 / sizeof(void*)];
    void* (*player)(Owner*);
};
struct Owner { OwnerVtable* vtable; };

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};

struct PendingList
{
    Entity** data;
    s64 capacity, growth;
    int count;
    byte unused[0x1c];
};

extern "C"
{
    extern Allocator* g_Allocator_14D40B538;
    extern byte g_PendingLists_16432C028[];

    Allocator* CreateGlobalMemAlloc_140462930();
    void* ClearMemory_14119FFD0(void*, int, size_t);
    int GetSampleSize_1406226D0(Entity*);
    void Grow_1406B65D0(PendingList*, s64);
    void* Move_14119E100(void*, const void*, size_t);
    void UpdateAnimationSamples(Entity*, int, int);
}

static FORCEINLINE bool Less(const Entity* a, const Entity* b)
{
    int first = a->index, second = b->index;
    if (first < 0)
    {
        if (second < 0)
            return a->order < b->order;
        first = 0x4000;
    }
    if (second < 0)
        second = 0x4000;
    return first < second;
}

template<bool Insert>
static FORCEINLINE int Search(const PendingList* list, Entity* const& entity)
{
    int first = 0, last = list->count - 1;
    while (first <= last)
    {
        int mid = (first + last) >> 1;
        if (Less(list->data[mid], entity))
            first = mid + 1;
        else if (Less(entity, list->data[mid]))
            last = mid - 1;
        else
            return mid;
    }
    return Insert ? last : -1;
}

static DECOMP_NOINLINE int FindPendingEntity_140698620(const PendingList* list, Entity* const& entity)
{
    return Search<false>(list, entity);
}

static DECOMP_NOINLINE int AddPendingEntity_1406984D0(PendingList* list, Entity* const& entity)
{
    const int index = Search<true>(list, entity) + 1;
    const s64 grow = s64(list->count + 1) - list->capacity;
    if (grow > 0)
        Grow_1406B65D0(list, grow);
    ++list->count;
    const s64 toMove = list->count - index - 1;
    if (toMove > 0)
        Move_14119E100(&list->data[index + 1], &list->data[index], toMove * sizeof(Entity*));
    list->data[index] = entity;
    return index;
}

static FORCEINLINE void* Allocate(size_t bytes)
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateGlobalMemAlloc_140462930();
    return allocator->Alloc(bytes);
}

static DECOMP_NOINLINE void PopOldSamples_1406220D0(Entity* entity, int limit)
{
    if (!entity->initialized)
        return;
    auto* history = entity->history;
    if (!history->storage)
        return;
    auto* sample = &history->samples[history->head];
    while (sample->valid && sample->sequence < limit)
    {
        sample->valid = false;
        --history->count;
        history->head = static_cast<int>((static_cast<u64>(history->head) + 1) % 750);
        sample = &history->samples[history->head];
    }
}

// The shared sample dispatcher reserves unused argument slots.
struct Unused {};
static DECOMP_NOINLINE void UpdateSamples_1406221F0(Entity* entity, void*, int sample, int mode, Unused)
{
    UpdateAnimationSamples(entity, sample, mode);
}
}

// Keep the shared sample controls callable with values provided by the caller.
extern "C" __declspec(dllexport) void DispatchAnimationSamples(Entity* entity, int sample, int mode)
{
    UpdateSamples_1406221F0(entity, nullptr, sample, mode, {});
}

extern "C" __declspec(dllexport) void TrimAnimationSamples(Entity* entity, int limit)
{
    PopOldSamples_1406220D0(entity, limit);
}

// @decomp va=0x1406202f0 symbol=InitializeAnimationHistory_1406202F0 status=cleaned name=InitializeAnimationHistory subsys=client_entities
extern "C" DECOMP_NOINLINE void InitializeAnimationHistory_1406202F0(Entity* entity, Owner* owner)
{
    if (!entity->initialized)
    {
        auto* history = static_cast<History*>(Allocate(sizeof(History)));
        entity->history = history;
        ClearMemory_14119FFD0(history, 0, sizeof(History));

        const int stride = GetSampleSize_1406226D0(entity);
        history->bytesPerSample = stride;
        history->primary = static_cast<byte*>(Allocate(stride));
        ClearMemory_14119FFD0(history->primary, 0, stride);

        const unsigned storageSize = stride * 750;
        history->storage = static_cast<byte*>(Allocate(storageSize));
        ClearMemory_14119FFD0(history->storage, 0, storageSize);
        auto* sample = &history->samples[1];
        for (unsigned i = 0; i < 750; i += 2, sample += 2)
        {
            sample[-1].data = history->storage + i * stride;
            sample[0].data = history->storage + (i + 1) * stride;
        }
        history->head = 0;
        history->count = 0;
        entity->initialized = true;
    }
    entity->vtable->enable(entity, true);

    void* player = owner ? owner->vtable->player(owner) : nullptr;
    entity->group = int(player != nullptr) - 1;
    auto* list = reinterpret_cast<PendingList*>(reinterpret_cast<uintptr_t>(g_PendingLists_16432C028) + static_cast<s64>(entity->group) * sizeof(PendingList));
    Entity* pending = entity;
    if (FindPendingEntity_140698620(list, pending) == -1)
        AddPendingEntity_1406984D0(list, pending);
    UpdateSamples_1406221F0(entity, nullptr, 0, -1, {});
    UpdateSamples_1406221F0(entity, nullptr, 0, 0, {});
    return PopOldSamples_1406220D0(entity, 0);
}
} // namespace src_m6

// --- Merged from zqsclient_model_attachment.cpp ---
namespace src_m7 {
namespace ClientAttachmentLookup
{
struct Context;
struct Models;
struct Cache;
struct Allocator;
struct ModelMethods
{
    void* pad;
    void* (*Find)(Models*, int);
    void* gap[34];
    u16 (*GetHandle)(Models*, void*);
};
struct Models { ModelMethods* methods; };
struct CacheMethods
{
    void* pad[13];
    void* (*GetHeader)(Cache*, u16, int);
    void* gap[30];
    void (*Release)(Cache*, Context*);
};
struct Cache { CacheMethods* methods; };
struct AllocationMethods
{
    void* pad[5];
    void (*Free)(Allocator*, void*);
};
struct Allocator { AllocationMethods* methods; };
extern "C" Models* g_models_14D413E20;
extern "C" Cache* g_cache_14D40B328;
extern "C" Allocator* g_allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void Init_14033D8B0(Context*, int, void*, Cache*);
extern "C" bool Valid_14033D9C0(Context*);
extern "C" void Release_14033F180(int, void*);

struct Header
{
    u8 pad[0xf4];
    int attachmentCount;
    int attachmentOffset;
};
struct Attachment
{
    int name;
    u8 pad[56];
};
struct Memory
{
    void* data;
    u64 count;
    s64 grow;

    FORCEINLINE void Purge()
    {
        if (grow < 0)
            return;
        if (data)
        {
            if (!g_allocator_14D40B538)
                g_allocator_14D40B538 = CreateAllocator_140462930();
            g_allocator_14D40B538->methods->Free(g_allocator_14D40B538, data);
            data = nullptr;
        }
        count = 0;
    }

    FORCEINLINE ~Memory() { Purge(); }
};
struct alignas(16) Context
{
    void* pad;
    Header* header;
    void* aux;
    Memory items;
    int size;
    int gap;
    int local;
    int gap2;
    int* storage;
    u8 pad3[0x800];
    void* extra;
    void* pad4;
    void* block;
    u8 pad5[16];
    Cache* cache;
    void* cacheData;
    void* link;
    u16 handle;
    u16 gap6;
    int type;

    FORCEINLINE Context()
    {
        items.data = nullptr;
        _mm_store_si128(reinterpret_cast<__m128i*>(&items.count), _mm_setzero_si128());
        size = 0;
        local = 0;
        storage = &local;
        cache = nullptr;
        cacheData = nullptr;
        link = nullptr;
        handle = 0xffff;
        extra = nullptr;
    }

    FORCEINLINE ~Context()
    {
        Release_14033F180(type, block);
        block = nullptr;
        if (cache)
            cache->methods->Release(cache, this);
        size = 0;
        items.Purge();
    }
};

static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}
}
using namespace ClientAttachmentLookup;


// @decomp va=0x1408e5a90 symbol=ResolveClientAttachment_1408E5A90 status=cleaned name=ResolveClientAttachment subsys=client_entities
extern "C" DECOMP_NOINLINE bool ResolveClientAttachment_1408E5A90(int index, const char* name, int* result)
{
    void* model = g_models_14D413E20->methods->Find(g_models_14D413E20, index);
    if (!model)
        return false;

    u16 handle = g_models_14D413E20->methods->GetHandle(g_models_14D413E20, model);
    void* header = g_cache_14D40B328->methods->GetHeader(g_cache_14D40B328, handle, 0);
    Context context;
    Init_14033D8B0(&context, 0, header, g_cache_14D40B328);
    int resultIndex = -1;
    if (Valid_14033D9C0(&context))
    {
        volatile Header* record = context.header;
        int i = 0;
        const int count = record->attachmentCount;
        _ReadWriteBarrier();
        if (count > 0)
        {
            const auto* attachment = reinterpret_cast<const Attachment*>(
                reinterpret_cast<const byte*>(const_cast<Header*>(record)) + record->attachmentOffset);
            do
            {
                const auto* attachmentName = reinterpret_cast<const char*>(attachment) + attachment->name;
                if (!Compare_140466D30(name, attachmentName))
                {
                    resultIndex = i;
                    break;
                }
                ++i;
                ++attachment;
            } while (i < count);
        }
    }
    if (resultIndex < 0)
        return false;
    *result = resultIndex + 1;
    return true;
}
} // namespace src_m7
