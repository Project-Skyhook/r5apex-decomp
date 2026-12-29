// Consolidated Source Engine decompilation unit.
#include <string.h>
#include <intrin.h>
#include "tier0/platform.h"
#include "vscript/script_numeric.h"
#include "vscript/script_instance.h"

// --- Merged from zqce_tweaklight.cpp ---
namespace src_m0 {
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
struct Data { const char *text,*current,*next; };
struct TweakLight
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(TweakLight*,const char*,int);
    } *vt;
    void *handle;
    void *render, *release, *network, *think;
    byte pad[0x458 - 0x30];
    Collision collision;
    byte gap[0xa00 - 0x498];
    int index;
};
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern byte g_CollisionList_14C01BAA0[];
    extern TweakLight::Table g_Light_1413FD898;
    extern void *g_Render_1413F6328[], *g_Release_1413F4FA8[], *g_Network_1413FEBA0[], *g_Think_1413FB440[];
    TweakLight* Allocate_14061E330(size_t);
    void Base_1406161B0(TweakLight*);
    void Parse_1407D57A0(TweakLight*,Data*);
    int Atoi_1411ADD80(const char*);
    void Spawn_1406DB370(TweakLight*, Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SolidChanged_1407F12F0(Collision*);
    void Disable_1407F15D0(Collision*, int);
    void Unlink_1402EE9D0(void*, u16);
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

// @decomp va=0x1406dbf00 symbol=SpawnTweakLight_1406DBF00 status=cleaned name=SpawnTweakLight subsys=client_entities
extern "C" DECOMP_NOINLINE const char* SpawnTweakLight_1406DBF00(Data* data)
{
    char value[2048];
    bool found = GetKey(data->text, "script_tweakable", value);
    if (Atoi_1411ADD80(value) && found)
    {
        ++g_Creating_14D4138EC;
        auto* self = Allocate_14061E330(0xa80);
        if (self)
        {
            Base_1406161B0(self);
            self->vt = &g_Light_1413FD898;
            self->render = g_Render_1413F6328;
            self->release = g_Release_1413F4FA8;
            self->network = g_Network_1413FEBA0;
            self->think = g_Think_1413FB440;
            self->index = -1;
        }
        else
            self = nullptr;
        --g_Creating_14D4138EC;
        if (self)
        {
            Parse_1407D57A0(self, data);
            if (self->vt->Init(self,nullptr,0))
            {
                Collision& c = self->collision;
                SetFlags(c, c.flags | 0x1000);
                SetFlags(c, c.flags | 0x4000);
                if (!c.disabled++ && c.handle)
                    Disable_1407F15D0(&c, 0);
                if (c.handle)
                {
                    Unlink_1402EE9D0(g_CollisionList_14C01BAA0, c.handle);
                    c.handle = 0;
                }
                if (GetKey(data->text, "tweak_light_index", value))
                    self->index = Atoi_1411ADD80(value);
                Spawn_1406DB370(self, data);
            }
        }
    }
    else
        return data->next;
    return reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<s64>(data->next))));
}
} // namespace src_m0

// --- Merged from zqce_unlink_client_node_90d570.cpp ---
namespace src_m1 {
namespace
{
struct Node
{
    void* item;
    u32 data;
    u16 prev, next;
};

struct List
{
    Node* nodes;
    u16 capacity;
    byte pad[14];
    u16 head, tail, freeHead, count, allocated, last;
};
}

// @decomp va=0x14090d570 symbol=UnlinkClientNode_14090D570 status=cleaned name=sub_14090d570 subsys=client_entities
extern "C" DECOMP_NOINLINE void UnlinkClientNode_14090D570(List* list, u16 index)
{
    const u16 invalid = 0xffff;
    if (index >= list->capacity || index > list->last)
        return;

    if (list->nodes[index].prev == index)
        return;
    Node& node = list->nodes[index];

    if (node.prev != invalid)
        list->nodes[node.prev].next = node.next;
    else
        list->head = node.next;
    if (node.next != invalid)
        list->nodes[node.next].prev = node.prev;
    else
        list->tail = node.prev;

    node.prev = node.next = index;
    --list->count;
}
} // namespace src_m1

// --- Merged from zqce_url.cpp ---
namespace src_m2 {
// Client UI: constructs and initializes a URL button control.

namespace
{
using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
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

static FORCEINLINE void Install(bool& installed, const char* panel, const char* event, void (*handler)(), const char* key = nullptr)
{
    if (installed)
        return;
    installed = true;
    PanelMethod raw = {handler, 0, 0, 0};
    auto* map = FindMessages_1404D4190(GetMessages_1404D4770(), panel);
    PanelMessage message;
    message.name = event;
    message.method = raw;
    message.count = key ? 1 : 0;
    message.type1 = key ? 2 : 0;
    message.key1 = key;
    message.type2 = 0;
    message.key2 = nullptr;
    message.index1 = 0;
    message.index2 = 0;
    message.flags = 0;
    AddMessage_1402227B0(map, &message);
}

struct Methods;
struct Button
{
    Methods* methods;
    byte pad[0x316];
    bool pressed, armed;
    byte reserved[20];
    int x, y;
};
extern "C" void Button_Init_1404AAA00(Button*, void*, const char*, const char*);
extern "C" void Setup_140925730(Button*);
extern "C" void Press_140511930();
extern "C" void Hotkey_1409268F4();
extern "C" void SetState_1404A81C8();
static bool g_Press_1696E9778;
static bool g_Hotkey_1696E9769;
static bool g_SetState_1696E9780;
extern "C" Methods g_Methods_14147E550;
extern "C" const char* Create_140925390();
static bool g_MessagesRegistered_1696E97B5;
static bool g_AnimationsRegistered_1696E97A2;
static bool g_VariablesRegistered_1696E97A0;
}

// @decomp va=0x140925400 symbol=URLButton_Init_140925400 status=cleaned name=URLButton_Init subsys=client_entities
extern "C" DECOMP_NOINLINE Button* URLButton_Init_140925400(Button* self, void* parent = nullptr,
    const char* name = nullptr, const char* text = "URLButton", void* target = nullptr, const char* command = nullptr)
{
    Button_Init_1404AAA00(self, nullptr, nullptr, "URLButton");
    self->methods = &g_Methods_14147E550;
    if (!g_MessagesRegistered_1696E97B5)
    {
        g_MessagesRegistered_1696E97B5 = true;
        auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "URLButton");
        entry->className = Create_140925390;
        entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "Label");
    }

    if (!g_AnimationsRegistered_1696E97A2)
    {
        g_AnimationsRegistered_1696E97A2 = true;
        auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "URLButton");
        entry->className = Create_140925390;
        entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "Label");
    }

    if (!g_VariablesRegistered_1696E97A0)
    {
        g_VariablesRegistered_1696E97A0 = true;
        auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "URLButton");
        entry->className = Create_140925390;
        entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "Label");
    }

    Install(g_Press_1696E9778, "URLButton", "PressButton", Press_140511930);
    Install(g_Hotkey_1696E9769, "URLButton", "Hotkey", Hotkey_1409268F4);
    Install(g_SetState_1696E9780, "URLButton", "SetState", SetState_1404A81C8, "state");
    self->pressed = self->armed = false;
    _WriteBarrier();
    self->x = self->y = 0;
    Setup_140925730(self);
    return self;
}
} // namespace src_m2

