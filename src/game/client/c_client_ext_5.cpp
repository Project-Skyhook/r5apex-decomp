// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstring>
#include <string.h>

// --- Merged from ce3_hud_chat_layout.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CBaseHudChatInputLine::vfunc_139 (LayoutHudChatInput).
// ---------------------------------------------------------------------------

namespace
{
struct Panel;

struct ChatInputLine
{
    struct Methods
    {
        void* (*GetHandle)(ChatInputLine*);
    }* methods;
    byte reserved[0x280 - 8];
    Panel* input;
    Panel* prompt;
};

struct Panel
{
    struct Methods
    {
        void* reserved[241];
        void (*GetContentSize)(Panel*, int*, int*);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* reserved[12];
        void (*GetSize)(PanelManager*, void*, int*, int*);
    }* methods;
};

extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" void Sub_1404C91E0(void*);
extern "C" void SetBounds_1404C3930(Panel*, int x, int y, int width, int height);
}

// @decomp va=0x1406f25c0 symbol=LayoutHudChatInput status=cleaned name=CBaseHudChatInputLine::vfunc_139 subsys=client_entities
extern "C" DECOMP_NOINLINE void LayoutHudChatInput(ChatInputLine* line)
{
    Sub_1404C91E0(line);
    auto* manager = g_PanelManager_14D40B358;
    auto* managerMethods = manager->methods;
    const auto handle = line->methods->GetHandle(line);

    int width;
    int height;
    int inputWidth;
    int inputHeight;
    managerMethods->GetSize(manager, handle, &width, &height);
    line->input->methods->GetContentSize(line->input, &inputWidth, &inputHeight);
    SetBounds_1404C3930(line->input, 0, 0, inputWidth, height);

    const int promptX = inputWidth + 2;
    SetBounds_1404C3930(line->prompt, promptX, 0, width - promptX, height);
}
} // namespace src_u0

// --- Merged from ce3_hud_icon_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DrawIcon.
// ---------------------------------------------------------------------------

namespace
{
struct Icon
{
    byte name[128];
    bool useFont;
    byte reserved;
    char glyph;
    unsigned font;
    int texture;
    float u0, v0, u1, v1;
};
struct Surface
{
    struct Methods
    {
        void* unused0[13];
        void (*SetColor)(Surface*, unsigned);
        void* unused1[8];
        void (*SetFont)(Surface*, unsigned);
        void* unused2;
        void (*SetTextColor)(Surface*, unsigned);
        void* unused3;
        void (*SetTextPos)(Surface*, int, int);
        void* unused4[8];
        void (*DrawChar)(Surface*, int);
        void* unused5[7];
        void (*SetTexture)(Surface*, int);
        void* unused6[84];
        void (*DrawSubRect)(Surface*, int, int, int, int, float, float, float, float);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1406f1580 symbol=DrawIcon_1406F1580 status=cleaned name=DrawIcon subsys=client_entities
extern "C" DECOMP_NOINLINE void DrawIcon_1406F1580(const Icon* icon, int x, int y, int w, int h, const unsigned& color)
{
    if (icon->useFont)
    {
        g_Surface_14D40B3B0->methods->SetFont(g_Surface_14D40B3B0, icon->font);
        g_Surface_14D40B3B0->methods->SetTextColor(g_Surface_14D40B3B0, color);
        g_Surface_14D40B3B0->methods->SetTextPos(g_Surface_14D40B3B0, x, y);
        g_Surface_14D40B3B0->methods->DrawChar(g_Surface_14D40B3B0, icon->glyph);
    }
    else if (icon->texture != -1)
    {
        g_Surface_14D40B3B0->methods->SetTexture(g_Surface_14D40B3B0, icon->texture);
        g_Surface_14D40B3B0->methods->SetColor(g_Surface_14D40B3B0, color);
        g_Surface_14D40B3B0->methods->DrawSubRect(g_Surface_14D40B3B0, x, y, x + w, y + h,
            icon->u0, icon->v0, icon->u1, icon->v1);
    }
}
} // namespace src_u1

// --- Merged from ce3_input_shutdown.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CInput::Shutdown_All, CInput::CAM_IsThirdPerson, CInput::ClearStates.
// ---------------------------------------------------------------------------

namespace
{
struct Key
{
    byte reserved[0x28];
    Key* next;
};

struct Input
{
    void* methods;
    byte mouseInitialized;
    byte mouseActive;
    byte reserved0[6];
    Key* keys;
    void* mouseState;
    byte reserved1[0xf8 - 0x20];
    void* commandBuffer;
    byte reserved2[0xe48 - 0x100];
    void* mouseDevice;
    void* cursorCapture;
};

struct ClientService
{
    struct Methods
    {
        void* reserved[33];
        void* (*GetContext)(ClientService*, int);
        void* reserved1[7];
        void (*ResetCursorState)(ClientService*);
    }* methods;
};

struct InputSystem
{
    struct Methods
    {
        void* reserved0[8];
        void* (*CaptureCursor)(InputSystem*);
        void* reserved1[3];
        void (*SetContext)(InputSystem*, void*, void*);
        void* reserved2;
        void (*SetCursorPosition)(InputSystem*, void*, int, int);
    }* methods;
};

struct IMemAlloc
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(IMemAlloc*, void*);
    }* methods;
};

struct Engine
{
    struct Methods
    {
        void* reserved0[16];
        void (*GetScreenSize)(Engine*, int*, int*);
        int (*GetScreenYOffset)(Engine*);
        void* reserved1[289];
        bool (*CanCenterCursor)(Engine*);
    }* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" InputSystem* g_InputSystem_14D40B350;
extern "C" ClientService* g_ClientService_14D40B380;
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x140706020 symbol=ShutdownClientInput status=cleaned name=CInput::Shutdown_All subsys=client_entities
extern "C" DECOMP_NOINLINE void ShutdownClientInput(Input* input)
{
    u64 zero;
    _addcarry_u64(0, 0, 0, &zero);
    const byte inactive = static_cast<byte>(zero);
    if (input->mouseActive != inactive && input->mouseInitialized != inactive)
    {
        auto* system = g_InputSystem_14D40B350;
        input->mouseActive = inactive;
        auto* methods = system->methods;
        auto* context = g_ClientService_14D40B380->methods->GetContext(g_ClientService_14D40B380, zero + 1);
        methods->SetContext(g_InputSystem_14D40B350, input->mouseDevice, context);
        input->mouseState = reinterpret_cast<void*>(static_cast<uintptr_t>(zero));
    }

    for (Key* key = input->keys; key;)
    {
        Key* next = key->next;
        SizedDelete_14117FCF0(key, sizeof(Key));
        key = next;
    }
    auto* allocator = g_pMemAlloc_14D40B538;
    input->keys = reinterpret_cast<Key*>(static_cast<uintptr_t>(zero));
    _ReadWriteBarrier();
    void* commands = input->commandBuffer;
    if (!allocator)
        g_pMemAlloc_14D40B538 = allocator = CreateMemAlloc_140462930();
    allocator->methods->Free(allocator, commands);
    input->commandBuffer = reinterpret_cast<void*>(static_cast<uintptr_t>(zero));
}



// @decomp va=0x1407064c0 symbol=CenterClientCursor status=cleaned name=CInput::CAM_IsThirdPerson subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterClientCursor(Input* input)
{
    if (!g_Engine_14D415040->methods->CanCenterCursor(g_Engine_14D415040))
        return;

    int width, height;
    g_Engine_14D415040->methods->GetScreenSize(g_Engine_14D415040, &width, &height);
    const int x = width >> 1;
    const int y = height >> 1;
    const int offset = g_Engine_14D415040->methods->GetScreenYOffset(g_Engine_14D415040);
    unsigned cursorY;
    _addcarry_u32(0, offset, y, &cursorY);
    g_InputSystem_14D40B350->methods->SetCursorPosition(g_InputSystem_14D40B350, input->mouseDevice, x, static_cast<int>(cursorY));
    g_ClientService_14D40B380->methods->ResetCursorState(g_ClientService_14D40B380);
}


// @decomp va=0x140706430 symbol=RestoreClientMouse status=cleaned name=CInput::ClearStates subsys=client_entities
extern "C" DECOMP_NOINLINE void RestoreClientMouse(Input* input, bool keepCapture)
{
    if (input->mouseActive && input->mouseInitialized)
    {
        auto* system = g_InputSystem_14D40B350;
        input->mouseActive = 0;
        auto* methods = system->methods;
        auto* context = g_ClientService_14D40B380->methods->GetContext(g_ClientService_14D40B380, 1);
        methods->SetContext(g_InputSystem_14D40B350, input->mouseDevice, context);

        if (!keepCapture)
            input->cursorCapture = g_InputSystem_14D40B350->methods->CaptureCursor(g_InputSystem_14D40B350);
        u64 zero;
        _addcarry_u64(0, 0, 0, &zero);
        input->mouseState = reinterpret_cast<void*>(zero);
    }
}
} // namespace src_u2

// --- Merged from ce3_joystick_axes_large.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateJoystickAxes.
// ---------------------------------------------------------------------------

namespace
{
struct Axis
{
    int control;
    int flags;
    int reserved;
};
struct Input
{
    byte pad[10];
    bool initialized;
    byte reserved[61];
    Axis axes[6];
};
struct Setting
{
    struct Methods
    {
        void* reserved[16];
        void (*SetInt)(Setting*, int);
    }* methods;
    byte pad[100];
    int value;
};
struct InputSystem
{
    struct Methods
    {
        void* reserved[33];
        bool (*HasJoystick)(InputSystem*);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* reserved[23];
        void (*Execute)(Engine*, const char*);
    }* methods;
};
extern "C" Setting* g_SwapSticks_1422C9808;
extern "C" Setting* g_JoyX_1422CE978;
extern "C" Setting* g_JoyY_1422D16D8;
extern "C" Setting* g_JoyZ_1422CE5C8;
extern "C" Setting* g_JoyR_1422D4168;
extern "C" Setting* g_JoyU_1422C25B8;
extern "C" Setting* g_JoyV_1422D6C88;
extern "C" Setting* g_Joystick_1422D3DD8;
static InputSystem* g_Input_167F508D8;
extern "C" Engine* g_Engine_14D415040;

static FORCEINLINE void Bind(Axis& axis, int value)
{
    axis.control = value & 15;
    axis.flags = value & 16;
}
}

// @decomp va=0x1406fcef0 symbol=UpdateJoystickAxes_1406FCEF0 status=cleaned name=UpdateJoystickAxes subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateJoystickAxes_1406FCEF0(Input* input)
{
    input->initialized = true;
    for (int i = 0; i < 6; ++i)
    {
        Axis& axis = input->axes[i];
        axis.control = 0;
        axis.flags = 0;
    }

    bool swap = g_SwapSticks_1422C9808->value != 0;
    Bind(input->axes[0], swap ? g_JoyU_1422C25B8->value : g_JoyX_1422CE978->value);
    Bind(input->axes[1], swap ? g_JoyR_1422D4168->value : g_JoyY_1422D16D8->value);
    Bind(input->axes[2], g_JoyZ_1422CE5C8->value);
    Bind(input->axes[3], swap ? g_JoyY_1422D16D8->value : g_JoyR_1422D4168->value);
    Bind(input->axes[4], swap ? g_JoyX_1422CE978->value : g_JoyU_1422C25B8->value);
    Bind(input->axes[5], g_JoyV_1422D6C88->value);

    if (g_Input_167F508D8->methods->HasJoystick(g_Input_167F508D8))
    {
        if (!g_Joystick_1422D3DD8->value)
        {
            g_Engine_14D415040->methods->Execute(g_Engine_14D415040, "joystick_initialize\n");
            g_Joystick_1422D3DD8->methods->SetInt(g_Joystick_1422D3DD8, 1);
        }
    }
    else if (g_Joystick_1422D3DD8->value)
    {
        g_Joystick_1422D3DD8->methods->SetInt(g_Joystick_1422D3DD8, 0);
    }
}
} // namespace src_u3