// --- Merged from zqce_user_messages.cpp ---
namespace src_m3 {
// Register client user messages with their payload sizes.

namespace
{
// The registration function ignores the first argument slot.
using RegistryTag = float;
extern "C" RegistryTag RegisterMessage_1408AC810(RegistryTag, const char*, int);
}

// @decomp va=0x140922090 symbol=RegisterUserMessages_140922090 status=cleaned name=RegisterUserMessages subsys=client_entities
extern "C" DECOMP_NOINLINE RegistryTag RegisterUserMessages_140922090(RegistryTag tag)
{
    tag = RegisterMessage_1408AC810(tag, "Geiger", 1);
    tag = RegisterMessage_1408AC810(tag, "Train", 1);
    tag = RegisterMessage_1408AC810(tag, "HudText", -1);
    tag = RegisterMessage_1408AC810(tag, "SayText", -1);
    tag = RegisterMessage_1408AC810(tag, "AnnounceText", -1);
    tag = RegisterMessage_1408AC810(tag, "TextMsg", -1);
    tag = RegisterMessage_1408AC810(tag, "HudMsg", -1);
    tag = RegisterMessage_1408AC810(tag, "ResetHUD", 1);
    tag = RegisterMessage_1408AC810(tag, "ItemPickup", -1);
    tag = RegisterMessage_1408AC810(tag, "ShowMenu", -1);
    tag = RegisterMessage_1408AC810(tag, "Shake", 13);
    tag = RegisterMessage_1408AC810(tag, "Fade", 10);
    tag = RegisterMessage_1408AC810(tag, "VGUIMenu", -1);
    tag = RegisterMessage_1408AC810(tag, "Rumble", 3);
    tag = RegisterMessage_1408AC810(tag, "Damage", -1);
    tag = RegisterMessage_1408AC810(tag, "VoiceMask", 33);
    tag = RegisterMessage_1408AC810(tag, "RequestState", 0);
    tag = RegisterMessage_1408AC810(tag, "WeapProjFireCB", 66);
    tag = RegisterMessage_1408AC810(tag, "PredSVEvent", -1);
    tag = RegisterMessage_1408AC810(tag, "CreditsMsg", 1);
    tag = RegisterMessage_1408AC810(tag, "LogoTimeMsg", 4);
    tag = RegisterMessage_1408AC810(tag, "AchievementEvent", -1);
    tag = RegisterMessage_1408AC810(tag, "UpdateJalopyRadar", -1);
    tag = RegisterMessage_1408AC810(tag, "CurrentTimescale", 4);
    tag = RegisterMessage_1408AC810(tag, "DesiredTimescale", 13);
    tag = RegisterMessage_1408AC810(tag, "CreditsPortalMsg", 1);
    tag = RegisterMessage_1408AC810(tag, "InventoryFlash", 5);
    tag = RegisterMessage_1408AC810(tag, "IndicatorFlash", 5);
    tag = RegisterMessage_1408AC810(tag, "ControlHelperAnimate", 2);
    tag = RegisterMessage_1408AC810(tag, "TakePhoto", 5);
    tag = RegisterMessage_1408AC810(tag, "Flash", 16);
    tag = RegisterMessage_1408AC810(tag, "HudPingIndicator", 12);
    tag = RegisterMessage_1408AC810(tag, "OpenRadialMenu", -1);
    tag = RegisterMessage_1408AC810(tag, "AddLocator", -1);
    tag = RegisterMessage_1408AC810(tag, "MPMapCompleted", 2);
    tag = RegisterMessage_1408AC810(tag, "MPMapIncomplete", 2);
    tag = RegisterMessage_1408AC810(tag, "MPMapCompletedData", -1);
    tag = RegisterMessage_1408AC810(tag, "MPTauntEarned", -1);
    tag = RegisterMessage_1408AC810(tag, "MPTauntUnlocked", -1);
    tag = RegisterMessage_1408AC810(tag, "MPTauntLocked", -1);
    tag = RegisterMessage_1408AC810(tag, "MPAllTauntsLocked", -1);
    tag = RegisterMessage_1408AC810(tag, "PortalFX_Surface", -1);
    tag = RegisterMessage_1408AC810(tag, "ChangePaintColor", 5);
    tag = RegisterMessage_1408AC810(tag, "StartSurvey", 4);
    tag = RegisterMessage_1408AC810(tag, "ApplyHitBoxDamageEffect", 6);
    tag = RegisterMessage_1408AC810(tag, "SetMixLayerTriggerFactor", -1);
    tag = RegisterMessage_1408AC810(tag, "TransitionFade", 4);
    tag = RegisterMessage_1408AC810(tag, "HudElemSetVisibility", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemLabelSetText", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemImageSet", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemSetColor", -1);
    tag = RegisterMessage_1408AC810(tag, "HudElemSetColorBG", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteUntypedFunctionCall", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteFunctionCall", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteFunctionCallsChecksum", -1);
    tag = RegisterMessage_1408AC810(tag, "PlayerNotifyDidDamage", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteBulletFired", -1);
    tag = RegisterMessage_1408AC810(tag, "RemoteWeaponReload", -1);
    return tag;
}
} // namespace src_m3

// --- Merged from zqce_utlvec4d8_911980.cpp ---
namespace src_m4 {
// ---------------------------------------------------------------------------
// Source Engine client CUtlVector / CUtlRBTree Grow and AddToTail templates
// ---------------------------------------------------------------------------

struct IMemAlloc_Client4D8
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc_Client4D8* g_pMemAlloc;
extern "C" IMemAlloc_Client4D8* CreateGlobalMemAlloc();

static __forceinline IMemAlloc_Client4D8* GetMemAlloc_Client4D8()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct UtlMem64_Client4D8
{
    u8* m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    static __forceinline s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            nAllocationCount = (1 + ((nNewSize - 1) / nGrowSize)) * nGrowSize;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    __forceinline void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, num, static_cast<s64>(ElemSize));
        if (nNew < num)
        {
            if (nNew == 0 && num < 0)
                nNew = -1;
            else
            {
                while (nNew < num)
                    nNew = (nNew + num) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client4D8()->Realloc(m_pMemory, m_nAllocationCount * ElemSize));
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = static_cast<u8*>(GetMemAlloc_Client4D8()->Alloc(nBytes));
        }
    }
};

template <size_t ElemSize>
struct UtlVec64_Client4D8
{
    UtlMem64_Client4D8<ElemSize> m_Memory; // +0x00
    s32                     m_Size;   // +0x18
};

extern "C" {

// @decomp va=0x140911980 symbol=UtlVec4D8_Grow_911980 status=cleaned name=sub_140911980 subsys=client_entities
void UtlVec4D8_Grow_911980(UtlVec64_Client4D8<0x4d8>* pVec, s32 num)
{
    s32 elem = pVec->m_Size;
    s64 need = static_cast<s64>(elem + num) - pVec->m_Memory.m_nAllocationCount;
    if (need > 0)
        pVec->m_Memory.EnsureCapacity(static_cast<s64>(elem + num));
    pVec->m_Size += num;
}
}
} // namespace src_m4

// --- Merged from zqce_viewport_find_panel_6f1b50.cpp ---
namespace src_m5 {
// Look up a viewport panel by name.

namespace
{
struct Panel;
struct Pair
{
    const char* name;
    Panel* panel;
};
struct Node
{
    int left, right, parent, tag;
    Pair value;
};
struct Tree
{
    bool (*Less)(const Pair&, const Pair&);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
struct Viewport
{
    byte reserved[8];
    Tree tree;
};
extern "C" Node* GetNode_140711BF0(Tree*, int);

static FORCEINLINE int Find(Tree& tree, const Pair& key)
{
    int index = tree.root;
    while (index != -1)
    {
        if (tree.Less(key, tree.nodes[index].value))
            index = GetNode_140711BF0(&tree, index)->left;
        else if (tree.Less(tree.nodes[index].value, key))
            index = GetNode_140711BF0(&tree, index)->right;
        else
            break;
    }
    return index;
}
}

// @decomp va=0x1406f1b50 symbol=ViewportFindPanel_1406F1B50 status=cleaned name=sub_1406f1b50 subsys=client_entities
extern "C" DECOMP_NOINLINE Panel* ViewportFindPanel_1406F1B50(Viewport* self, const char* name)
{
    if (name)
    {
        Pair key;
        key.name = name;
        int index = Find(self->tree, key);
        if (index != -1)
            return self->tree.nodes[index].value.panel;
    }
    return nullptr;
}
} // namespace src_m5

// --- Merged from zqce_write_trace_result_8b47c0.cpp ---
namespace src_m6 {
// Client trace: populates a Squirrel trace result struct with surface and entity data.

namespace TraceResults
{
using namespace ScriptNumeric;
struct Trace
{
    u8 pad[16];
    float hit[4];
    float normal[4];
    float fraction;
    int contents;
    bool allSolid, startSolid;
    u8 gap[14];
    u8 surface;
    u8 reserved;
    u16 flags;
    u8 gap2[4];
    float leftSolid;
    int group;
    u8 gap3[8];
    void* entity;
    int bone, hitbox;
};
struct Surfaces;
struct Methods
{
    void* pad[8];
    const char* (*Name)(Surfaces*, int);
};
struct Surfaces { Methods* methods; };
extern "C" Surfaces* g_surfaces_14171F278;
extern "C" void PushEntity_1405A8EB0(VM*, void*);
extern "C" void PushVector_141061D30(VM*, const float*);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushBool_141061CD0(VM*, int);
extern "C" void SetField_1410633B0(VM*, int);
extern "C" int g_key_142394D38;
extern "C" int g_key_142394D78;
extern "C" int g_key_142394BE8;
extern "C" int g_key_142394C88;
extern "C" int g_key_142394CC8;
extern "C" int g_key_142394C08;
extern "C" int g_key_142394D98;
extern "C" int g_key_142394C68;
extern "C" int g_key_142394C28;
extern "C" int g_key_142394CA8;
extern "C" int g_key_142394D58;
extern "C" int g_key_142394C48;
extern "C" int g_key_142394CE8;

static FORCEINLINE void PushInt(VM* vm, int n)
{
    Value value;
    value.tag = 0x5000002;
    value.object = nullptr;
    value.integer = n;
    PushValue(vm, value);
}

static FORCEINLINE void PushFloat(VM* vm, float n)
{
    Value value;
    value.tag = 0x5000004;
    value.object = nullptr;
    value.number = n;
    PushValue(vm, value);
}
}
using namespace TraceResults;

// @decomp va=0x1408b47c0 symbol=WriteTraceResult_1408B47C0 status=cleaned name=WriteTraceResult subsys=client_entities
extern "C" DECOMP_NOINLINE void WriteTraceResult_1408B47C0(VM* vm, const Trace* trace)
{
    bool sky = (trace->flags & 4) != 0;
    const char* surfaceName = g_surfaces_14171F278->methods->Name(g_surfaces_14171F278, trace->surface);
    PushEntity_1405A8EB0(vm, trace->entity);
    SetField_1410633B0(vm, g_key_142394D38);
    PushVector_141061D30(vm, trace->hit);
    SetField_1410633B0(vm, g_key_142394D78);
    PushVector_141061D30(vm, trace->normal);
    SetField_1410633B0(vm, g_key_142394BE8);
    PushString_141061A50(vm, surfaceName, -1);
    SetField_1410633B0(vm, g_key_142394C88);
    PushInt(vm, trace->surface);
    SetField_1410633B0(vm, g_key_142394CC8);
    PushFloat(vm, trace->fraction);
    SetField_1410633B0(vm, g_key_142394C08);
    PushFloat(vm, trace->leftSolid);
    SetField_1410633B0(vm, g_key_142394D98);
    PushInt(vm, trace->group);
    SetField_1410633B0(vm, g_key_142394C68);
    PushInt(vm, trace->hitbox);
    SetField_1410633B0(vm, g_key_142394C28);
    PushBool_141061CD0(vm, trace->startSolid);
    SetField_1410633B0(vm, g_key_142394CA8);
    PushBool_141061CD0(vm, trace->allSolid);
    SetField_1410633B0(vm, g_key_142394D58);
    PushBool_141061CD0(vm, sky);
    SetField_1410633B0(vm, g_key_142394C48);
    PushInt(vm, trace->contents);
    SetField_1410633B0(vm, g_key_142394CE8);
}
} // namespace src_m6

// --- Merged from zqnt_captionSP.cpp ---
namespace src_m7 {
namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad[47];
        void (*SetParent)(Panel*, void*);
    }* methods;
    byte base[0x90];
    int flags;
    byte gap[0x280 - 0x9c];
};
struct HudCloseCaptionSPPositioningProxy
{
    struct Methods { void* head; }* methods;
    bool registered;
    int flags;
    int handle;
    const char* name;
    u16 index;
    void* inputs[3];
    int count;
    void* metadata;
    Panel panel;
};
struct UI
{
    struct Methods
    {
        void* pad[9];
        Panel* (*GetRoot)(UI*);
    }* methods;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* Clear_14119FFD0(void*, int, size_t);
extern "C" UI UI_141F29880;
extern "C" void PanelInit_1404C1920(Panel*, void*, const char*);
extern "C" void Enable_1404CDFD0(Panel*, bool);
extern "C" HudCloseCaptionSPPositioningProxy::Methods Base_1413FEDD0;
extern "C" Panel::Methods Panel_1413F8A60;
static_assert(sizeof(HudCloseCaptionSPPositioningProxy)==0x2d0, "caption panel size");
extern "C" HudCloseCaptionSPPositioningProxy::Methods Methods_1413FC1F0;

using ClassNameFn = const char* (*)();

struct Messages
{
    byte reserved[0x28];
    Messages* base;
    ClassNameFn className;
};
extern "C" void* GetMessages_1404D4770();
extern "C" Messages* FindMessages_1404D4190(void*, const char*);

struct Animations
{
    byte reserved[0x20];
    Animations* base;
    ClassNameFn className;
};
extern "C" void* GetAnimations_140489E10();
extern "C" Animations* FindAnimations_140489AF0(void*, const char*);

struct Variables
{
    byte reserved[0x28];
    Variables* base;
    byte pad[0x40];
    ClassNameFn className;
};
extern "C" void* GetVariables_1404D4800();
extern "C" Variables* FindVariables_1404D4540(void*, const char*);

extern "C" const char* CaptionName_1406F52E0();
static bool g_MessagesRegistered_1696DDC62;
static bool g_AnimationsRegistered_1696DDC30;
static bool g_VariablesRegistered_1696DE100;
}

// @decomp va=0x1406f52f0 symbol=ConstructHudCloseCaptionSPPositioningProxy_1406F52F0 status=cleaned name=HudCloseCaptionSPPositioningProxy_Ctor subsys=client_entities
extern "C" DECOMP_NOINLINE HudCloseCaptionSPPositioningProxy* ConstructHudCloseCaptionSPPositioningProxy_1406F52F0()
{
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    auto* self = static_cast<HudCloseCaptionSPPositioningProxy*>(Memory_14D40B538->Alloc(sizeof(HudCloseCaptionSPPositioningProxy)));
    Clear_14119FFD0(self, 0, sizeof(*self));
    if (self)
    {
        auto* obj = reinterpret_cast<decltype(self)>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(self))));
        self->methods = &Base_1413FEDD0;
        self->inputs[0] = nullptr;
        self->inputs[1] = nullptr;
        self->inputs[2] = nullptr;
        self->count = 0;
        obj->metadata = nullptr;
        obj->registered = false;
        obj->flags = 0;
        obj->name = "HudCloseCaptionSPPositioningProxy";
        obj->handle = -1;
        obj->index = 0;
        PanelInit_1404C1920(&obj->panel, nullptr, "HudCloseCaptionSPPositioningProxy");
        self->methods = &Methods_1413FC1F0;
        self->panel.methods = &Panel_1413F8A60;

        if (!g_MessagesRegistered_1696DDC62)
        {
            g_MessagesRegistered_1696DDC62 = true;
            auto entry = FindMessages_1404D4190(GetMessages_1404D4770(), "HudCloseCaptionSPPositioningProxy");
            entry->className = CaptionName_1406F52E0;
            entry->base = FindMessages_1404D4190(GetMessages_1404D4770(), "vgui::Panel");
        }

        if (!g_AnimationsRegistered_1696DDC30)
        {
            g_AnimationsRegistered_1696DDC30 = true;
            auto entry = FindAnimations_140489AF0(GetAnimations_140489E10(), "HudCloseCaptionSPPositioningProxy");
            entry->className = CaptionName_1406F52E0;
            entry->base = FindAnimations_140489AF0(GetAnimations_140489E10(), "vgui::Panel");
        }

        if (!g_VariablesRegistered_1696DE100)
        {
            g_VariablesRegistered_1696DE100 = true;
            auto entry = FindVariables_1404D4540(GetVariables_1404D4800(), "HudCloseCaptionSPPositioningProxy");
            entry->className = CaptionName_1406F52E0;
            entry->base = FindVariables_1404D4540(GetVariables_1404D4800(), "vgui::Panel");
        }

        auto* root = UI_141F29880.methods->GetRoot(&UI_141F29880);
        auto* handlers = self->panel.methods;
        if (root)
            handlers->SetParent(&self->panel, root->methods->Handle(root));
        else
            handlers->SetParent(&self->panel, nullptr);
        Enable_1404CDFD0(&self->panel, true);
        return self;
    }
    return nullptr;
}
} // namespace src_m7

// --- Merged from zqnt_clientinfo.cpp ---
namespace src_m8 {
namespace
{
struct MemAlloc
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
};

extern "C" MemAlloc* CreateGlobalMemAlloc_140462930();
extern "C" MemAlloc* g_pMemAlloc_14D40B538;
extern "C" __declspec(noalias) void* Clear_14119FFD0(void*, int, size_t);
extern "C" void* WeaponLimits_Init_140FCBA60(void*);
extern "C" void ResetClientRecord_1408E40A0(u8*);

template<int count>
static DECOMP_FORCEINLINE void ResetIndices(u8* data)
{
    *reinterpret_cast<u16*>(data) = 0xffff;
    ResetIndices<count - 1>(data + 8);
}

template<>
DECOMP_FORCEINLINE void ResetIndices<0>(u8*) {}
}

// @decomp va=0x1408e37d0 symbol=AllocateClientRecord_1408E37D0 status=cleaned name=AllocateClientRecord subsys=client_entities
extern "C" DECOMP_NOINLINE u8* AllocateClientRecord_1408E37D0()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();

    constexpr size_t recordSize = 0x589d8;
    auto record = static_cast<u8*>(g_pMemAlloc_14D40B538->Alloc(recordSize));
    if (record)
    {
        Clear_14119FFD0(record, 0, recordSize);
        WeaponLimits_Init_140FCBA60(record + 0x328);
        WeaponLimits_Init_140FCBA60(record + 0x4c8);
        record[0x668] = 1;
        u8* buffer;
        _ReadWriteBarrier();
        _addcarry_u64(0, 0x579d9, reinterpret_cast<u64>(record), reinterpret_cast<u64*>(&buffer));
        _ReadWriteBarrier();
        *reinterpret_cast<u16*>(record + 0x14d0) = 0xffff;
        ResetIndices<32>(record + 0x243e);
        *reinterpret_cast<u16*>(record + 0x4546) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x4550) = 0xffff;
        *reinterpret_cast<u16*>(record + 0x455a) = 0xffff;
        record[0x579d8] = 0;
        Clear_14119FFD0(buffer, 0, 0x7ff);
        record[0x581d8] = 0;
        Clear_14119FFD0(record + 0x581d9, 0, 0x7ff);
    }
    else
        record = nullptr;
    ResetClientRecord_1408E40A0(record);
    return record;
}
} // namespace src_m8

// --- Merged from zqnt_linkclient.cpp ---
namespace src_m9 {
// Installs method tables on the global touch, table, and link hash structures.

namespace
{
struct Allocator;

struct Methods
{
    void* reserved;
    void* (*allocate)(Allocator*, size_t);
    void* reserved2;
    void* (*resize)(Allocator*, void*, size_t);
    void* reserved3;
    void (*release)(Allocator*, void*);
};

struct Allocator
{
    Methods* methods;
};

extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE void EnsureAllocator()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = CreateGlobalMemAlloc_140462930();
}

struct EntryList
{
    void* entries;
    size_t capacity;
    size_t growth;
    int count;
};

extern "C" void OuterVectorRaw_ClearElements_1401D1990(EntryList*);
extern "C" void OuterVec_AddMultiple_1401D1BE0(EntryList*, int, int);

extern "C" byte g_TouchMethods_141456078;
extern "C" byte g_TableMethods_141459678;
extern "C" byte g_LinkMethods_141458A60;
struct TouchLink;
struct EntityLink;
struct ObjectLink;
template<class T>
static bool EqualKeys(const T* const& left, const T* const& right)
{
    return left == right;
}
template<class T>
static size_t HashKey(const T* const& key)
{
    return reinterpret_cast<size_t>(key) >> 10;
}

template<class T>
struct Table
{
    void* methods;
    EntryList blocks;
    bool (*volatile equal)(const T* const&, const T* const&);
    size_t (*volatile hash)(const T* const&);
    bool initialized;
    int indexMask;