// --- Merged from ce3_list_insert_large.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InsertBefore.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    u16 data[3];
    u16 prev, next;
};
struct List
{
    Node* nodes;
    size_t capacity, grow;
    u16 head, tail, free, count, allocated, last;
};

constexpr u16 Invalid = 0xffff;
extern "C" u16 Allocate_1406BB000(List*);
extern "C" u16 Allocate_1406BB220(List*);

static FORCEINLINE bool Linked(List* list, u16 index)
{
    if (index >= u16(list->capacity) || index > list->last)
        return false;
    return list->nodes[index].prev != index;
}

static FORCEINLINE void Unlink(List* list, u16 index)
{
    if (!Linked(list, index))
        return;
    Node* node = &list->nodes[index];
    if (node->prev != Invalid)
        list->nodes[node->prev].next = node->next;
    else
        list->head = node->next;
    if (node->next != Invalid)
        list->nodes[node->next].prev = node->prev;
    else
        list->tail = node->prev;
    node->prev = node->next = index;
    --list->count;
}

static FORCEINLINE void LinkBefore(List* list, u16 before, u16 index)
{
    Unlink(list, index);
    Node* node = &list->nodes[index];
    node->next = before;
    u16 prev;
    if (before == Invalid)
    {
        node->prev = prev = list->tail;
        list->tail = index;
    }
    else
    {
        Node* target = &list->nodes[before];
        node->prev = prev = target->prev;
        target->prev = index;
    }
    if (prev == Invalid)
        list->head = index;
    else
        list->nodes[prev].next = index;
    ++list->count;
}
}

// @decomp va=0x1406b7920 symbol=InsertBefore_1406B7920 status=cleaned name=InsertBefore subsys=client_entities
extern "C" DECOMP_NOINLINE u16 InsertBefore_1406B7920(List* list, u16 before)
{
    u16 index = Allocate_1406BB000(list);
    if (index == Invalid)
        return index;
    LinkBefore(list, before, index);
    return index;
}

// @decomp va=0x1406b7ae0 symbol=InsertBefore_1406B7AE0 status=cleaned name=InsertBefore subsys=client_entities
extern "C" DECOMP_NOINLINE u16 InsertBefore_1406B7AE0(List* list, u16 before)
{
    u16 index = Allocate_1406BB220(list);
    if (index == Invalid)
        return index;
    LinkBefore(list, before, index);
    return index;
}
} // namespace src_u4

// --- Merged from ce3_list_insert_value_large.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InsertValue.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    u64 data;
    u16 prev, next;
};
struct List
{
    Node* nodes;
    size_t capacity, grow;
    u16 head, tail, free, count, allocated, last;
};

constexpr u16 Invalid = 0xffff;
extern "C" u16 Allocate_1406B61B0(List*);

static FORCEINLINE bool Linked(List* list, u16 index)
{
    if (index >= u16(list->capacity) || index > list->last)
        return false;
    return list->nodes[index].prev != index;
}

static FORCEINLINE void Unlink(List* list, u16 index)
{
    if (!Linked(list, index))
        return;
    Node* node = &list->nodes[index];
    if (node->prev != Invalid)
        list->nodes[node->prev].next = node->next;
    else
        list->head = node->next;
    if (node->next != Invalid)
        list->nodes[node->next].prev = node->prev;
    else
        list->tail = node->prev;
    node->prev = node->next = index;
    --list->count;
}

static FORCEINLINE void LinkBefore(List* list, u16 before, u16 index)
{
    Unlink(list, index);
    Node* node = &list->nodes[index];
    node->next = before;
    u16 prev;
    if (before == Invalid)
    {
        node->prev = prev = list->tail;
        list->tail = index;
    }
    else
    {
        Node* target = &list->nodes[before];
        node->prev = prev = target->prev;
        target->prev = index;
    }
    if (prev == Invalid)
        list->head = index;
    else
        list->nodes[prev].next = index;
    ++list->count;
}
}

// @decomp va=0x1406b3030 symbol=InsertValue_1406B3030 status=cleaned name=InsertValue subsys=client_entities
extern "C" DECOMP_NOINLINE u16 InsertValue_1406B3030(List* list, u16 before, const u64& __restrict value)
{
    u16 index = Allocate_1406B61B0(list);
    if (index == Invalid)
        return index;
    LinkBefore(list, before, index);
    list->nodes[index].data = value;
    return index;
}
} // namespace src_u5