    static FORCEINLINE void* operator new(size_t size)
    {
        EnsureAllocator();
        return g_Allocator_14D40B538->methods->allocate(g_Allocator_14D40B538, size);
    }

    FORCEINLINE Table(void* vtable)
    {
        methods = vtable;
        EntryList* list = &blocks;
        list->entries = nullptr;
        list->capacity = 0;
        list->growth = 0;
        list->count = 0;
        equal = EqualKeys<T>;
        hash = HashKey<T>;
        OuterVectorRaw_ClearElements_1401D1990(list);
        OuterVec_AddMultiple_1401D1BE0(&blocks, blocks.count, 64);
        initialized = true;
        indexMask = 63;
    }
};
extern "C" Table<TouchLink>* g_Touch_142322CF0;
extern "C" Table<EntityLink>* g_Table_142322CE8;
extern "C" Table<ObjectLink>* g_Link_142322CF8;

template<class T>
static FORCEINLINE void Install(Table<T>*& slot, void* methods)
{
    Table<T>* table = new Table<T>(methods);
    slot = slot ? slot : table;
}
}

// @decomp va=0x14084c270 symbol=InitLinkTables_14084C270 status=cleaned name=InitLinkTables subsys=client_entities
extern "C" DECOMP_NOINLINE void InitLinkTables_14084C270()
{
    Install(g_Touch_142322CF0, &g_TouchMethods_141456078);
    Install(g_Table_142322CE8, &g_TableMethods_141459678);
    Install(g_Link_142322CF8, &g_LinkMethods_141458A60);
}
} // namespace src_m9

// --- Merged from zqnt_scriptdispatch.cpp ---
namespace src_m10 {
struct ScriptReference {
    void **vtable;
    unsigned references;
    void Release() {
        if (!(references += -1))
            reinterpret_cast<void (*)(ScriptReference *)>(vtable[1])(this);
    }
};

struct ScriptValue {
    unsigned type;
    unsigned reserved;
    ScriptReference *reference;
    void Assign(const ScriptValue &value) {
        if (value.type & 0x8000000)
            ++value.reference->references;
        if (type & 0x8000000) {
            ScriptReference *previous = reference;
            *this = value;
            previous->Release();
        } else {
            *this = value;
        }
    }
    void Clear() {
        const auto previousType = type;
        type = 0x1000001;
        reserved = 0;
        const unsigned referenceFlag = previousType & 0x8000000;
        if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(referenceFlag)) != 0) {
            ScriptReference *previous = reference;
            reference = nullptr;
            previous->Release();
        } else {
            reference = nullptr;
        }
    }
};

struct ScriptStack {
    char pad00[0x78];
    unsigned int top;
    char pad7c[0xc];
    ScriptValue *values;
};
struct ClientScriptVM {
    void **vtable;
    ScriptStack *stack;
};

extern "C" void ***g_ClientEngine_14D415040;
extern "C" ClientScriptVM *g_ClientVM_14D4151F0;
extern "C" ScriptValue *g_ClientCallback_1417204A8;
extern "C" ScriptValue g_NullContext_142348B20;
extern "C" void PushCallbackArgument_1408CAD90(ScriptStack *, void *);
extern "C" void CallScript_141055F90(ClientScriptVM *, int, int);

// @decomp va=0x1408cb0f0 symbol=DispatchClientCallback status=cleaned name=DispatchClientCallback subsys=client_entities
extern "C" void DispatchClientCallback(void *context) {
    auto engine = g_ClientEngine_14D415040;
    if (!reinterpret_cast<bool (*)(void *)>((*engine)[0xd4])(engine))
        return;

    const ScriptValue *callback = g_ClientCallback_1417204A8;
    ClientScriptVM *vm = g_ClientVM_14D4151F0;
    if (!callback)
        return;

    ScriptValue value = *callback;
    ScriptStack *stack = vm->stack;
    const auto referenceFlag = value.type & 0x8000000;
    if (referenceFlag)
        ++value.reference->references;

    const unsigned callbackIndex = stack->top++;
    stack->values[callbackIndex].Assign(value);
    if (referenceFlag)
        value.reference->Release();

    const auto index = stack->top;
    stack->top = index + 1;
    ScriptValue *slot = &stack->values[index];
    slot->Assign(g_NullContext_142348B20);
    PushCallbackArgument_1408CAD90(stack, context);
    CallScript_141055F90(vm, 2, 0);
    const unsigned finalIndex = stack->top - 1;
    stack->top = finalIndex;
    stack->values[finalIndex].Clear();
}
} // namespace src_m10

// --- Merged from zqnt_scriptlists.cpp ---
namespace src_m11 {
using namespace ScriptNumeric;

namespace {
struct TextPair { const char* key; const char* value; };
struct NumericGroup { uint16 items[4]; };
template<class T>
struct InputVector {
    T* data;
    byte pad08[0x10];
    int count;
    byte pad1c[4];
};
struct ScriptStructureInput {
    InputVector<TextPair> text;
    InputVector<NumericGroup> groups;
    InputVector<uint16> indices;
};

extern "C" int g_StructType_142394F58;
extern "C" int g_IndicesField_142394F28;
extern "C" int g_GroupsField_142394EE8;
extern "C" int g_TextField_142394F08;
extern "C" void SQ_NewStruct_141063280(VM*, int);
extern "C" void SQ_SetField_1410633B0(VM*, int);
extern "C" void SQ_NewArray_141062040(VM*, int);
extern "C" void SQ_AppendArray_1410621F0(VM*, int);
extern "C" RefCounted* SQ_CreateArray_140B1D460(SharedState*, int);
extern "C" void SQ_NewTable_141061FB0(VM*);
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);
extern "C" void SQ_NewSlot_141064250(VM*, int);

static FORCEINLINE void PushElement(VM* vm, Value& value, uint16 input, uint64 zero) {
    std::memcpy(&value.object, &zero, sizeof(value.object));
    value.integer = input;
    const uint32 index = vm->top++;
    ReplaceSlot(vm->stack[index], value);
    SQ_AppendArray_1410621F0(vm, -2);
}
}

// @decomp va=0x1408cb280 symbol=PushStructuredScriptLists status=cleaned name=PushStructuredScriptLists subsys=client_entities
extern "C" void PushStructuredScriptLists(VM* vm, const ScriptStructureInput* input) {
    SQ_NewStruct_141063280(vm, g_StructType_142394F58);
    SQ_NewArray_141062040(vm, 0);
    Value value;
    int64 entry = 0;
    int i = 0;
    if (input->indices.count > _mm_cvtsi128_si32(_mm_cvtsi32_si128(int(entry)))) {
        static_cast<volatile Value&>(value).tag = 0x5000002;
        do {
            PushElement(vm, value, input->indices.data[i], _mm_cvtsi128_si64(_mm_cvtsi64_si128(entry)));
        } while (++i < input->indices.count);
    }
    SQ_SetField_1410633B0(vm, g_IndicesField_142394F28);

    SQ_NewArray_141062040(vm, 0);
    int64 groupIndex = entry;
    if (input->groups.count > 0) {
        Value array;
        static_cast<volatile Value&>(array).tag = 0x8000040;
        static_cast<volatile Value&>(value).tag = 0x5000002;
        do {
            const uint16* item = input->groups.data[static_cast<int>(groupIndex)].items;
            array.object = SQ_CreateArray_140B1D460(vm->shared, 0);
            RefCounted* object = array.object;
            ++object->refs;
            const uint32 index = vm->top++;
            Value& slot = vm->stack[index];
            ++object->refs;
            ReplaceSlot(slot, array);
            if (!(object->refs += -1))
                object->Release();
            for (uint64 n = 4; n > 0; --n)
                PushElement(vm, value, *item++, entry);
            SQ_AppendArray_1410621F0(vm, -2);
        } while (++groupIndex < input->groups.count);
    }
    SQ_SetField_1410633B0(vm, g_GroupsField_142394EE8);

    SQ_NewTable_141061FB0(vm);
    for (; entry < input->text.count; ++entry) {
        const int64 index = static_cast<int>(entry);
        SQ_PushString_141061A50(vm, input->text.data[index].key, -1);
        SQ_PushString_141061A50(vm, input->text.data[index].value, -1);
        SQ_NewSlot_141064250(vm, -3);
    }
    SQ_SetField_1410633B0(vm, g_TextField_142394F08);
}
} // namespace src_m11

// --- Merged from zqnt_scriptrecord.cpp ---
namespace src_m12 {
namespace
{
using namespace ScriptNumeric;

struct Record
{
    u8 field0, pad1, field2, field3, field4;
    int field8;
    int entries[4];
    byte reserved[0x264];
    int field280;
    int pad284;
    u8 field288;
};

extern "C"
{
    extern int g_Class_142394E68, g_Field0_142394DD8, g_Field2_142394DB8;
    extern int g_Field3_142394E88, g_Field4_142394EA8, g_Field8_142394EC8;
    extern int g_Entries_142394E38, g_Field280_142394DF8, g_Field288_142394E18;

    void CreateScriptObject_141063280(VM*, int);
    void SetField_1410633B0(VM*, int);
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);
}

static FORCEINLINE void PushInt(VM* vm, int integer)
{
    Value value;
    value.object = nullptr;
    value.integer = integer;
    value.tag = 0x5000002;
    PushValue(vm, value);
}
}