// --- Merged from ce3_model_fx_groups_large.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ModelFX_EnableGroup, ModelFX_DisableGroup.
// ---------------------------------------------------------------------------

namespace
{
struct Links
{
    int left, right, parent, color;
};
struct Key
{
    const char* text;
    void* data;
};
struct Group
{
    Links links;
    Key name;
};
struct Tree
{
    bool (*less)(const Key&, const Key&);
    Group* entries;
    size_t capacity, grow;
    int root;
};
struct Groups
{
    byte reserved[8];
    Tree tree;
};
struct ModelFX
{
    byte reserved[40];
    Groups* groups;
};
struct Entity
{
    byte reserved[0x448];
    ModelFX* fx;
};
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" const Links* GetLinks_140711F50(Tree*, int);
extern "C" void EnableGroup_1406EDFB0(Entity*, int);
extern "C" void DisableGroup_1406EE060(Entity*, int);

static FORCEINLINE int FindGroup(ModelFX* fx, const char* name)
{
    if (!name)
        return -1;
    Key key;
    key.text = name;
    Tree& tree = fx->groups->tree;
    int i = tree.root;
    while (i != -1)
    {
        if (tree.less(key, tree.entries[i].name))
            i = GetLinks_140711F50(&tree, i)->left;
        else if (tree.less(tree.entries[i].name, key))
            i = GetLinks_140711F50(&tree, i)->right;
        else
            break;
    }
    return i;
}
}

// @decomp va=0x1406ee2e0 symbol=ModelFX_EnableGroup_1406EE2E0 status=cleaned name=ModelFX_EnableGroup subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelFX_EnableGroup_1406EE2E0(Entity* entity, const char* name)
{
    if (!entity)
    {
        Error_1408DDB70("ModelFX_EnableGroup: null entity");
        return;
    }
    if (!entity->fx)
    {
        Error_1408DDB70("ModelFX_EnableGroup: entity has no model FX");
        return;
    }
    int index = FindGroup(entity->fx, name);
    if (index == -1)
    {
        Error_1408DDB70("ModelFX_EnableGroup: invalid model fx group %s", name);
        return;
    }
    EnableGroup_1406EDFB0(entity, index);
}

// @decomp va=0x1406ee400 symbol=ModelFX_DisableGroup_1406EE400 status=cleaned name=ModelFX_DisableGroup subsys=client_entities
extern "C" DECOMP_NOINLINE void ModelFX_DisableGroup_1406EE400(Entity* entity, const char* name)
{
    if (!entity)
    {
        Error_1408DDB70("ModelFX_DisableGroup: null entity");
        return;
    }
    if (!entity->fx)
    {
        Error_1408DDB70("ModelFX_DisableGroup: entity has no model FX");
        return;
    }
    int index = FindGroup(entity->fx, name);
    if (index == -1)
    {
        Error_1408DDB70("ModelFX_DisableGroup: invalid model fx group %s", name);
        return;
    }
    DisableGroup_1406EE060(entity, index);
}
} // namespace src_u6

// --- Merged from ce3_npc_proxy.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CProxyIsNPC::vfunc_1 (BindIsNPCProxy).
// ---------------------------------------------------------------------------

namespace
{
struct Entity
{
    struct Methods
    {
        void* reserved[179];
        bool (*IsNPC)(Entity*);
    }* methods;
};

struct ClientUnknown
{
    struct Methods
    {
        void* reserved[6];
        Entity* (*GetBaseEntity)(ClientUnknown*);
    }* methods;
};

struct ClientRenderable
{
    struct Methods
    {
        void* reserved;
        ClientUnknown* (*GetClientUnknown)(ClientRenderable*);
    }* methods;
};

struct MaterialParam { byte data[0x18]; };
struct IsNPCProxy
{
    byte base[0x20];
    MaterialParam value;
};

extern "C" float ReadMaterialParam_1406E76A0(MaterialParam*);
extern "C" void SetProxyValue_1406E7A50(void*, float);
}

// @decomp va=0x140707080 symbol=BindIsNPCProxy status=cleaned name=CProxyIsNPC::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void BindIsNPCProxy(IsNPCProxy* proxy, ClientRenderable* renderable)
{
    if (!renderable)
        return;

    ClientUnknown* unknown = renderable->methods->GetClientUnknown(renderable);
    Entity* entity = unknown->methods->GetBaseEntity(unknown);
    if (entity && entity->methods->IsNPC(entity))
        return SetProxyValue_1406E7A50(proxy, ReadMaterialParam_1406E76A0(&proxy->value));
    SetProxyValue_1406E7A50(proxy, 0.0f);
}
} // namespace src_u7

// --- Merged from ce3_panel_init_large.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CVGuiScreenPanel::Init.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues
{
    void* reserved0;
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved1[12];
    s8 type;
};

struct Panel
{
    struct Methods
    {
        void* reserved0[141];
        void (*SetProportional)(Panel*, bool);
        void* reserved1[97];
        void (*LoadSettings)(Panel*, const char*, const char*, void*, void*);
    }* methods;
    byte reserved[0x2d0 - sizeof(void*)];
    int screenHandle;
};

struct Entity
{
    void* methods;
    int handle;
};

struct Screen
{
    byte reserved[0xa41];
    bool acceptsInput;
};

struct SchemeManager
{
    struct Methods
    {
        void* reserved[11];
        int (*Scale)(SchemeManager*, int);
    }* methods;
};

extern "C" SchemeManager* g_SchemeManager_14D40B3A8;
extern "C" byte g_EntityType_142888A58;
extern "C" byte g_ScreenType_14288A9D0;
extern "C" Screen* RuntimeCast_14119FA5C(Entity*, int, const void*, const void*, int);
extern "C" void* GetResource_1406E1330(const char*);
extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" int WideToInt_1411ADD54(const wchar_t*);
extern "C" void SetPanelBounds_1404C3930(Panel*, int, int, int, int);

static DECOMP_FORCEINLINE int GetInt(KeyValues* config, const char* name, int fallback, int zero)
{
    const KeyValues* value = FindKey_1404744E0(config, name, false);
    if (value)
    {
        switch (value->type)
        {
        case 1: return ToInt_1411ADD80(value->text);
        case 3: return static_cast<int>(value->number);
        case 5: return WideToInt_1411ADD54(value->wideText);
        case 7: return zero;
        default: return value->integer;
        }
    }
    return fallback;
}
}

// @decomp va=0x1406e4e00 symbol=InitVGuiScreenPanel status=cleaned name=CVGuiScreenPanel::Init subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitVGuiScreenPanel(Panel* panel, KeyValues* config, Entity** owner)
{
    const char* resourceName = GetString_140474AE0(config, "resfile", "");
    u64 zero64;
    _addcarry_u64(0, 0, 0, &zero64);
    const auto zero = static_cast<int>(zero64);
    if (*resourceName != static_cast<char>(zero))
    {
        void* resource = GetResource_1406E1330(resourceName);
        panel->methods->SetProportional(panel, true);
        panel->methods->LoadSettings(panel, resourceName, nullptr, resource, reinterpret_cast<void*>(static_cast<uintptr_t>(zero64)));
    }
    int width = GetInt(config, "pixelswide", 240, zero);
    int height = GetInt(config, "pixelshigh", 160, zero);
    if (width <= 0 || height <= 0)
        return false;

    if (owner)
    {
        panel->screenHandle = *owner ? (*owner)->handle : -1;
        Screen* screen = RuntimeCast_14119FA5C(*owner, 0, &g_EntityType_142888A58, &g_ScreenType_14288A9D0, zero);
        if (screen)
            screen->acceptsInput = GetInt(config, "acceptsinput", 1, zero) != 0;
    }

    width = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, width);
    height = g_SchemeManager_14D40B3A8->methods->Scale(g_SchemeManager_14D40B3A8, height);
    SetPanelBounds_1404C3930(panel, 0, 0, width, height);
    return true;
}
} // namespace src_u8

// --- Merged from ce3_proxy_dictionary.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CMaterialProxyDict::vfunc_2 (RegisterMaterialProxy).
// ---------------------------------------------------------------------------

namespace
{
using ProxyCreator = void* (*)();

struct Creators
{
    ProxyCreator* entries;
    s64 capacity;
    s64 growSize;
    int count;
};

struct ProxyDictionary
{
    void* methods;
    Creators creators;
    byte names[1];
};

extern "C" u16* AddSymbol_140480280(void*, u16*, const char*);
extern "C" void GrowCreators_140226BF0(Creators*, int, int);
}

// @decomp va=0x140707160 symbol=RegisterMaterialProxy status=cleaned name=CMaterialProxyDict::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterMaterialProxy(ProxyDictionary* dictionary, const char* name, ProxyCreator creator)
{
    auto* creators = &dictionary->creators;
    u16 result;
    constexpr size_t nameOffset = offsetof(ProxyDictionary, names) - offsetof(ProxyDictionary, creators);
    AddSymbol_140480280(reinterpret_cast<byte*>(creators) + nameOffset, &result, name);
    const int symbol = result;
    if (creators->count <= symbol)
    {
        const int requested = symbol + 1;
        if (creators->count < requested)
            GrowCreators_140226BF0(creators, creators->count, requested - creators->count);
    }
    creators->entries[symbol] = creator;
}
} // namespace src_u9

// --- Merged from ce3_proxy_result_large.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitResultVar.
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues;
struct Material
{
    struct Methods
    {
        void* pad0[41];
        void (*SetFlag)(Material*, int, bool);
        void* pad1[58];
        short (*FindVar)(Material*, const char*, const int*, int, int, int*);
    }* methods;
};
struct Proxy
{
    void* methods;
    Material* material;
    short var;
    int type;
    int component;
};

extern "C" const char* GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" const char* Find_14119E744(const char*, int);
extern "C" char* Copy_1411BD6D0(char*, const char*, size_t);
extern "C" int Parse_1411ADE3C(const char*, char**, int);
extern "C" int Compare_140466D30(const char*, const char*);
}

// @decomp va=0x1406e7910 symbol=InitResultVar_1406E7910 status=cleaned name=InitResultVar subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitResultVar_1406E7910(Proxy* proxy, Material* material, KeyValues* config)
{
    const char* name = GetString_140474AE0(config, "resultVar", "");
    if (!name)
        return false;

    char buffer[256];
    if (Find_14119E744(name, '['))
    {
        Copy_1411BD6D0(buffer, name, sizeof(buffer));
        buffer[255] = 0;
        char* bracket = const_cast<char*>(Find_14119E744(buffer, '['));
        *bracket = 0;
        name = buffer;
        char* end;
        proxy->component = Parse_1411ADE3C(bracket + 1, &end, 10);
    }
    else
        proxy->component = -1;

    int types[] = {0, 1, 2, 3, 4};
    proxy->var = material->methods->FindVar(material, name, types, 5, 0, &proxy->type);
    if (proxy->var == -1)
        return false;
    if (!Compare_140466D30(name, "$alpha"))
        material->methods->SetFlag(material, 8, true);
    proxy->material = material;
    return true;
}
} // namespace src_u10

// --- Merged from ce3_recipient_distance.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_RecipientFilter::GetRecipientDistance.
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};

struct Entity
{
    byte reserved0[0xb8];
    Vector viewOffset;
    byte reserved1[0x3bc - 0xc4];
    Vector origin;
};

struct ClientEntity
{
    struct Methods
    {
        void* reserved[170];
        Entity* (*GetPlayer)(ClientEntity*);
    }* methods;
};

struct ClientUnknown
{
    struct Methods
    {
        void* reserved[6];
        ClientEntity* (*GetClientEntity)(ClientUnknown*);
    }* methods;
};

struct Entry
{
    ClientUnknown* entity;
    byte reserved[24];
};

struct ClientGlobals
{
    byte reserved[0x34];
    int maxClients;
};

struct RecipientFilter
{
    byte reserved[0x10];
    int* recipients;
};

extern "C" Entry g_entries_141F33F58[];
extern "C" ClientGlobals* g_ClientGlobals_14171F448;

static DECOMP_FORCEINLINE Entity* GetPlayer(int index)
{
    if (index >= 1 && index <= g_ClientGlobals_14171F448->maxClients)
    {
        if (auto* unknown = g_entries_141F33F58[index].entity)
        {
            if (auto* client = unknown->methods->GetClientEntity(unknown))
                return client->methods->GetPlayer(client);
        }
    }
    return nullptr;
}
}

// @decomp va=0x1406bdb40 symbol=GetRecipientDistance status=cleaned name=C_RecipientFilter::GetRecipientDistance subsys=client_entities
extern "C" DECOMP_NOINLINE int GetRecipientDistance(RecipientFilter* filter, int recipient, const Vector& point)
{
    // Recipients are populated with live client players.
    const Entity* entity = GetPlayer(filter->recipients[recipient]);
    const float x = entity->origin.x + entity->viewOffset.x - point.x;
    const float y = entity->origin.y + entity->viewOffset.y - point.y;
    const float z = entity->origin.z + entity->viewOffset.z - point.z;
    const float distance = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x * x + y * y + z * z)));
    const int truncated = static_cast<int>(distance);
    return truncated > 0xffff ? 0xffff : truncated;
}
} // namespace src_u11

// --- Merged from ce3_rumble_sawtooth_large.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BuildSawtooth.
// ---------------------------------------------------------------------------

namespace
{
struct WaveParams
{
    float frequency, amplitude;
    bool left;
    float high, low;
};
struct Samples
{
    float left[30], right[30];
};
}

// @decomp va=0x1406c5e80 symbol=BuildSawtooth_1406C5E80 status=cleaned name=BuildSawtooth subsys=client_entities
extern "C" DECOMP_NOINLINE void BuildSawtooth_1406C5E80(Samples* output, const WaveParams* p)
{
    int period = int(30.0f / p->frequency);
    float step = (p->high - p->low) / period;
    float value = p->low;
    for (int i = 0; i < 30; ++i)
    {
        if (p->left)
            output->left[i] = value;
        else
            output->right[i] = value;
        value += step;
        if (value > p->high)
            value = p->low;
    }
}
} // namespace src_u12

// --- Merged from ce3_screen_panel_large.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyPanel, CreatePanel.
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* (*Handle)(Panel*);
        void* pad0[71];
        void (*InvalidateLayout)(Panel*, bool, bool);
        void* pad1[18];
        void (*SetScheme)(Panel*, const char*);
        void* pad2[49];
        void (*SetVisible)(Panel*, bool);
    }* methods;
};
struct Script
{
    void* methods;
    s64 handle;
    byte reserved[0xfa10];
    void* vm;
};
struct Screen
{
    byte reserved[0xa08];
    int width, height;
    byte padding[0xa0];
    Panel* panel;
    void* data;
    Script* script;
};
struct Factory
{
    struct Methods
    {
        void* unused[2];
        Panel* (*Create)(Factory*, const char*, void*, Screen**, void*, void*);
        void (*Destroy)(Factory*, Panel*);
    }* methods;
};
struct PanelSystem
{
    struct Methods
    {
        void* pad0[3];
        void (*GetSize)(PanelSystem*, void*, int*, int*);
        void* pad1[8];
        void (*GetBounds)(PanelSystem*, void*, int*, int*);
    }* methods;
};
extern "C" Factory* GetFactory_14072B670();
extern "C" void ReleaseHandle_1410567B0(void*, s64);
extern "C" void ReleaseScript_14097CDE0(Script*);
extern "C" PanelSystem* g_Panels_14D40B358;
}

// @decomp va=0x1406e2fd0 symbol=DestroyPanel_1406E2FD0 status=cleaned name=DestroyPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyPanel_1406E2FD0(Screen* screen)
{
    Script* script = screen->script;
    if (script)
    {
        if (script->handle != -1)
            ReleaseHandle_1410567B0(script->vm, script->handle);
        script->handle = -1;
        ReleaseScript_14097CDE0(script);
        screen->script = nullptr;
    }
    if (screen->panel)
    {
        Factory* factory = GetFactory_14072B670();
        factory->methods->Destroy(factory, screen->panel);
        screen->panel = nullptr;
    }
}