// @decomp va=0x1408cad90 symbol=WriteScriptRecord_1408CAD90 status=cleaned name=WriteScriptRecord subsys=client_entities
extern "C" DECOMP_NOINLINE void WriteScriptRecord_1408CAD90(VM* vm, const Record* record)
{
    CreateScriptObject_141063280(vm, g_Class_142394E68);
    PushInt(vm, static_cast<volatile const Record*>(record)->field0);
    SetField_1410633B0(vm, g_Field0_142394DD8);
    PushInt(vm, record->field2);
    SetField_1410633B0(vm, g_Field2_142394DB8);
    PushInt(vm, record->field3);
    SetField_1410633B0(vm, g_Field3_142394E88);
    PushInt(vm, record->field4);
    SetField_1410633B0(vm, g_Field4_142394EA8);
    PushInt(vm, record->field8);
    SetField_1410633B0(vm, g_Field8_142394EC8);

    SQ_NewArray_141062040(vm, 0);
    Value element;
    element.tag = 0x5000002;
    const int* entry = record->entries;
    for (size_t remaining = 4; remaining != 0; --remaining)
    {
        element.object = nullptr;
        element.integer = *entry;
        PushValue(vm, element);
        SQ_ArrayAppend_1410621F0(vm, -2);
        entry = reinterpret_cast<const int*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<u64>(entry + 1))));
    }
    SetField_1410633B0(vm, g_Entries_142394E38);

    PushInt(vm, record->field280);
    SetField_1410633B0(vm, g_Field280_142394DF8);
    const auto top = vm->top;
    Value flag;
    flag.object = nullptr;
    flag.tag = 0x1000008;
    flag.integer = record->field288 != 0;
    vm->top = top + 1;
    ReplaceSlot(vm->stack[top], flag);
    SetField_1410633B0(vm, g_Field288_142394E18);
}
} // namespace src_m12

// --- Merged from zqnt_weapon_appearance.cpp ---
namespace src_m13 {
// Client weapons: applies weapon appearance and studio model settings to an entity.

using ScriptNumeric::VM;

namespace {
struct WeaponInfo;
struct StudioModel {
    byte pad00[0xec];
    int bodygroupCount;
};
struct StudioHeader {
    byte pad00[8];
    StudioModel* model;
};
struct Renderable;
struct RenderMethods {
    void* pad00[0x58 / 8];
    void* (*GetModel)(Renderable*);
};
struct Renderable { RenderMethods* methods; };
struct Animating {
    byte pad00[0x10];
    Renderable renderable;
    byte pad18[0x10e0 - 0x18];
    StudioHeader* studio;
};
struct Entity;
struct EntityMethods {
    void* pad00[0x110 / 8];
    Animating* (*GetAnimating)(Entity*);
};
struct Entity { EntityMethods* methods; };
struct GameMode {
    byte pad00[0x3c];
    int mode;
};
struct ScriptGlobals {
    byte pad00[0x4250];
    VM* vm;
};
struct ScriptInterface {
    byte pad00[0x60];
    ScriptGlobals* globals;
};
struct ScriptContext {
    byte pad00[8];
    ScriptInterface* interface;
};
struct WeaponMods {
    byte pad00[0x1e8];
    uint16 finalIndex;
    byte pad1ea[0x1150 - 0x1ea];
};

extern "C" GameMode* g_GameMode_14171F448;
extern "C" void ScriptError_1408DDB70(const char*, ...);
extern "C" WeaponInfo* FindWeaponInfo_1408E3B70(const char*);
extern "C" ScriptContext* GetScriptContext_140C44B60(int);
extern "C" bool ParseWeaponModArray_1408E71A0(VM*, int, WeaponInfo*, uint32*);
extern "C" bool CalcWeaponMods_1408E6440(uint32, WeaponInfo*, WeaponMods*, bool, bool, int);
extern "C" void InitStudioHeader_1407CA870(Animating*);
extern "C" void SetBodygroup_1407CAC60(Animating*, int, int);
extern "C" void ApplyWeaponAppearance_1407E2D90(void*, Animating*, WeaponInfo*, WeaponMods*);
extern "C" void AppearanceChanged_14061A4D0(Animating*);
}

// @decomp va=0x1408b3b60 symbol=ApplyEntityWeaponAppearance status=cleaned name=ApplyEntityWeaponAppearance subsys=client_entities
extern "C" void ApplyEntityWeaponAppearance(Entity* entity, const char* classname, const void* modList) {
    Animating* animating = entity->methods->GetAnimating(entity);
    if (!animating) {
        ScriptError_1408DDB70("Entity does not support bodygroups.\n");
        return;
    }
    WeaponInfo* info = FindWeaponInfo_1408E3B70(classname);
    if (!info)
        ScriptError_1408DDB70("Unrecognized weapon classname '%s'.\n", classname);

    uint32 modMask = 0;
    uint32 selectedMods = 0;
    if (modList) {
        VM* vm = GetScriptContext_140C44B60(0)->interface->globals->vm;
        if (vm->args[3].type != 0x8000040) {
            ScriptError_1408DDB70("third parameter is not an array");
            return;
        }
        if (!ParseWeaponModArray_1408E71A0(vm, 4, info, &modMask)) {
            ScriptError_1408DDB70("Invalid mod list; see console");
            return;
        }
        selectedMods = modMask;
    }
    WeaponMods mods;
    mods.finalIndex = uint16(-1);
    const int mode = g_GameMode_14171F448->mode;
    if (!CalcWeaponMods_1408E6440(selectedMods, info, &mods, mode == 3, mode == 2, 0)) {
        ScriptError_1408DDB70("CalcWeaponMods() failed.");
        return;
    }

    if (!animating->studio && animating->renderable.methods->GetModel(&animating->renderable))
        InitStudioHeader_1407CA870(animating);
    const int count = animating->studio->model->bodygroupCount;
    for (int i = 0; i < count; ++i)
        SetBodygroup_1407CAC60(animating, i, 0);
    ApplyWeaponAppearance_1407E2D90(nullptr, animating, info, &mods);
    AppearanceChanged_14061A4D0(animating);
}
} // namespace src_m13

// --- Merged from zqsclient_datacenter_info.cpp ---
namespace src_m14 {
namespace
{
using namespace ScriptNumeric;

struct DatacenterInfo
{
    u8 index;
    char name[0x47];
    int field48;
    int pad4C;
    int field50;
    int pad54;
    int field58;
};

struct DatacenterStats
{
    int averageLatency;
    byte reserved[0xb0];
};

extern "C"
{
    extern DatacenterStats g_DatacenterStats_16068CD68[];
    extern int g_DatacenterClass_1422DCBC8;
    extern int g_DatacenterIndex_1422DCBE8, g_DatacenterName_1422DCB98;
    extern int g_DatacenterLatency_1422DE688, g_DatacenterLoss_1422DE808;
    extern int g_DatacenterField_1422DCB58, g_DatacenterField_1422DCC08, g_DatacenterField_1422DCB78;

    void CreateScriptObject_141063280(VM*, int);
    void SetField_1410633B0(VM*, int);
    void PushString_141061A50(VM*, const char*, int);
    float PacketLoss_1402461E0(int);
}

static FORCEINLINE void PushInt(VM* vm, int integer)
{
    Value value;
    value.object = nullptr;
    value.integer = integer;
    value.tag = 0x5000002;
    PushValue(vm, value);
}
}

// @decomp va=0x140787660 symbol=WriteDatacenterInfo_140787660 status=cleaned name=WriteDatacenterInfo subsys=client_entities
extern "C" DECOMP_NOINLINE void WriteDatacenterInfo_140787660(VM* vm, const DatacenterInfo* region)
{
    CreateScriptObject_141063280(vm, g_DatacenterClass_1422DCBC8);
    Value value;
    value.object = nullptr;
    value.integer = static_cast<volatile const DatacenterInfo*>(region)->index;
    value.tag = 0x5000002;
    PushValue(vm, value);
    SetField_1410633B0(vm, g_DatacenterIndex_1422DCBE8);
    PushString_141061A50(vm, region->name, -1);
    SetField_1410633B0(vm, g_DatacenterName_1422DCB98);
    PushInt(vm, g_DatacenterStats_16068CD68[region->index].averageLatency);
    SetField_1410633B0(vm, g_DatacenterLatency_1422DE688);
    const float loss = PacketLoss_1402461E0(region->index);
    const auto top = vm->top;
    Value lossPercent;
    lossPercent.object = nullptr;
    lossPercent.tag = 0x5000002;
    lossPercent.integer = _mm_cvtss_si32(_mm_set_ss(loss * 100.0f));
    vm->top = top + 1;
    ReplaceSlot(vm->stack[top], lossPercent);
    SetField_1410633B0(vm, g_DatacenterLoss_1422DE808);
    PushInt(vm, region->field48);
    SetField_1410633B0(vm, g_DatacenterField_1422DCB58);
    PushInt(vm, region->field50);
    SetField_1410633B0(vm, g_DatacenterField_1422DCC08);
    PushInt(vm, region->field58);
    SetField_1410633B0(vm, g_DatacenterField_1422DCB78);
}
} // namespace src_m14