// @decomp va=0x1406e2ea0 symbol=CreatePanel_1406E2EA0 status=cleaned name=CreatePanel subsys=client_entities
extern "C" DECOMP_NOINLINE void CreatePanel_1406E2EA0(Screen* screen, const char* name)
{
    DestroyPanel_1406E2FD0(screen);
    Screen* owner = screen;
    if (screen->panel)
    {
        Factory* factory = GetFactory_14072B670();
        factory->methods->Destroy(factory, screen->panel);
        screen->panel = nullptr;
    }

    Factory* factory = GetFactory_14072B670();
    screen->panel = factory->methods->Create(factory, name, nullptr, &owner, nullptr, nullptr);
    Panel* panel = screen->panel;
    if (panel)
    {
        int w, h;
        PanelSystem* panels = g_Panels_14D40B358;
        auto methods = panels->methods;
        methods->GetSize(panels, panel->methods->Handle(panel), &w, &h);
        panels = g_Panels_14D40B358;
        methods = panels->methods;
        methods->GetBounds(panels, panel->methods->Handle(panel), &screen->width, &screen->height);
        panel->methods->SetScheme(panel, "HudScriptedScheme");
        panel->methods->SetVisible(panel, true);
        panel->methods->InvalidateLayout(panel, false, true);
    }
    else
    {
        screen->width = 0;
        screen->height = 0;
    }
}
} // namespace src_u13

// --- Merged from ce3_subtitles.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHudSubtitles::vfunc_8 (ShouldDrawHudSubtitles).
// ---------------------------------------------------------------------------

namespace
{
struct SubtitlePanel
{
    byte reserved[0x283];
    bool paused;
    byte reserved2[0xc];
    float pausedAt;
    float adjustedTime;
    byte reserved3[0x41c - 0x298];
    bool active;
};

struct HudSubtitles
{
    byte reserved[0x328];
    SubtitlePanel* panel;
    bool paused;
};

struct Engine
{
    struct Methods
    {
        void* reserved[246];
        bool (*IsPaused)(Engine*);
    }* methods;
};

extern "C" Engine* g_Engine_14D415040;
extern "C" double Plat_FloatTime();
extern "C" bool ShouldDrawHudElement_1406F0D40(HudSubtitles*);
}

// @decomp va=0x1406fa940 symbol=ShouldDrawHudSubtitles status=cleaned name=CHudSubtitles::vfunc_8 subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldDrawHudSubtitles(HudSubtitles* hud)
{
    const bool paused = g_Engine_14D415040->methods->IsPaused(g_Engine_14D415040);
    if (hud->paused != paused)
    {
        auto* panel = hud->panel;
        _ReadWriteBarrier();
        hud->paused = paused;
        if (panel && panel->paused != paused)
        {
            panel->paused = paused;
            const double time = Plat_FloatTime();
            if (!paused)
            {
                const double adjusted = panel->adjustedTime;
                const double began = panel->pausedAt;
                panel->adjustedTime = static_cast<float>(time - began + adjusted);
            }
            else
                panel->pausedAt = static_cast<float>(time);
        }
    }

    auto* panel = hud->panel;
    const bool active = panel && panel->active;
    const bool allowed = ShouldDrawHudElement_1406F0D40(hud);
    return !allowed ? false : active;
}
} // namespace src_u14

// --- Merged from ce3_temp_prop_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CTempEnts::vfunc_11 (SpawnTemporaryProp).
// ---------------------------------------------------------------------------

namespace {
struct PhysicsProp;
struct Vec3 { float x, y, z; };
struct PropMethods {
    void* pad000[0x2e8 / 8];
    bool (*InitializeModel)(PhysicsProp*, const char*, int);
    void* pad2f0[(0x328 - 0x2f0) / 8];
    void (*OnColorChanged)(PhysicsProp*);
    void* pad330[(0x820 - 0x330) / 8];
    void (*NotifyCreated)(PhysicsProp*);
};
struct Renderable {
    struct Methods {
        void* pad00[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};
struct Networkable {
    struct Methods {
        void* pad00[2];
        void (*Release)(Networkable*);
    }* methods;
};
struct PhysicsObject {
    struct Methods {
        void* pad00[0x150 / 8];
        void (*SetVelocity)(PhysicsObject*, const Vec3*, const Vec3*);
    }* methods;
};
struct StudioData {
    char pad00[0xf0];
    int groupOffset;
};
struct StudioHeader {
    void* pad00;
    StudioData* data;
};
struct PhysicsProp {
    PropMethods* methods;
    void* pad08;
    Renderable renderable;
    Networkable networkable;
    char pad20[0x3e0 - 0x20];
    int health;
    char pad3e4[8];
    unsigned color;
    char pad3f0[0x4d8 - 0x3f0];
    int moveType;
    char pad4dc[0x778 - 0x4dc];
    PhysicsObject* physics;
    char pad780[0x10e0 - 0x780];
    StudioHeader* studioHeader;
    char pad10e8[0x1310 - 0x10e8];
    int collisionMode;
};
static_assert(offsetof(PhysicsProp, moveType) == 0x4d8, "");
static_assert(offsetof(PhysicsProp, studioHeader) == 0x10e0, "");
static_assert(offsetof(PhysicsProp, collisionMode) == 0x1310, "");

struct ModelInfo {
    struct Methods {
        void* pad00;
        void* (*GetModel)(ModelInfo*, int);
    }* methods;
};
struct RandomStream {
    struct Methods {
        void* pad00[3];
        int (*Int)(RandomStream*, int, int);
    }* methods;
};
extern "C" RandomStream g_PhysicsRandom_141739BF8;
extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" PhysicsProp* AllocatePhysicsProp_1407388A0();
extern "C" const char* GetModelName_1407DBD40(PhysicsProp*);
extern "C" void SetPropModel_1407DBE00(PhysicsProp*, int);
extern "C" void SetPropSkin_1405F9DE0(PhysicsProp*, int);
extern "C" void SetPropOrigin_14061E9A0(PhysicsProp*, const Vec3*);
extern "C" void SetPropAngles_14061ECA0(PhysicsProp*, const Vec3*);
extern "C" void SetPropVelocity_14061EF30(PhysicsProp*, const Vec3*);
extern "C" void StartProp_140739060(PhysicsProp*);
extern "C" bool InitializePhysicsProp_140738D30(PhysicsProp*);
extern "C" void InitStudioHeader_1407CA870(PhysicsProp*);
extern "C" void SetPropBodygroup_1407CAC60(PhysicsProp*, int, int);
}

// @decomp va=0x1406d59f0 symbol=SpawnTemporaryProp_1406D59F0 status=cleaned name=CTempEnts::vfunc_11 subsys=client_entities
extern "C" void SpawnTemporaryProp_1406D59F0(void*, int modelIndex, int skin, const Vec3* position,
    const Vec3* angles, const Vec3* velocity, unsigned flags, unsigned color)
{
    auto* prop = AllocatePhysicsProp_1407388A0();
    if (!prop)
        return;
    auto* modelInfo = g_ModelInfo_14D413E20;
    if (!modelInfo->methods->GetModel(modelInfo, modelIndex))
        return;
    SetPropModel_1407DBE00(prop, modelIndex);
    SetPropSkin_1405F9DE0(prop, skin);
    SetPropOrigin_14061E9A0(prop, position);
    SetPropAngles_14061ECA0(prop, angles);
    if (!prop->collisionMode)
        prop->collisionMode = 3;
    if (color != prop->color) {
        prop->color = color;
        prop->methods->OnColorChanged(prop);
    }
    if (flags & 1) {
        if (prop->moveType != 17)
            prop->moveType = 17;
        SetPropVelocity_14061EF30(prop, velocity);
        auto* methods = prop->methods;
        if (methods->InitializeModel(prop, GetModelName_1407DBD40(prop), 0)) {
            StartProp_140739060(prop);
            auto* finalMethods = prop->methods;
            prop->health = 0;
            finalMethods->NotifyCreated(prop);
        }
        return;
    }
    if (InitializePhysicsProp_140738D30(prop)) {
        auto* physics = prop->physics;
        if (physics) {
            physics->methods->SetVelocity(physics, velocity, nullptr);
            if (flags & 2) {
                if (!prop->studioHeader && prop->renderable.methods->GetModel(&prop->renderable))
                    InitStudioHeader_1407CA870(prop);
                auto* data = prop->studioHeader->data;
                const int choices = *reinterpret_cast<const int*>(reinterpret_cast<char*>(data) + data->groupOffset + 4);
                const int selection = g_PhysicsRandom_141739BF8.methods->Int(&g_PhysicsRandom_141739BF8, 0, choices - 1);
                SetPropBodygroup_1407CAC60(prop, 0, selection);
            }
            return;
        }
    }
    prop->networkable.methods->Release(&prop->networkable);
}
} // namespace src_u15

// --- Merged from ce3_tracked_ctor_large.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitTrackedClientEntity, C_Team::vfunc_1 (DestroyTrackedClientEntity).
// ---------------------------------------------------------------------------

namespace {
struct Entity {
    void* primary;
    void* pad08;
    void* interfaces[4];
    byte pad030[0x9d0];
    int count;
    void* memory;
    int reservedSize;
    void* items;
    int64_t itemCapacity;
    int64_t itemGrowSize;
    int itemCount;
    byte padA34[4];
    byte contents[0x100];
};
static_assert(offsetof(Entity, contents) == 0xa38, "");
struct EntityList {
    Entity** items;
    int64_t allocated;
    int64_t growth;
    int count;
};
struct Allocator {
    struct Methods {
        void* operator0;
        void* (*Allocate)(Allocator*, size_t);
        void* operator2;
        void* (*Reallocate)(Allocator*, void*, size_t);
        void* operator4;
        void (*Free)(Allocator*, void*);
    }* methods;
};
extern "C" EntityList g_TrackedEntities_16447CB18;
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" void BaseCtor_1406161B0(Entity*);
extern "C" char g_EntityPrimaryVtable_1413FE070;
extern "C" char g_EntityVtable_1413F4DB0;
extern "C" char g_EntityVtable_1413FA6A8;
extern "C" char g_EntityVtable_1413FA4C8;
extern "C" char g_EntityVtable_1413F6FF0;

extern "C" void DestroyBaseEntity_140616890(Entity*);
extern "C" void DeleteSized_1401B3280(Entity*, size_t);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

FORCEINLINE Allocator* GetAllocator()
{
    auto* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = GetAllocator_140462930();
    return allocator;
}
}

// @decomp va=0x1406cddc0 symbol=InitTrackedClientEntity_1406CDDC0 status=cleaned name=InitTrackedClientEntity subsys=client_entities
extern "C" Entity* InitTrackedClientEntity_1406CDDC0(Entity* entity)
{
    BaseCtor_1406161B0(entity);
    entity->primary = &g_EntityPrimaryVtable_1413FE070;
    entity->interfaces[0] = &g_EntityVtable_1413F4DB0;
    entity->interfaces[1] = &g_EntityVtable_1413FA6A8;
    entity->interfaces[2] = &g_EntityVtable_1413FA4C8;
    entity->interfaces[3] = &g_EntityVtable_1413F6FF0;
    entity->items = nullptr;
    entity->itemCapacity = 0;
    entity->itemGrowSize = 0;
    entity->itemCount = 0;
    entity->count = 0;
    entity->memory = nullptr;
    entity->reservedSize = 0;
    memset(entity->contents, 0, sizeof(entity->contents));

    auto& list = g_TrackedEntities_16447CB18;
    const int32_t index = list.count;
    int64_t allocated = list.allocated;
    const int64_t extra = static_cast<int64_t>(index + 1) - allocated;
    Entity** items;
    if (extra > 0 && list.growth >= 0) {
        const uint64_t capacity = _mm_cvtsi128_si64(_mm_cvtsi64_si128(extra)) + allocated;
        const int64_t requested = capacity;
        const int64_t growth = list.growth;
        if (growth != 0) {
            const int64_t base = requested - 1;
            allocated = base - base % growth + growth;
        } else {
            if (!allocated)
                allocated = 4;
            if (allocated >= requested)
                goto assignCapacity;
            do {
                allocated *= 2;
            } while (allocated < requested);
            _ReadWriteBarrier();
        }
        if (allocated < requested) {
            if (allocated == 0 && requested < 0)
                allocated = -1;
            else
                do {
                    unsigned __int64 sum;
                    _addcarry_u64(0, requested, allocated, &sum);
                    allocated = static_cast<int64_t>(sum) / 2;
                } while (allocated < requested);
            _ReadWriteBarrier();
        }
    assignCapacity:
        list.allocated = allocated;
        if (list.items) {
            auto* allocator = GetAllocator();
            items = list.items = static_cast<Entity**>(
                allocator->methods->Reallocate(allocator, list.items, list.allocated * sizeof(Entity*)));
        } else {
            const size_t bytes = allocated * sizeof(Entity*);
            auto* allocator = GetAllocator();
            items = list.items = static_cast<Entity**>(allocator->methods->Allocate(allocator, bytes));
        }
    } else {
        items = list.items;
    }

    ++list.count;
    items[index] = entity;
    return entity;
}


namespace {
FORCEINLINE void PurgeEntityItems(Entity* entity)
{
    if (entity->items) {
        auto* allocator = g_Allocator_14D40B538;
        void* memory = entity->items;
        if (!allocator) {
            allocator = GetAllocator_140462930();
            memory = entity->items;
            g_Allocator_14D40B538 = allocator;
        }
        allocator->methods->Free(allocator, memory);
        entity->items = nullptr;
    }
    entity->itemCapacity = 0;
}
}

// @decomp va=0x1406cdfa0 symbol=DestroyTrackedClientEntity_1406CDFA0 status=cleaned name=C_Team::vfunc_1 subsys=client_entities
extern "C" Entity* DestroyTrackedClientEntity_1406CDFA0(Entity* entity, unsigned flags)
{
    entity->primary = &g_EntityPrimaryVtable_1413FE070;
    entity->interfaces[0] = &g_EntityVtable_1413F4DB0;
    entity->interfaces[1] = &g_EntityVtable_1413FA6A8;
    entity->interfaces[2] = &g_EntityVtable_1413FA4C8;
    entity->interfaces[3] = &g_EntityVtable_1413F6FF0;
    auto& list = g_TrackedEntities_16447CB18;
    int count = list.count;
    int index = 0;
    if (count > 0) {
        Entity** items = list.items;
        Entity** cursor = items;
        do {
            if (*cursor == entity) {
                if (index != -1) {
                    const int64_t remaining = count - index - 1;
                    if (remaining > 0) {
                        MoveBytes_14119E100(items + index, items + (index + 1), remaining * sizeof(Entity*));
                        count = list.count;
                    }
                    unsigned reduced;
                    _addcarry_u32(0, count, -1, &reduced);
                    list.count = static_cast<int>(reduced);
                }
                break;
            }
            ++index;
            ++cursor;
        } while (index < count);
    }

    entity->itemCount = 0;
    if (entity->itemGrowSize >= 0) {
        PurgeEntityItems(entity);
        _ReadWriteBarrier();
        if (entity->itemGrowSize >= 0)
            PurgeEntityItems(entity);
    }
    DestroyBaseEntity_140616890(entity);
    if (flags & 1) {
        if (!(flags & 4)) {
            auto* allocator = GetAllocator();
            allocator->methods->Free(allocator, entity);
            return entity;
        }
        DeleteSized_1401B3280(entity, 0xb80);
    }
    return entity;
}
} // namespace src_u16

// --- Merged from ce3_trigger_collision.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_TriggerCylinderHeavy::vfunc_92, C_TriggerPlayerMovement::vfunc_92, and 3 more.
// ---------------------------------------------------------------------------