// --- Merged from zqsclient_dispatch_entity_effect.cpp ---
namespace src_m15 {
namespace
{
struct Vec { float x,y,z; };
struct Matrix { float row[3][4]; };
struct Renderable
{
    struct Table
    {
        void* beforeModel[0x58/8];
        void* (*GetModel)(Renderable*);
        void* unused;
        int (*GetState)(Renderable*);
    }* table;
};
struct Entity
{
    struct Table
    {
        void* beforeOrigin[8];
        const Vec* (*Origin)(Entity*);
        const Vec* (*Angles)(Entity*);
        void* beforeAdjust[(0x170-0x50)/8];
        void (*Adjust)(Entity*,Vec*,Vec*);
    }* table;
    byte pad0[8];
    Renderable render;
    byte pad1[0x38-0x18];
    int modelFlags;
    byte pad2[0xe48-0x3c];
    unsigned color;
    u16 renderMode;
};
struct Request
{
    Renderable* render;
    u16 material;
    byte modelType;
    byte pad0[5];
    Matrix matrix;
    const Vec* source;
    int index,flags;
    unsigned color;
    u16 renderMode;
    u16 pad1;
    int state,attachment,unused;
    float weight,rate;
    int handle;
};
struct Entry
{
    int group;
    unsigned unused;
    Entity* entity;
    u16 previous,next;
    unsigned pad;
};
struct Lookup
{
    struct Table
    {
        void* beforeType[0xa8/8];
        int (*Type)(Lookup*,void*);
        void* beforeMaterial[(0x120-0xb0)/8];
        int (*Material)(Lookup*,void*);
    }* table;
};
struct Receiver
{
    struct Table { void* unknown; void (*Dispatch)(Receiver*,void*,Request*); }* table;
};
extern "C"
{
    extern Lookup* g_Lookup_14D413E20;
    extern Receiver g_Receiver_1422E3918;
    extern u16 g_First_1422CDE28;
    extern Entry* g_Entries_1422CDE10;
    void AngleMatrix_14042CFC0(const Vec*,Matrix*);
}
}

// @decomp va=0x1406d50c0 symbol=DispatchEntityEffect_1406D50C0 status=cleaned name=DispatchEntityEffect subsys=client_entities
extern "C" void DispatchEntityEffect_1406D50C0(void* context,Entity* entity,int index)
{
    const auto* origin = entity->table->Origin(entity);
    Vec position{origin->x,origin->y,origin->z};
    const auto* rotation = entity->table->Angles(entity);
    Vec angles{rotation->x,rotation->y,rotation->z};
    entity->table->Adjust(entity,&position,&angles);
    Request req;
    req.flags = entity->modelFlags;
    req.source = nullptr;
    req.weight = 1.0f;
    req.rate = 1.0f;
    req.index = index;
    req.render = &entity->render;
    req.handle = -1;
    auto* model = entity->render.table->GetModel(&entity->render);
    req.material = g_Lookup_14D413E20->table->Material(g_Lookup_14D413E20,model);
    req.modelType = g_Lookup_14D413E20->table->Type(g_Lookup_14D413E20,model);
    req.color = entity->color;
    req.renderMode = entity->renderMode;
    req.state = entity->render.table->GetState(&entity->render);
    req.attachment = -1;
    req.unused = 0;
    AngleMatrix_14042CFC0(&angles,&req.matrix);
    req.matrix.row[0][3] = position.x;
    req.matrix.row[1][3] = position.y;
    req.matrix.row[2][3] = position.z;
    int group = 0;
    Entity* source = nullptr;
    for (u16 slot = g_First_1422CDE28;slot != 0xffff;slot = g_Entries_1422CDE10[slot].next)
    {
        const auto& entry = g_Entries_1422CDE10[slot];
        if (entry.group != group)
        {
            group = entry.group;
            source = entry.entity;
        }
        if (entry.entity == entity)
        {
            if (source)
            {
                auto* sourceOrigin = source->table->Origin(source);
                if (sourceOrigin)
                    req.source = sourceOrigin;
            }
            break;
        }
    }
    g_Receiver_1422E3918.table->Dispatch(&g_Receiver_1422E3918,context,&req);
}
} // namespace src_m15

// --- Merged from zqsclient_get_vector_array.cpp ---
namespace src_m16 {
using namespace ScriptNumeric;

namespace
{
struct Vec { float x,y,z; };
struct VectorList
{
    Vec* data;
    byte pad[0x10];
    int count;
};
extern "C"
{
    extern Value g_Null_142348B20;
    int Next_141065D70(VM*);
    const Vec* GetVector_141063A40(VM*, int);
    void AddToTail_140223740(VectorList*,int);
    void Warning_1408DDB70(const char*);
}
static FORCEINLINE void PushCounted(VM* vm,Value* stack,u32 index,const Value& value)
{
    auto& slot = stack[index];
    vm->top = index + 1;
    if (value.type & 0x08000000u)
        ++value.object->refs;
    ReplaceSlot(slot,value);
}
static FORCEINLINE void Pop(VM* vm)
{
    const u32 index = vm->top - 1;
    vm->top = index;
    auto& slot = vm->stack[index];
    const auto type = slot.type;
    slot.tag = 0x01000001;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(type & 0x08000000u)))
    {
        auto* old = slot.object;
        slot.object = nullptr;
        if (--old->refs == 0)
            old->Release();
    }
    else
        slot.object = nullptr;
}
}

// @decomp va=0x1408b6a20 symbol=GetVectorArray_1408B6A20 status=cleaned name=GetVectorArray subsys=client_entities
extern "C" void GetVectorArray_1408B6A20(VM* vm,int index,VectorList* out)
{
    out->count = 0;
    const auto top = vm->top;
    auto* stack = vm->stack;
    const Value* value;
    if (index >= 0)
    {
        const auto* args = vm->args-1;
        value = &args[index];
    }
    else
        value = &stack[top+index];
    PushCounted(vm,stack,top,*value);
    const u32 next = _mm_cvtsi128_si32(_mm_cvtsi32_si128(vm->top));
    auto& nextSlot = vm->stack[next];
    ++vm->top;
    if (g_Null_142348B20.type & 0x08000000u)
        ++g_Null_142348B20.object->refs;
    ReplaceSlot(nextSlot,g_Null_142348B20);
    const s64 popCount = 2;
    while (Next_141065D70(vm) >= 0)
    {
        const auto* vector = GetVector_141063A40(vm,-1);
        if (!vector)
        {
            Warning_1408DDB70("GetVectorArray: Invalid vector");
            return;
        }
        const auto tail = out->count;
        AddToTail_140223740(out,1);
        out->data[tail] = *vector;
        for (s64 i=popCount; i; --i)
            Pop(vm);
    }
    for (s64 i=popCount; i; --i)
        Pop(vm);
}
} // namespace src_m16

// --- Merged from zqsclient_input_binding.cpp ---
namespace src_m17 {
namespace
{
using namespace ScriptNumeric;

struct InputArrays
{
    bool* initialized;
    VM* vm;
    const Value* table;
};

struct InputBinding
{
    int index;
    byte reserved[0x15];
    bool alternate;
};

extern "C"
{
    extern Value g_NullValue_142348B20;
    void SQ_NewArray_141062040(VM*, int);
    void SQ_ArrayAppend_1410621F0(VM*, int);
}

static FORCEINLINE void AddReference(const Value& value)
{
    if (value.type & 0x08000000)
        ++value.object->refs;
}

static FORCEINLINE void PushCopy(VM* vm, const Value& value)
{
    const u32 index = vm->top;
    vm->top = index + 1;
    auto& dest = vm->stack[index];
    AddReference(value);
    ReplaceSlot(dest, value);
}
}

// @decomp va=0x14071f040 symbol=AppendInputBinding_14071F040 status=cleaned name=AppendInputBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void AppendInputBinding_14071F040(InputArrays* arrays, InputBinding* binding, bool alternate)
{
    if (!*arrays->initialized)
    {
        *arrays->initialized = true;
        auto* vm = arrays->vm;
        const Value table = *arrays->table;
        AddReference(table);
        PushCopy(vm, table);
        if (table.type & 0x08000000)
        {
            auto* object = table.object;
            _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
            if (!object->refs)
                object->Release();
        }
        PushCopy(arrays->vm, g_NullValue_142348B20);
        SQ_NewArray_141062040(arrays->vm, 0);
        SQ_NewArray_141062040(arrays->vm, 0);
    }
    binding->alternate = alternate;
    VM* vm = arrays->vm;
    Value index;
    _addcarry_u64(0, 0, 0, reinterpret_cast<u64*>(&index.object));
    const int value = binding->index;
    index.integer = value;
    index.tag = 0x5000002;
    PushValue(vm, index);
    u32 arrayIndex;
    _addcarry_u32(0, int(alternate) ^ 1, -3u, &arrayIndex);
    SQ_ArrayAppend_1410621F0(arrays->vm, static_cast<int>(arrayIndex));
}
} // namespace src_m17