namespace
{
struct CollisionProperty
{
    byte reserved0[0x38];
    bool deferred;
    byte reserved1[5];
    u16 handle;
    u16 group;
};

struct Trigger
{
    byte reserved0[0x458];
    CollisionProperty collision;
    byte reserved1[0xa40 - 0x458 - sizeof(CollisionProperty)];
    bool clientCollision;
};

struct Entity;

struct ClientEntityEntry
{
    Entity* entity;
    u32 serial;
    byte reserved[20];
};

union EntityHandle
{
    u32 raw;
    struct { u16 index, serial; };
};

extern "C" volatile EntityHandle g_LocalPlayer_141732B04;
extern "C" ClientEntityEntry g_entries_141F33F58[];
extern "C" byte g_CollisionPartition_14C01BAA0;
extern "C" void SetPartitionGroup_1402EF030(void*, u16, unsigned);
extern "C" void UpdateCollisionGroup_1407F15D0(CollisionProperty*, unsigned);
extern "C" void InitBaseCollision_14061A8B0(Trigger*);

template<unsigned group>
static DECOMP_FORCEINLINE void SetCollisionGroup(CollisionProperty* collision)
{
    if (collision->group != group)
    {
        unsigned requested;
        _addcarry_u32(0, group, 0, &requested);
        SetPartitionGroup_1402EF030(&g_CollisionPartition_14C01BAA0, collision->handle, requested);
        collision->group = static_cast<u16>(requested);
        if (!collision->deferred)
            UpdateCollisionGroup_1407F15D0(collision, requested);
    }
}
}

// @decomp va=0x1406d7810 symbol=InitCylinderHeavyCollision status=cleaned name=C_TriggerCylinderHeavy::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitCylinderHeavyCollision(Trigger* trigger)
{
    if (!trigger->clientCollision)
        return InitBaseCollision_14061A8B0(trigger);
    SetCollisionGroup<10>(&trigger->collision);
}

// @decomp va=0x1406d8ad0 symbol=InitPlayerMovementCollision status=cleaned name=C_TriggerPlayerMovement::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitPlayerMovementCollision(Trigger* trigger)
{
    if (!trigger->clientCollision)
        return InitBaseCollision_14061A8B0(trigger);
    SetCollisionGroup<2>(&trigger->collision);
}

// @decomp va=0x1406d8c30 symbol=InitClientTriggerCollision status=cleaned name=C_TriggerMultipleClientSide::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitClientTriggerCollision(Trigger* trigger)
{
    SetCollisionGroup<2>(&trigger->collision);
}

// @decomp va=0x1406d8d70 symbol=InitNoZiplineCollision status=cleaned name=C_TriggerNoZipline::vfunc_92 subsys=client_entities
extern "C" DECOMP_NOINLINE void InitNoZiplineCollision(Trigger* trigger)
{
    if (!trigger->clientCollision)
        return InitBaseCollision_14061A8B0(trigger);
    SetCollisionGroup<3>(&trigger->collision);
}


// @decomp va=0x1406d6ea0 symbol=GetCylinderTriggerPlayer status=cleaned name=C_TriggerCylinderHeavy::vfunc_125 subsys=client_entities
extern "C" DECOMP_NOINLINE Entity* GetCylinderTriggerPlayer(Trigger*)
{
    const u32 handle = g_LocalPlayer_141732B04.raw;
    if (handle != 0xffffffff)
    {
        const auto* entry = &g_entries_141F33F58[static_cast<u16>(handle)];
        return entry->serial == g_LocalPlayer_141732B04.serial ? entry->entity : nullptr;
    }
    return nullptr;
}
} // namespace src_u17

// --- Merged from ce3_vgui_screen_delete_large.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_VGuiScreen::vfunc_1 (DeleteVGuiScreen).
// ---------------------------------------------------------------------------

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(Material*);
    }* methods;
};

struct MaterialRef
{
    Material* material;
    bool borrowed;
};

struct Screen
{
    void* methods;
    void* reserved0;
    void* renderMethods;
    void* networkMethods;
    void* thinkMethods;
    void* alphaMethods;
    byte reserved1[0xa48 - 0x30];
    MaterialRef overlay;
    MaterialRef background;
    byte reserved2[0xab0 - 0xa68];
    void* panel;
};

struct PanelFactory
{
    struct Methods
    {
        void* reserved[3];
        void (*DestroyPanel)(PanelFactory*, void*);
    }* methods;
};

struct IMemAlloc
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(IMemAlloc*, void*);
    }* methods;
};

extern "C" byte g_ScreenMethods_1413EBBF0;
extern "C" byte g_ScreenRenderMethods_1413FA938;
extern "C" byte g_ScreenNetworkMethods_1413FA338;
extern "C" byte g_ScreenThinkMethods_1413F2BE0;
extern "C" byte g_ScreenAlphaMethods_141401258;
extern "C" void DestroyPanel_1406E2FD0(Screen*);
extern "C" PanelFactory* GetFactory_14072B670();
extern "C" void* g_pMatSys_14D40B378;
extern "C" void DestroyBaseEntity_140616890(Screen*);
extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();
extern "C" void FreeSized_1401B3280(void*, size_t);

static DECOMP_FORCEINLINE void ReleaseMaterial(MaterialRef& ref)
{
    if (ref.material && g_pMatSys_14D40B378)
    {
        if (!ref.borrowed)
            ref.material->methods->Release(ref.material);
        ref.material = nullptr;
    }
}
}

// @decomp va=0x1406e2740 symbol=DeleteVGuiScreen status=cleaned name=C_VGuiScreen::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE Screen* DeleteVGuiScreen(Screen* screen, unsigned flags)
{
    screen->methods = &g_ScreenMethods_1413EBBF0;
    screen->renderMethods = &g_ScreenRenderMethods_1413FA938;
    screen->networkMethods = &g_ScreenNetworkMethods_1413FA338;
    screen->thinkMethods = &g_ScreenThinkMethods_1413F2BE0;
    screen->alphaMethods = &g_ScreenAlphaMethods_141401258;
    DestroyPanel_1406E2FD0(screen);
    if (screen->panel)
    {
        auto* factory = GetFactory_14072B670();
        factory->methods->DestroyPanel(factory, screen->panel);
        screen->panel = nullptr;
    }
    ReleaseMaterial(screen->background);
    ReleaseMaterial(screen->overlay);
    DestroyBaseEntity_140616890(screen);
    if (flags & 1)
    {
        if (!(flags & 4))
        {
            auto* allocator = g_pMemAlloc_14D40B538;
            if (!allocator)
                g_pMemAlloc_14D40B538 = allocator = CreateMemAlloc_140462930();
            allocator->methods->Free(allocator, screen);
        }
        else
            FreeSized_1401B3280(screen, 0xb00);
    }
    return screen;
}
} // namespace src_u18

// --- Merged from ce3_world_state.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_World::vfunc_9 (UpdateClientWorldState).
// ---------------------------------------------------------------------------

namespace
{
struct WorldState
{
    byte reserved[0xa14];
    u32 currentValue;
    u32 previousValue;
    byte reserved2[0xa48 - 0xa1c];
    volatile byte state;
    byte previousState;
    byte reserved3[0xa60 - 0xa4a];
    byte firstDirty;
    byte reserved4[7];
    float firstValues[4];
    byte secondDirty;
    byte reserved5[7];
    float secondValues[4];
};

struct SharedState
{
    byte reserved[0x19];
    byte worldState;
};

extern "C" WorldState* g_WorldState_168160A78;
extern "C" SharedState* g_SharedState_141720698;
extern "C" __m128 g_FirstWorldValues_142302FE0;
extern "C" __m128 g_SecondWorldValues_142302FF0;
extern "C" void WorldBaseChanged_14061B960(WorldState*, int, float, float);
}

// @decomp va=0x1406e7030 symbol=UpdateClientWorldState status=cleaned name=C_World::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateClientWorldState(WorldState* self, int type, float previous, float current)
{
    const u32 value = self->currentValue;
    const auto* world = g_WorldState_168160A78;
    _ReadWriteBarrier();
    self->previousValue = value;
    if (self->previousState != self->state)
    {
        auto* shared = g_SharedState_141720698;
        shared->worldState = world->firstDirty;
        self->previousState = self->state;
    }

    if (self->firstDirty)
    {
        g_FirstWorldValues_142302FE0 = _mm_loadu_ps(world->firstValues);
        self->firstDirty = 0;
    }
    if (self->secondDirty)
    {
        g_SecondWorldValues_142302FF0 = _mm_loadu_ps(world->secondValues);
        self->secondDirty = 0;
    }

    WorldBaseChanged_14061B960(self, type, previous, current);
}
} // namespace src_u19

// --- Merged from ce3_world_string.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_World::vfunc_24 (UpdateWorldResource).
// ---------------------------------------------------------------------------

namespace
{
struct WorldString
{
    byte reserved[0x58];
    const char* value;
};

extern "C" u32 g_WorldVarFlags_141F338E8;
extern "C" WorldString* g_WorldVarString_141F338F8;
extern "C" void* g_WorldResource_14D4138F8;
extern "C" u64 HashAlignedResourceName_14046CD60(const char*);
extern "C" u64 HashUnalignedResourceName_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup(void*);
}

// @decomp va=0x1406e70c0 symbol=UpdateWorldResource status=cleaned name=C_World::vfunc_24 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateWorldResource()
{
    const char* name;
    if (g_WorldVarFlags_141F338E8 & 0x1000)
        name = "FCVAR_NEVER_AS_STRING";
    else
    {
        const char* value = g_WorldVarString_141F338F8->value;
        name = value ? value : "";
        if (!name[0])
            return;
    }

    auto hashName = (reinterpret_cast<uintptr_t>(name) & 3) ?
        HashUnalignedResourceName_14046CD70 : HashAlignedResourceName_14046CD60;
    const u64 hash = hashName(name);
    if (!hash)
        g_WorldResource_14D4138F8 = nullptr;
    else
        g_WorldResource_14D4138F8 = Pak_HashTableLookup(reinterpret_cast<void*>(hash));
}
} // namespace src_u20

// --- Merged from ce4_ability_binding.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SetAbilityBinding.
// ---------------------------------------------------------------------------

namespace
{
struct AbilityBindings;

struct AbilityBindingMethods
{
    void* reserved[0x1a0 / 8];
    void (*SetBinding)(AbilityBindings*, int, int, const char*, const char*, int);
    void* reservedAfterSet[2];
    int (*Count)(AbilityBindings*);
    int (*MaxLength)(AbilityBindings*);
};

struct AbilityBindings
{
    AbilityBindingMethods* methods;
};

extern "C" AbilityBindings g_AbilityBindings_1422D0710;
extern "C" void BindingWarning_1408DDB70(const char*, ...);
}

// @decomp va=0x140774780 symbol=SetAbilityBinding_140774780 status=cleaned name=SetAbilityBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void SetAbilityBinding_140774780(
    int player, int index, const char* binding, const char* alternate, int flags)
{
    auto* bindings = &g_AbilityBindings_1422D0710;
    if (index < 0 || index >= bindings->methods->Count(bindings))
    {
        BindingWarning_1408DDB70("Invalid ability binding index %d", index);
        return;
    }

    const int maxLength = bindings->methods->MaxLength(bindings);
    if (static_cast<ptrdiff_t>(strlen(binding)) > maxLength)
    {
        BindingWarning_1408DDB70("Ability binding exceeds max binding length of %d: \"%s\"", maxLength, binding);
        return;
    }
    if (static_cast<ptrdiff_t>(strlen(alternate)) > maxLength)
    {
        BindingWarning_1408DDB70("Ability binding exceeds max binding length of %d: \"%s\"", maxLength, alternate);
        return;
    }
    bindings->methods->SetBinding(bindings, player, index, binding, alternate, flags);
}
} // namespace src_u21

// --- Merged from ce4_ads_proxy_init.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ADSFractionProxy::vfunc_0 (InitializeADSFractionProxy).
// ---------------------------------------------------------------------------

namespace
{
struct KeyValues
{
    void* reserved0;
    const char* text;
    const wchar_t* wideText;
    union
    {
        int integer;
        float number;
    };
    byte reserved1[12];
    s8 type;
};

struct ADSFractionProxy
{
    byte reserved[0x20];
    float startFraction;
    float endFraction;
    bool useWeaponSettings;
    bool invert;
    bool spline;
    float scale;
};

extern "C" bool InitializeFloatProxy_1406E7910(ADSFractionProxy*, void*, KeyValues*);
extern "C" float GetFloat_140474A20(KeyValues*, const char*, float);
extern "C" KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
extern "C" int ToInt_1411ADD80(const char*);
extern "C" int WideToInt_1411ADD54(const wchar_t*);

FORCEINLINE int KeyInt(const KeyValues* value, int fallback)
{
    if (value)
    {
        switch (value->type)
        {
        case 1: return ToInt_1411ADD80(value->text);
        case 3: return static_cast<int>(value->number);
        case 5: return WideToInt_1411ADD54(value->wideText);
        case 7: return fallback;
        default: return value->integer;
        }
    }
    return fallback;
}
}

// @decomp va=0x14073c8f0 symbol=InitializeADSFractionProxy_14073C8F0 status=cleaned name=ADSFractionProxy::vfunc_0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool InitializeADSFractionProxy_14073C8F0(
    ADSFractionProxy* proxy, void* material, KeyValues* settings)
{
    const bool initialized = InitializeFloatProxy_1406E7910(proxy, material, settings);
    if (!initialized)
        return initialized;

    proxy->startFraction = GetFloat_140474A20(settings, "startFrac", 0.0f);
    proxy->endFraction = GetFloat_140474A20(settings, "endFrac", 1.0f);

    const auto* weapon = FindKey_1404744E0(settings, "use_weapon_settings", false);
    unsigned zero;
    _addcarry_u32(0, 0, 0, &zero);
    proxy->useWeaponSettings = KeyInt(weapon, zero) != 0;
    proxy->invert = KeyInt(FindKey_1404744E0(settings, "invert", false), zero) != 0;
    proxy->spline = KeyInt(FindKey_1404744E0(settings, "spline", false), zero) != 0;
    proxy->scale = GetFloat_140474A20(settings, "scale", 1.0f);
    return true;
}
} // namespace src_u22

// --- Merged from ce4_bitmap_button_destroy.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CBitmapButton::vfunc_37 (BitmapButton_Destroy).
// ---------------------------------------------------------------------------

namespace
{
struct BitmapImage
{
    void* methods;
    byte reserved0[0x18];
    int texture;
    byte reserved1[0x34];
};

struct BitmapButton
{
    void* methods;
    byte reserved0[0x460];
    BitmapImage images[4];
    byte reserved1[8];
    void* settings;
};

struct KeyValuesPool
{
    struct Methods
    {
        void* slots[2];
        void (*Free)(KeyValuesPool*, void*);
    }* methods;
};

struct Surface
{
    struct Methods
    {
        void* slots[175];
        void (*DeleteTexture)(Surface*, int);
    }* methods;
};

extern "C" void* g_BitmapButtonVTable_141423200;
extern "C" void* g_BitmapImageVTable_141427778;
extern "C" void* g_ImageVTable_141379F00;
extern "C" KeyValuesPool g_KeyValuesPool_141F105C0;
extern "C" Surface* g_Surface_14D40B3B0;
extern "C" void KeyValues_Destroy_140473210(void*);
extern "C" void Button_Destroy_1404979A0(BitmapButton*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
}

// @decomp va=0x140748020 symbol=BitmapButton_Destroy_140748020 status=cleaned name=CBitmapButton::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE BitmapButton* BitmapButton_Destroy_140748020(BitmapButton* button, unsigned flags)
{
    void* settings = button->settings;
    button->methods = &g_BitmapButtonVTable_141423200;
    if (settings)
    {
        KeyValues_Destroy_140473210(settings);
        g_KeyValuesPool_141F105C0.methods->Free(&g_KeyValuesPool_141F105C0, settings);
    }

    Surface* surface = g_Surface_14D40B3B0;
    BitmapImage* image = button->images + 4;
    size_t remaining = 4;
    do
    {
        --remaining;
        --image;
        image->methods = &g_BitmapImageVTable_141427778;
        if (surface && image->texture != -1)
        {
            surface->methods->DeleteTexture(surface, image->texture);
            surface = g_Surface_14D40B3B0;
            image->texture = -1;
        }
        image->methods = &g_ImageVTable_141379F00;
    } while (remaining);

    Button_Destroy_1404979A0(button);
    if (flags & 1)
        SizedDelete_14117FCF0(button, 0x5d8);
    return button;
}
} // namespace src_u23