// --- Merged from zqsclient_rope_attachment.cpp ---
namespace src_m18 {
namespace
{
struct Vec { unsigned x,y,z; };
struct Attachments
{
    struct Table
    {
        void* beforeFind[0xd0/8];
        int (*Find)(Attachments*,const char*);
        bool (*Read)(Attachments*,int,Vec*,Vec*);
    }* table;
};
struct Entity
{
    struct Table
    {
        void* beforeAngles[0x48/8];
        const Vec* (*Angles)(Entity*);
        void* beforeOrigin[(0x270-0x50)/8];
        const Vec* (*Origin)(Entity*,Vec*);
        void* beforePosition[(0x298-0x278)/8];
        bool (*AttachmentPosition)(Entity*,int,Vec*);
        void* beforePlayer[(0x4b8-0x2a0)/8];
        bool (*IsPlayer)(Entity*);
        void* beforeParent[(0x550-0x4c0)/8];
        Entity* (*GetParent)(Entity*);
    }* table;
    byte pad0[8];
    Attachments attachments;
    byte pad1[0x16f4-0x18];
    unsigned weapon;
    byte pad2[0x2848-0x16f8];
    unsigned viewModel;
    byte pad3[0x3a92-0x284c];
    bool useViewModel;
};
struct Entry { Entity* entity; unsigned serial; byte pad[20]; };
struct Rope { byte pad[0xb50]; unsigned flags; };
extern "C"
{
    extern Entry g_Entities_141F33F58[];
    bool Skip_140674A50(Entity*);
    int GetMode_14066D190(Entity*);
    Entity* GetModeEntity_14066CF20(Entity*);
}
static FORCEINLINE Entity* Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    const auto& entry = g_Entities_141F33F58[u16(handle)];
    return entry.serial == handle >> 16 ? entry.entity : nullptr;
}
}

// @decomp va=0x1406c5530 symbol=CalculateEndPointAttachment_1406C5530 status=cleaned name=C_RopeKeyframe::CalculateEndPointAttachment subsys=client_entities
extern "C" bool CalculateEndPointAttachment_1406C5530(Rope* rope,Entity* entity,int index,Vec* out,Vec* angles)
{
    if (entity == nullptr)
        return false;
    if (rope->flags & 0x80)
    {
        auto* parent = entity->table->GetParent(entity);
        if (parent)
        {
            unsigned handle;
            if (!Skip_140674A50(parent) && parent->table->IsPlayer(parent) && parent->useViewModel)
            {
                if (GetMode_14066D190(parent) == 5)
                {
                    if (auto* modeEntity = GetModeEntity_14066CF20(parent))
                        modeEntity->table->GetParent(modeEntity);
                }
                handle = parent->viewModel;
            }
            else
                handle = parent->weapon;
            auto* target = Resolve(handle);
            _ReadWriteBarrier();
            if (!target)
                return false;
            auto* attachments = &target->attachments;
            int attachment = attachments->table->Find(attachments,"buff_attach");
            if (attachment <= 0)
                attachment = attachments->table->Find(attachments,"ATTACH_TOP_ROPE");
            if (angles)
                return attachments->table->Read(attachments,attachment,out,angles);
            return target->table->AttachmentPosition(target,attachment,out);
        }
    }
    if (index > 0)
    {
        bool success;
        if (angles)
            success = entity->attachments.table->Read(&entity->attachments,index,out,angles);
        else
            success = entity->table->AttachmentPosition(entity,index,out);
        if (success)
            return true;
    }
    Vec origin;
    const auto* position = entity->table->Origin(entity,&origin);
    out->x = position->x;
    out->y = position->y;
    out->z = position->z;
    if (angles)
    {
        const auto* rotation = entity->table->Angles(entity);
        angles->x = rotation->x;
        angles->y = rotation->y;
        angles->z = rotation->z;
    }
    return true;
}
} // namespace src_m18

// --- Merged from zqsclient_telemetry_header.cpp ---
namespace src_m19 {
// Construct the PIN telemetry header once per session.

namespace ClientTelemetryHeader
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

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

using namespace ScriptBinding;
struct Buffer
{
    char* memory;
    s64 capacity;
    s64 growth;
    s64 size;
    Buffer()
    {
        memory = nullptr;
        capacity = 0;
        growth = 0;
        size = 0;
    }
    ~Buffer()
    {
        size = 0;
        if (growth >= 0 && memory)
            GetMemAlloc()->Free(memory);
    }
};
struct Setting { byte pad[0x6c]; int enabled; };
extern "C" int created_1685A0090;
extern "C" Setting* option_14232C428;
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void Serialize_1408F0900(VM*, Buffer*, int);
extern "C" void Log_1408F0EC0(VM*, Buffer*, int);
extern "C" void Grow_1401C8320(Buffer*, s64);
extern "C" void SetHeader_1402730D0(int, int, int, const char*);

// The binding expects numeric VM arguments.
static FORCEINLINE int ReadInt(const Value& arg, u32 type)
{
    int result;
    if (type & 0x04000000)
        result = type == 0x05000004 ? int(arg.number) : arg.integer;
    return result;
}
}
using namespace ClientTelemetryHeader;

// @decomp va=0x1408d5450 symbol=CreateHeader_1408D5450 status=cleaned name=Telemetry_CreatePINHeader subsys=client_entities
extern "C" DECOMP_NOINLINE int CreateHeader_1408D5450(VM* vm)
{
    if (created_1685A0090)
    {
        Error_1408DDB70("Already created PIN telemetry header");
        return 0;
    }
    const auto* args = vm->args;
    const auto firstType = args[1].type;
    created_1685A0090 = 1;
    int first = ReadInt(args[1], firstType);
    int second = ReadInt(args[2], args[2].type);
    Buffer data;
    Serialize_1408F0900(vm, &data, 0);
    if (option_14232C428->enabled)
    {
        Buffer info;
        Log_1408F0EC0(vm, &info, 0);
    }
    if (!data.size)
    {
        data.size = 1;
        if (data.capacity < 1)
        {
            Grow_1401C8320(&data, 1 - data.capacity);
            if (data.capacity < 1)
                data.size = data.capacity;
        }
        data.memory[0] = 0;
    }
    SetHeader_1402730D0(0, first, second, data.memory);
    return 0;
}
} // namespace src_m19

// --- Merged from zqsl_damage.cpp ---
namespace src_m20 {
namespace
{
struct Buffer
{
    byte* data;
    ptrdiff_t capacity, grow, get, put;
    byte error, flags;
    int tabs;
    ptrdiff_t maxPut, offset;
    bool (*getOverflow)(Buffer*, ptrdiff_t);
    bool (*putOverflow)(Buffer*, ptrdiff_t);

    unsigned swap : 1;
    unsigned bigEndian : 1;
};
struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_pMemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();

static FORCEINLINE Allocator* Memory()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

extern "C" bool GetOverflow_1401F9930(Buffer*, ptrdiff_t);
extern "C" bool PutOverflow_14047F000(Buffer*, ptrdiff_t);


struct FileSystem
{
    struct Methods
    {
        void* reserved[14];
        bool (*Read)(FileSystem*, const char*, const char*, Buffer*, s64, s64, void*);
    }* table;
};

struct Engine
{
    struct Methods
    {
        void* pad[14];
        const char* (*Parse)(Engine*, const char*, char*, int);
    }* methods;
};
extern "C" FileSystem* g_FS_14D4ECC48;
extern "C" Engine* g_Engine_14D415040;
extern "C" int g_FlagCount_16859D65C;
extern "C" const char* g_DamageFlags_1685A00A0[];
extern "C" const char* g_CodeNames_141722BE0[];
extern "C" unsigned g_CodeFlags_14D4E6F60[];
extern "C" byte g_StringPool_1647CCF48[];
extern "C" const char* Intern_14047BDA0(void*, const char*);
extern "C" void Error_140464C60(const char*, ...);

static FORCEINLINE const unsigned char* Cursor(const unsigned char* p)
{
    return reinterpret_cast<const unsigned char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((s64)p)));
}

static FORCEINLINE int FoldLower(int character) {
    return static_cast<unsigned int>(character - 'A') <= ('Z' - 'A') ? character + ('a' - 'A') : character;
}

static FORCEINLINE int CompareType(const unsigned char* rhs, const unsigned char* lhs) {
    for (;;) {
        int left = lhs[0], right = rhs[0];
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
        left = lhs[1];
        right = rhs[1];
        lhs = Cursor(lhs + 2);
        rhs = Cursor(rhs + 2);
        if (left == right) {
            if (left == 0)
                return 0;
        } else {
            lhs = Cursor(lhs);
            if (!right)
                return left - right;
            left = FoldLower(left);
            right = FoldLower(right);
            if (left != right)
                return left - right;
        }
    }
}

static FORCEINLINE int Upper(int c)
{
    return (unsigned)(c - 'a') <= 25 ? c - 32 : c;
}

static FORCEINLINE bool HasCodePrefix(const char* text)
{
    size_t count = 7;
    size_t index = 0;
    do
    {
        int a = text[index], b = "CODE_DF"[index];
        count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(count - 1));
        ++index;
        if (a != b)
        {
            count = _mm_cvtsi128_si64(_mm_cvtsi64_si128(count));
            a = Upper(a);
            b = Upper(b);
            if (a != b)
                return false;
        }
        if (!a)
            break;
    } while (count);
    return true;
}

static FORCEINLINE const char* Parse(const char* input, char* token)
{
    return g_Engine_14D415040->methods->Parse(g_Engine_14D415040, input, token, 128);
}
}

// @decomp va=0x1408df7b0 symbol=LoadDamageFlags_1408DF7B0 status=cleaned name=LoadDamageFlags subsys=client_entities
extern "C" DECOMP_NOINLINE bool LoadDamageFlags_1408DF7B0()
{
    const char* filename = "scripts/damage/damageFlags.txt";
    g_FlagCount_16859D65C = 0;
    alignas(16) Buffer buffer;
    buffer.data = nullptr;
    buffer.capacity = 0;
    buffer.grow = 0;
    buffer.flags = 0;
    buffer.get = 0;
    buffer.put = 0;
    buffer.error = 0;
    buffer.tabs = 0;
    buffer.offset = 0;
    buffer.maxPut = 0;
    buffer.getOverflow = GetOverflow_1401F9930;
    buffer.putOverflow = PutOverflow_14047F000;
    buffer.swap = buffer.bigEndian = 0;

    FileSystem* fs = g_FS_14D4ECC48 + 1;
    if (!fs->table->Read(fs, filename, "game", &buffer, 0, 0, nullptr))
        Error_140464C60("Couldn't read '%s'!\n", filename);

    char token[128];
    const char* next = Parse((const char*)buffer.data, token);
    while (next)
    {
        if (g_FlagCount_16859D65C == 32)
            Error_140464C60("Exceeded max %d flags in '%s'.", 32, filename);
        const char* flag = *token ? Intern_14047BDA0(g_StringPool_1647CCF48, token) : nullptr;
        g_DamageFlags_1685A00A0[g_FlagCount_16859D65C] = flag;
        next = Parse(next, token);
        if (HasCodePrefix(token))
        {
            int i;
            for (i = 0; i < 4; ++i)
            {
                if (!CompareType((const byte*)token, (const byte*)g_CodeNames_141722BE0[i]))
                {
                    g_CodeFlags_14D4E6F60[i] = 1u << g_FlagCount_16859D65C;
                    goto found;
                }
            }
            Error_140464C60("Invalid code flag '%s'", token);
        found:
            next = Parse(next, token);
        }
        ++g_FlagCount_16859D65C;
    }
    bool loaded = g_FlagCount_16859D65C > 0;
    if (buffer.grow >= 0 && buffer.data)
        Memory()->Free(buffer.data);
    return loaded;
}
} // namespace src_m20

// --- Merged from zqsl_depth.cpp ---
namespace src_m21 {
namespace
{
struct Matrix
{
    float rows[4][4];
};

struct View
{
    unsigned flags;
    byte pad[0x66480 - 4];
    Matrix matrices[5];
};

struct Setting
{
    byte pad[0x68];
    float bias;
};

extern "C" Setting* g_DepthBias_141F25D58;
}

// @decomp va=0x1405d9240 symbol=BuildDepthMatrices_1405D9240 status=cleaned name=BuildDepthMatrices subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildDepthMatrices_1405D9240(View* view)
{
    Matrix matrix;
    float bias = g_DepthBias_141F25D58->bias;
    for (int i = 0; i < 5; ++i)
    {
        if (view->flags & (1u << i))
        {
            matrix.rows[0][0] = 0.5f;
            matrix.rows[0][1] = 0;
            matrix.rows[0][2] = 0;
            matrix.rows[0][3] = 0.5f;
            matrix.rows[1][0] = 0;
            matrix.rows[1][1] = -0.5f;
            matrix.rows[1][2] = 0;
            matrix.rows[1][3] = 0.5f;
            matrix.rows[2][0] = 0;
            matrix.rows[2][1] = 0;
            matrix.rows[2][2] = 1;
            matrix.rows[2][3] = bias;
            matrix.rows[3][0] = 0;
            matrix.rows[3][1] = 0;
            matrix.rows[3][2] = 0;
            matrix.rows[3][3] = 1;

            _mm_storeu_ps(view->matrices[i].rows[0], _mm_loadu_ps(matrix.rows[0]));
            _mm_storeu_ps(view->matrices[i].rows[1], _mm_loadu_ps(matrix.rows[1]));
            _mm_storeu_ps(view->matrices[i].rows[2], _mm_loadu_ps(matrix.rows[2]));
            _mm_storeu_ps(view->matrices[i].rows[3], _mm_loadu_ps(matrix.rows[3]));
        }
    }
}
} // namespace src_m21

// --- Merged from zqsl_dialog_position_children.cpp ---
namespace src_m22 {
namespace {
struct Panel;
struct PanelSurface;
struct PanelMethods { void* (*GetVPanel)(Panel*); };
struct SurfaceMethods {
    void* pad00[3];
    void (*GetPosition)(PanelSurface*, void*, int*, int*);
    void* pad20[(0x60 - 0x20) / 8];
    void (*GetSize)(PanelSurface*, void*, int*, int*);
    void* pad68[(0x108 - 0x68) / 8];
    int (*GetChildCount)(PanelSurface*, void*);
    void* (*GetChild)(PanelSurface*, void*, int);
    void* pad118[(0x270 - 0x118) / 8];
    Panel* (*ResolvePanel)(PanelSurface*, void*, const char*);
};
struct Panel {
    PanelMethods* methods;
    byte pad008[0x458 - 8];
    int style;
    byte pad45c[0x660 - 0x45c];
    int titleStyle;
    int mode;
    byte pad668[0x67c - 0x668];
    int titleHeight;
    byte pad680[0x6c8 - 0x680];
    bool childrenPositioned;
};
struct PanelSurface { SurfaceMethods* methods; };

extern "C" PanelSurface* g_PanelSurface_14D40B358;
extern "C" const char g_ClientModule_167F4FAF0[];
extern "C" void BaseFrame_Layout_1404A5900(Panel*);
extern "C" void Panel_SetBounds_1404C3930(Panel*, int, int, int, int);

static FORCEINLINE int ChildCount(Panel* parent) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    if (surface) {
        SurfaceMethods* methods = surface->methods;
        return methods->GetChildCount(surface, parent->methods->GetVPanel(parent));
    }
    return 0;
}

static FORCEINLINE void GetPosition(Panel* panel, int* x, int* y) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    SurfaceMethods* methods = surface->methods;
    methods->GetPosition(surface, panel->methods->GetVPanel(panel), x, y);
}

static FORCEINLINE void GetSize(Panel* panel, int* width, int* height) {
    PanelSurface* surface = g_PanelSurface_14D40B358;
    SurfaceMethods* methods = surface->methods;
    methods->GetSize(surface, panel->methods->GetVPanel(panel), width, height);
}
}

// @decomp va=0x140928e40 symbol=Dialog_PositionChildren status=cleaned name=shared_vfunc_928e40 subsys=client_entities
extern "C" void Dialog_PositionChildren(Panel* parent) {
    BaseFrame_Layout_1404A5900(parent);
    if (parent->style && parent->mode && !parent->childrenPositioned) {
        for (int index = 0; index < ChildCount(parent); ++index) {
            PanelSurface* surface = g_PanelSurface_14D40B358;
            SurfaceMethods* methods = surface->methods;
            void* handle = methods->GetChild(surface, parent->methods->GetVPanel(parent), index);
            Panel* child = methods->ResolvePanel(surface, handle, g_ClientModule_167F4FAF0);
            int x, y;
            GetPosition(child, &x, &y);
            int width, height;
            child = reinterpret_cast<Panel*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128((u64)child)));
            GetSize(child, &width, &height);
            if (parent->style != 3 && parent->titleStyle) {
                y += parent->titleHeight;
            }
            if (!width) {
                int parentWidth, parentHeight;
                GetSize(parent, &parentWidth, &parentHeight);
                width = parentWidth;
            }
            Panel_SetBounds_1404C3930(child, x, y, width, height);
        }
        parent->childrenPositioned = true;
    }
}
} // namespace src_m22

// --- Merged from zqsl_glyph.cpp ---
namespace src_m23 {
namespace
{
static FORCEINLINE void SetGlyph(char* output, const char* glyph)
{
    strncpy(output, glyph, 32);
    output[31] = 0;
}
}

// @decomp va=0x1409a2fb0 symbol=ButtonGlyph_1409A2FB0 status=cleaned name=MixedFontMessage::ButtonGlyph subsys=hud_and_rui
extern "C" DECOMP_NOINLINE bool ButtonGlyph_1409A2FB0(char* output, void*, const char* button)
{
    bool found = true;
    if (!strcmp(button, "X_BUTTON"))
        SetGlyph(output, "X");
    else if (!strcmp(button, "Y_BUTTON"))
        SetGlyph(output, "Y");
    else if (!strcmp(button, "A_BUTTON"))
        SetGlyph(output, "A");
    else if (!strcmp(button, "B_BUTTON"))
        SetGlyph(output, "B");
    else if (!strcmp(button, "L_SHOULDER"))
        SetGlyph(output, "2");
    else if (!strcmp(button, "R_SHOULDER"))
        SetGlyph(output, "3");
    else if (!strcmp(button, "BACK"))
        SetGlyph(output, "4");
    else if (!strcmp(button, "START"))
        SetGlyph(output, "5");
    else if (!strcmp(button, "STICK1"))
        SetGlyph(output, "6");
    else if (!strcmp(button, "STICK2"))
        SetGlyph(output, "7");
    else if (!strcmp(button, "L_TRIGGER"))
        SetGlyph(output, "0");
    else if (!strcmp(button, "R_TRIGGER"))
        SetGlyph(output, "1");
    else if (!strcmp(button, "UP"))
        SetGlyph(output, "U");
    else if (!strcmp(button, "DOWN"))
        SetGlyph(output, "D");
    else if (!strcmp(button, "LEFT"))
        SetGlyph(output, "L");
    else if (!strcmp(button, "RIGHT"))
        SetGlyph(output, "R");
    else if (!strcmp(button, "CREDITSIGN"))
        SetGlyph(output, "c");
    else
    {
        SetGlyph(output, "");
        found = false;
    }
    output[31] = 0;
    return found;
}
} // namespace src_m23
