// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "vscript/script_instance.h"
#include "game/shared/script_vector_getters.h"
#include "vscript/script_numeric.h"

// --- Merged from zq2c_hand_effect.cpp ---
namespace src_m0 {
namespace HandEffects
{
struct Vector
{
    float x, y, z;
};
struct Entry
{
    byte pad[32];
    void *particle;
};
struct Effects
{
    byte pad[16];
    Entry *entries;
    byte pad2[16];
    int count;

    FORCEINLINE bool Contains(void *particle) const
    {
        if (particle)
            for (int i = 0; i < count; ++i)
                if (particle == entries[i].particle)
                    return true;
        return false;
    }
};

struct Player
{
    byte pad[0x820];
    Effects effects;
    byte pad2[0x9e8 - 0x820 - sizeof(Effects)];
    u64 mask;
    byte pad3[0x19d8 - 0x9f0];
    void *effect;
    char attachment[64];
    int index;
};

extern "C"
{
    extern Vector g_Zero_167215060;
    extern void **g_Particles_14D4E6D68;
    void ScriptError_1408DDB70(const char*, ...);
    void Stop_1409048D0(Effects*, void*);
    u16 Find_140B1C900(void*, const char*);
    void *Get_140B1C8A0(void*, u16);
    void *Create_140903FC0(Effects*, void*, int, int, Vector, u64, bool, void*);
    void Attach_1406838D0(Player*);
    void Update_140683150(Player*);
}

static FORCEINLINE void *CreateEffect(Effects *effects, const char *name, Vector origin, u64 mask)
{
    void *library = g_Particles_14D4E6D68[32];
    u16 id = Find_140B1C900(library, name);
    void *definition = id == 0xffff ? nullptr : Get_140B1C8A0(library, id);
    if (!definition)
        return nullptr;
    return Create_140903FC0(effects, definition, 0, -1, origin, mask, false, nullptr);
}

// @decomp va=0x140683ab0 symbol=StartEffectOnPlayerHands_140683AB0 status=cleaned name=StartEffectOnPlayerHands subsys=client_entities
extern "C" void StartEffectOnPlayerHands_140683AB0(Player *player, const char *effect, const char *attachment)
{
    if (!*effect)
    {
        ScriptError_1408DDB70("No Effect name provided for StartEffectOnPlayerHands( effectName, attachmentName )\n");
        player->index = -1;
        player->attachment[0] = 0;
        return;
    }

    if (player->effects.Contains(player->effect))
    {
        Stop_1409048D0(&player->effects, player->effect);
        player->index = -1;
        player->attachment[0] = 0;
    }
    player->effect = CreateEffect(&player->effects, effect, g_Zero_167215060, player->mask);
    if (*attachment)
    {
        // Copy the attachment name, including its terminator.
        char* dest = player->attachment;
        do { *dest = *attachment++; } while (*dest++);
        Attach_1406838D0(player);
    }
    Update_140683150(player);
}
}
} // namespace src_m0

// --- Merged from zq2c_network_variable.cpp ---
namespace src_m1 {
namespace
{
struct NetworkVariable
{
    u64 key;
    int category;
    byte reserved[0x2c];
};

extern "C" NetworkVariable g_NetworkVariables_1685A01A0[250];
extern "C" const char* const g_NetworkVariableCategories_14131A440[];
extern "C" void Warning_1408DDB70(const char*, ...);
}

// @decomp va=0x1408894e0 symbol=FindNetworkVariable_1408894E0 status=cleaned name=FindNetworkVariable subsys=client_entities
extern "C" DECOMP_NOINLINE int FindNetworkVariable_1408894E0(const char* name, u64 key, int category, int alternateCategory, bool* primary)
{
    auto* entry = &g_NetworkVariables_1685A01A0[key % 250];
    if (entry->key != key)
    {
        u64 probe = key;
        do
        {
            if (!entry->key)
            {
                Warning_1408DDB70("Network var \"%s\" was not registered", name);
                return -1;
            }
            entry = &g_NetworkVariables_1685A01A0[++probe % 250];
        } while (entry->key != key);
    }

    const s64 actual = entry->category;
    if (int(actual) == category || category == -1)
    {
        if (primary)
            *primary = true;
    }
    else if (int(actual) == alternateCategory)
    {
        if (primary)
            *primary = false;
    }
    else
    {
        s64 offset = s64(category) << 3;
        const char* const* categories = g_NetworkVariableCategories_14131A440;
        if (alternateCategory < 0)
        {
            Warning_1408DDB70("Network var \"%s\" was registered for network var category \"%s\", and this function may only get variables in category \"%s\"",
                name, categories[actual], *reinterpret_cast<const char* const*>(offset + u64(categories)));
            return -1;
        }
        Warning_1408DDB70("Network var \"%s\" was registered for network var category \"%s\" and this function may only get variables in category \"%s\" or \"%s\"",
            name, categories[actual], *reinterpret_cast<const char* const*>(offset + u64(categories)), categories[alternateCategory]);
        return -1;
    }
    return static_cast<int>(entry - g_NetworkVariables_1685A01A0);
}
} // namespace src_m1

// --- Merged from zqce_dissolveremove.cpp ---
namespace src_m2 {
// Client entities: removes a C_EntityDissolve instance from the active effects list.

namespace
{
struct DissolveEffect
{
    virtual ~DissolveEffect();
};
struct Dissolve
{
    byte pad[0xA68];
    DissolveEffect* effect;
};
struct Effects
{
    DissolveEffect** entries;
    byte pad[16];
    int count;

    FORCEINLINE int Find(DissolveEffect* effect)
    {
        int i = 0;
        if (i >= count)
            return -1;
        DissolveEffect** current = entries;
        for (; i < count; ++i, ++current)
            if (*current == effect)
                return i;
        return -1;
    }
};

extern "C" Effects g_Effects_165710CC0;
extern "C" void* Move_14119E100(void*, const void*, size_t);
extern "C" void BaseRemove_140621D70(Dissolve*);
}

// @decomp va=0x140631fd0 symbol=EntityDissolve_Remove status=cleaned name=C_EntityDissolve::Remove subsys=client_entities
extern "C" void EntityDissolve_Remove(Dissolve* self)
{
    auto effect = self->effect;
    if (self->effect)
    {
        effect = self->effect;
        auto& list = g_Effects_165710CC0;
        int index = list.Find(effect);
        if (index != -1)
        {
            s64 remaining = list.count - index - 1;
            if (remaining > 0)
                Move_14119E100(&list.entries[index], &list.entries[index + 1], remaining * sizeof(DissolveEffect*));
            --list.count;
        }
        delete effect;
        self->effect = nullptr;
    }
    BaseRemove_140621D70(self);
}
} // namespace src_m2

// --- Merged from zqce_entity_entries.cpp ---
namespace src_m3 {
// Client entities: walks the linked entity list and invokes each entity update.

namespace
{
struct ClientEntity
{
    struct Methods
    {
        void* reserved[101];
        void (*Update)(ClientEntity*);
    }* methods;
};

struct EntityList
{
    struct Entry
    {
        ClientEntity* entity;
        u16 previous;
        u16 next;
        unsigned reserved;
    };

    Entry* entries;
    byte reserved08[16];
    u16 head;
};

extern "C" EntityList g_EntityList_1422B3FE0;

FORCEINLINE void UpdateEntries()
{
    u16 index = g_EntityList_1422B3FE0.head;
    ClientEntity* entity;
    do
    {
        if (index == 0xffff)
            return;

        const size_t offset = static_cast<size_t>(index) * 2;
        auto* entries = reinterpret_cast<const u64*>(g_EntityList_1422B3FE0.entries);
        entity = reinterpret_cast<ClientEntity*>(entries[offset]);
        index = reinterpret_cast<const u16*>(entries + offset + 1)[1];
        if (entity)
            entity->methods->Update(entity);
    } while (entity);
}
}

// @decomp va=0x140617c30 symbol=UpdateEntityEntries_140617C30 status=cleaned name=UpdateEntityEntries_617C30 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEntityEntries_140617C30()
{
    UpdateEntries();
}

// @decomp va=0x140617c80 symbol=UpdateEntityEntries_140617C80 status=cleaned name=UpdateEntityEntries_617C80 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEntityEntries_140617C80()
{
    UpdateEntries();
}
} // namespace src_m3

// --- Merged from zqce_get_weapon_info_file_key_field_asset_global_8f58e0.cpp ---
namespace src_m4 {
// Client weapons: reads an asset field from a weapon info key table with type checking.

namespace
{
using namespace ScriptBinding;

struct WeaponField
{
    const char* asset;
    byte reserved[6];
    u16 type;
};

extern "C" WeaponField* ReadField_1408B3D10(WeaponField*, const char*, void*, const char*);
extern "C" void Warn_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061B50(VM*, const char*, int);
}

// @decomp va=0x1408f58e0 symbol=GetWeaponInfoFileKeyFieldAsset_Global_1408F58E0 status=cleaned name=GetWeaponInfoFileKeyFieldAsset_Global subsys=client_entities
extern "C" DECOMP_NOINLINE int GetWeaponInfoFileKeyFieldAsset_Global_1408F58E0(VM* vm)
{
    const char* key = vm->args[2].stringObject;
    const char* weapon = vm->args[1].stringObject;
    WeaponField result;
    ReadField_1408B3D10(&result, weapon + 0x40, nullptr, key + 0x40);
    const char* asset;
    if (result.type == 0)
        asset = "";
    else if (result.type != 0x22)
    {
        Warn_1408DDB70("%s: Field %s for weapon %s is not an asset.", "Client_GetWeaponInfoFileKeyFieldAsset_Global", key + 0x40, weapon + 0x40);
        asset = "";
    }
    else
        asset = result.asset;
    PushAsset_141061B50(vm, asset, -1);
    return Finish(vm, 1);
}
} // namespace src_m4

// --- Merged from zqce_menu_focus.cpp ---
namespace src_m5 {
// Client UI: updates menu focus state through input and panel manager interfaces.

namespace
{
struct Panel;
struct Input;
struct PanelManager;
struct PanelRegistry;

struct PanelMethods
{
    long long (*GetHandle)(Panel*);
    void* reserved[(0x170 - 8) / 8];
    Panel* (*GetParent)(Panel*);
};

struct Panel
{
    PanelMethods* methods;
    byte padding[0x3b8 - sizeof(PanelMethods*)];
    void* savedFocus;
};

struct Input
{
    struct Methods
    {
        void* reserved[4];
        void* (*GetFocus)(Input*);
    }* methods;
};

struct PanelManager
{
    struct Methods
    {
        void* reserved[0x270 / 8];
        Panel* (*ResolvePanel)(PanelManager*, void*, const char*);
    }* methods;
};

struct PanelRegistry
{
    struct Methods
    {
        void* reserved[0x90 / 8];
        void* (*GetPanelReference)(PanelRegistry*, long long);
    }* methods;
};

extern "C" Input* g_Input_14D40B3B8;
extern "C" PanelManager* g_PanelManager_14D40B358;
extern "C" PanelRegistry* g_PanelRegistry_14D40B3C0;
}

// @decomp va=0x140786680 symbol=UpdateMenu_140786680 status=cleaned name=UpdateMenu subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateMenu_140786680(Panel* menu)
{
    auto* manager = g_PanelManager_14D40B358;
    auto* methods = manager->methods;
    auto* focus = methods->ResolvePanel(manager, g_Input_14D40B3B8->methods->GetFocus(g_Input_14D40B3B8), "ClientDLL");
    if (!focus)
        return;

    auto* ancestor = focus;
    while (ancestor)
    {
        if (ancestor == menu)
        {
            const auto handle = focus->methods->GetHandle(focus);
            auto* registry = g_PanelRegistry_14D40B3C0;
            menu->savedFocus = registry->methods->GetPanelReference(registry, handle);
            return;
        }
        ancestor = ancestor->methods->GetParent(ancestor);
    }
}
} // namespace src_m5

// --- Merged from zqce_player_vector.cpp ---
namespace src_m6 {
// Client entities: computes and returns a player vector.

namespace ClientPlayerVector
{
struct Vector
{
    float x, y, z;

    void Copy(const Vector& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

extern "C" Vector g_PlayerVector_16A2E4E60;
extern "C" void GetPlayerVector_140858710(byte*, Vector*, bool);

static FORCEINLINE byte* GetState(byte* player)
{
    if (byte* state = *reinterpret_cast<byte**>(player + 0x2f50))
        return state;
    return player + 0x2cc0;
}

// @decomp va=0x14085ef20 symbol=GetPlayerVector_14085EF20 status=cleaned name=GetPlayerVector subsys=client_entities
extern "C" DECOMP_NOINLINE Vector* GetPlayerVector_14085EF20(byte* player)
{
    byte* state = GetState(player);
    if (state[0x18a])
        g_PlayerVector_16A2E4E60.Copy(*reinterpret_cast<Vector*>(state + 0x228));
    else if (player[0x3a92])
        g_PlayerVector_16A2E4E60.Copy(*reinterpret_cast<Vector*>(player + 0x1b68));
    else
    {
        Vector result;
        GetPlayerVector_140858710(player, &result, true);
        g_PlayerVector_16A2E4E60.Copy(result);
    }
    return &g_PlayerVector_16A2E4E60;
}
}
} // namespace src_m6

// --- Merged from zqce_script_settings.cpp ---
namespace src_m7 {
// Client script bindings reading typed fields and asset names from entity settings blocks.

namespace EntitySettings
{
using namespace ScriptBinding;

struct Block
{
    void* reserved;
    u8* data;
    void* layout;
    void* overrides;
    bool resolved;
};

struct Field
{
    u16 type;
    u16 reserved;
    u32 offset;
};

extern "C" const char* g_types_14131FDF0[];
extern "C" Block* GetBlock_140C47410(VM*);
extern "C" Field* Find_140FB3E00(void*, const char*);
extern "C" void ReadOverride_1409EF160(void*, u32, u32, void*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void PushString_141061A50(VM*, const char*, int);
extern "C" void PushAsset_141061B50(VM*, const char*, int);

template<typename T, u16 Type>
static FORCEINLINE T Read(VM* vm, T fallback)
{
    Block* block = GetBlock_140C47410(vm);
    if (!block)
        return fallback;
    const char* key = vm->args[2].stringObject + 0x40;
    Field* field = Find_140FB3E00(block->layout, key);
    if (field)
    {
        u32 offset = field->offset & 0xffffff;
        if (field->type == Type)
        {
            u64 address;
            _addcarry_u64(0, offset, reinterpret_cast<u64>(block->data), &address);
            T* source = reinterpret_cast<T*>(address);
            if (!block->resolved)
            {
                T value = *source;
                ReadOverride_1409EF160(block->overrides, offset, sizeof(T), &value);
                return value;
            }
            return *source;
        }
        Error_1408DDB70("Setting \"%s\" is not of type %s", key, g_types_14131FDF0[Type]);
    }
    else
        Error_1408DDB70("Setting \"%s\" does not exist in this settings block", key);
    return fallback;
}
}
using namespace EntitySettings;

// @decomp va=0x1408f28f0 symbol=SQ_GetSettingBool_1408F28F0 status=cleaned name=sub_1408f28f0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetSettingBool_1408F28F0(VM* vm)
{
    SQ_PushBool_141061CD0(vm, Read<bool, 0>(vm, false));
    return Finish(vm, 1);
}

// @decomp va=0x1408f29e0 symbol=SQ_GetSettingInt_1408F29E0 status=cleaned name=sub_1408f29e0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetSettingInt_1408F29E0(VM* vm)
{
    int value = Read<int, 1>(vm, 0);
    Value result;
    result.object = nullptr;
    result.integer = value;
    result.tag = 0x05000002;
    return Push(vm, result);
}

// @decomp va=0x1408f2b20 symbol=SQ_GetSettingFloat_1408F2B20 status=cleaned name=sub_1408f2b20 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetSettingFloat_1408F2B20(VM* vm)
{
    float value = Read<float, 2>(vm, 0.0f);
    Value result;
    std::memset(&result.object, 0, sizeof(result.object));
    result.number = value;
    result.tag = 0x05000004;
    return Push(vm, result);
}

// @decomp va=0x1408f2d90 symbol=SQ_GetSettingString_1408F2D90 status=cleaned name=sub_1408f2d90 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetSettingString_1408F2D90(VM* vm)
{
    PushString_141061A50(vm, Read<const char*, 5>(vm, ""), -1);
    return Finish(vm, 1);
}

// @decomp va=0x1408f2fc0 symbol=SQ_GetSettingAssetName_1408F2FC0 status=cleaned name=sub_1408f2fc0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetSettingAssetName_1408F2FC0(VM* vm)
{
    PushAsset_141061B50(vm, Read<const char*, 5>(vm, ""), -1);
    return Finish(vm, 1);
}
} // namespace src_m7

// --- Merged from zqce_sq_8f2ea0.cpp ---
namespace src_m8 {
// Read a string from a client settings block.

namespace StringSettings
{
using namespace ScriptBinding;

struct Block
{
    void* reserved;
    u8* data;
    void* layout;
    void* overrides;
    bool resolved;
};

struct Field
{
    u16 type;
    u16 reserved;
    u32 offset;
};

extern "C" const char* g_types_14131FDF0[];
extern "C" Block* GetBlock_140C47410(VM*);
extern "C" Field* Find_140FB3E00(void*, const char*);
extern "C" void ReadOverride_1409EF160(void*, u32, u32, void*);
extern "C" void Error_1408DDB70(const char*, ...);
extern "C" void PushAsset_141061B50(VM*, const char*, int);

template<typename T, u16 Type>
static FORCEINLINE T Read(VM* vm, T fallback)
{
    Block* block = GetBlock_140C47410(vm);
    if (!block)
        return fallback;
    const char* key = vm->args[2].stringObject + 0x40;
    Field* field = Find_140FB3E00(block->layout, key);
    if (field)
    {
        u16 type = field->type;
        u32 offset = field->offset & 0xffffff;
        if (type >= 6 && type <= 7)
        {
            u64 address;
            _addcarry_u64(0, offset, reinterpret_cast<u64>(block->data), &address);
            T* source = reinterpret_cast<T*>(address);
            if (!block->resolved)
            {
                T value = *source;
                ReadOverride_1409EF160(block->overrides, offset, sizeof(T), &value);
                return value;
            }
            return *source;
        }
        Error_1408DDB70("Setting \"%s\" is not of type %s", key, g_types_14131FDF0[Type]);
    }
    else
        Error_1408DDB70("Setting \"%s\" does not exist in this settings block", key);
    return fallback;
}
}
using namespace StringSettings;

// @decomp va=0x1408f2ea0 symbol=SQ_GetSettingString_1408F2EA0 status=cleaned name=sub_1408f2ea0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_GetSettingString_1408F2EA0(VM* vm)
{
    PushAsset_141061B50(vm, Read<const char*, 7>(vm, ""), -1);
    return Finish(vm, 1);
}
} // namespace src_m8

// --- Merged from zqce_sq_query_entity_vector_8fdef0.cpp ---
namespace src_m9 {
// Client script bindings querying entity vectors and weapon positions.

using namespace ScriptVector;
using namespace ScriptBinding;

extern "C" SQTypeTag g_entityClass_141F30CF0;
extern "C" Position* Query_1408747A0(Position*, void*, float, float, float, float, float, float, float, float);

// @decomp va=0x1408fdef0 symbol=SQ_QueryEntityVector_1408FDEF0 status=cleaned name=sub_1408fdef0 subsys=client_entities
extern "C" DECOMP_NOINLINE int SQ_QueryEntityVector_1408FDEF0(VM* vm)
{
    Value* args = vm->args;
    float h = FloatArg(args[9]);
    float g = FloatArg(args[8]);
    float f = FloatArg(args[7]);
    float e = FloatArg(args[6]);
    float d = FloatArg(args[5]);
    float c = FloatArg(args[4]);
    float b = FloatArg(args[3]);
    float a = FloatArg(args[2]);
    Value arg = args[1];
    void* entity = CastType(vm, &arg, &g_entityClass_141F30CF0);
    Position temp;
    Position pos = *Query_1408747A0(&temp, entity, a, b, c, d, e, f, g, h);
    VectorValue& result = reinterpret_cast<VectorValue&>(arg);
    result.type = 0x40000;
    result.x = pos.x;
    result.y = pos.y;
    result.z = pos.z;
    return Push(vm, arg);
}
} // namespace src_m9

// --- Merged from zqce_viewports.cpp ---
namespace src_m10 {
// Client entities: configures split-screen viewport state.

namespace ClientSplitScreen
{
struct Viewport
{
    int x, y, width, height;
    int reserved[2];

    void Set(int left, int top, int w, int h)
    {
        x = left;
        y = top;
        width = w;
        height = h;
    }
};

struct Slots
{
    int* ids;
    s64 capacity, growth;
    int count;
};
struct ConVar { byte pad[0x6C]; int value; };
struct Allocator { void** methods; };

extern "C" {
extern int g_PlayerCount_14171FDAC;
extern Viewport g_Viewports_16859ABF0[];
extern Viewport g_Screen_16859ACC0;
extern ConVar* g_SingleView_1422D9018;
extern ConVar* g_Vertical_1422E0A78;
extern Allocator* g_Allocator_14D40B538;
Allocator* GetAllocator_140462930();
void UtlMem4_Grow(Slots*, s64);
}

// @decomp va=0x14074cae0 symbol=Client_SetSplitScreen status=cleaned name=Client_SetSplitScreen subsys=client_entities
extern "C" void Client_SetSplitScreen(void*, int, int, int width, int height)
{
    int players = g_PlayerCount_14171FDAC;
    g_Screen_16859ACC0.Set(0, 0, width, height);
    Slots slots;
    slots.ids = nullptr;
    slots.capacity = 0;
    slots.growth = 0;
    slots.count = 0;
    UtlMem4_Grow(&slots, 1);
    int* ids = slots.ids;
    ids[0] = 0;

    auto* views = g_Viewports_16859ABF0;
    switch (players)
    {
    case 2:
        if (g_SingleView_1422D9018->value)
        {
            views[ids[0]].Set(0, 0, width, height);
            views[ids[1]].Set(width, height, 1, 1);
        }
        else if (g_Vertical_1422E0A78->value)
        {
            int w = width / 2;
            views[ids[0]].Set(0, 0, w, height);
            views[ids[1]].Set(w, 0, w, height);
        }
        else
        {
            int h = height / 2;
            views[ids[0]].Set(0, 0, width, h);
            views[ids[1]].Set(0, h, width, h);
        }
        break;
    case 3:
    {
        int w = width / 2, h = height / 2;
        views[ids[0]].Set((width - w) / 2, 0, w, h);
        views[ids[1]].Set(0, h, w, h);
        views[ids[2]].Set(w, h, w, h);
    }
        break;
    default:
        views[ids[0]].Set(0, 0, width, height);
        break;
    case 4:
    {
        int w = width / 2, h = height / 2;
        views[ids[0]].Set(0, 0, w, h);
        views[ids[1]].Set(w, 0, w, h);
        views[ids[2]].Set(0, h, w, h);
        views[ids[3]].Set(w, h, w, h);
    }
        break;
    }

    if (slots.growth >= 0)
    {
        Allocator* alloc = g_Allocator_14D40B538;
        if (!alloc)
            g_Allocator_14D40B538 = alloc = GetAllocator_140462930();
        reinterpret_cast<void(*)(Allocator*, int*)>(alloc->methods[5])(alloc, ids);
    }
}
}
} // namespace src_m10

// --- Merged from zqsclient_input_constants.cpp ---
namespace src_m11 {
namespace
{
using namespace ScriptNumeric;

struct ScriptContext
{
    void* methods;
    VM* vm;
};

struct InputCode
{
    int code;
    char name[32];
};

extern "C"
{
    extern s32 g_ButtonIndex_168590E90[310];
    extern const InputCode g_ButtonNames_141720780[139];
    extern const InputCode g_AnalogNames_1417206A0[6];
    void PushString_141061A50(VM*, const char*, int);
    void AddSlot_141064250(VM*, int);
}

static FORCEINLINE void AddInputCode(VM* vm, Value& number, const char* name, int index)
{
    PushString_141061A50(vm, name, -1);
    const u32 top = vm->top;
    number.object = nullptr;
    number.integer = index;
    vm->top = top + 1;
    ReplaceSlot(vm->stack[top], number);
    AddSlot_141064250(vm, -3);
}
}

// @decomp va=0x140783060 symbol=RegisterInputCodeConstants_140783060 status=cleaned name=RegisterInputCodeConstants subsys=client_entities
extern "C" DECOMP_NOINLINE int RegisterInputCodeConstants_140783060(ScriptContext* script)
{
    auto* vm = script->vm;
    const u32 top = vm->top;
    const auto& constants = *reinterpret_cast<const Value*>(reinterpret_cast<const byte*>(vm->shared) + 0x40e8);
    vm->top = top + 1;
    auto& slot = vm->stack[top];
    if (constants.type & 0x08000000)
        ++constants.object->refs;
    ReplaceSlot(slot, constants);

    auto* output = reinterpret_cast<volatile u64*>(g_ButtonIndex_168590E90);
    for (size_t remaining = 19; remaining; --remaining)
    {
        output[0] = ~0ull;
        output[1] = ~0ull;
        output[2] = ~0ull;
        output += 8;
        output[-5] = ~0ull;
        output[-4] = ~0ull;
        output[-3] = ~0ull;
        output[-2] = ~0ull;
        output[-1] = ~0ull;
    }
    output[0] = ~0ull;
    output[1] = ~0ull;
    output[2] = ~0ull;
    Value number;
    number.tag = 0x5000002;
    for (int i = 0; i < 139; ++i)
    {
        const InputCode& input = g_ButtonNames_141720780[i];
        g_ButtonIndex_168590E90[input.code] = i;
        AddInputCode(vm, number, input.name, i);
    }
    int analog = 0;
    number.tag = 0x5000002;
    const InputCode* input = g_AnalogNames_1417206A0;
    do
    {
        AddInputCode(vm, number, input->name, analog);
        ++analog;
        ++input;
    } while (analog < 6);

    const u32 newTop = vm->top - 1;
    const u64 offset = newTop;
    _WriteBarrier();
    vm->top = newTop;
    auto& old = vm->stack[offset];
    const u32 type = old.type;
    old.tag = 0x1000001;
    const u32 refType = type & 0x08000000;
    if (_mm_cvtsi128_si32(_mm_cvtsi32_si128(refType)))
    {
        auto* object = old.object;
        old.object = nullptr;
        _addcarry_u32(0, object->refs, 0xffffffffu, &object->refs);
        if (!object->refs)
            object->Release();
    }
    else
        old.object = nullptr;
    return 0;
}
} // namespace src_m11

// --- Merged from zqui_button_image.cpp ---
namespace src_m12 {
// HUD script bindings: button selection/decoration flags and ImagePanel image setter.

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots0[24];
        const char* (*Name)(Panel*);
        void* slots1[169];
        bool (*IsButton)(Panel*);
        void* slots2[2];
        bool (*IsImage)(Panel*);
        void* slots3[41];
        void (*SetImage)(Panel*, void*);
        void* slots4[46];
        void (*SetSelected)(Panel*, bool);
        void* slots5[22];
        void (*SetDecoration)(Panel*, int, bool);
    }* methods;
};
struct HudElement
{
    byte reserved[0x28];
    Panel* panel;
};
extern "C" void Report_1408DDB70(const char*, ...);

template<int Decoration>
static FORCEINLINE void SetButtonDecoration(HudElement* element, bool enabled)
{
    bool isButton = element->panel->methods->IsButton(element->panel);
    auto panel = element->panel;
    if (!isButton)
        Report_1408DDB70("Hud element is not a button. (%s)", panel->methods->Name(panel));
    else
        panel->methods->SetDecoration(panel, Decoration, enabled);
}
}

// @decomp va=0x140984620 symbol=HudElem_Impl_140984620 status=cleaned name=HudElem_SetButtonSelected subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_140984620(HudElement* element, bool enabled)
{
    bool isButton = element->panel->methods->IsButton(element->panel);
    auto panel = element->panel;
    if (!isButton)
        Report_1408DDB70("Hud element is not a button. (%s)", panel->methods->Name(panel));
    else
        panel->methods->SetSelected(panel, enabled);
}

// @decomp va=0x1409846d0 symbol=HudElem_Impl_1409846d0 status=cleaned name=HudElem_SetButtonDecoration6 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_1409846d0(HudElement* element, bool enabled)
{
    SetButtonDecoration<6>(element, enabled);
}

// @decomp va=0x140984790 symbol=HudElem_Impl_140984790 status=cleaned name=HudElem_SetButtonDecoration5 subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_140984790(HudElement* element, bool enabled)
{
    SetButtonDecoration<5>(element, enabled);
}

// @decomp va=0x140981270 symbol=HudElem_Impl_140981270 status=cleaned name=HudElem_SetImage subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudElem_Impl_140981270(HudElement* element, void* image)
{
    bool isImage = element->panel->methods->IsImage(element->panel);
    auto panel = element->panel;
    if (!isImage)
        Report_1408DDB70("No ImagePanel element with name '%s'.", panel->methods->Name(panel));
    else
        panel->methods->SetImage(panel, image);
}
} // namespace src_m12

// --- Merged from zqui_hud_grid.cpp ---
namespace src_m13 {
// ---------------------------------------------------------------------------
// Source Engine HUD element script methods (buttons, sliders, lists, layout)
// ---------------------------------------------------------------------------

struct SQTypeTagHE2
{
    u8 pad_00[0x18];
    SQTypeTagHE2* m_pBase; // +0x18
};

struct SQClassHE2
{
    u8 pad_00[0xa8];
    SQTypeTagHE2* m_pTypeTag; // +0xa8
};

struct SQInstanceHE2
{
    u8 pad_00[0x48];
    SQClassHE2* m_pClass; // +0x48
    void* m_pUserPointer; // +0x50
};

struct SQObjectHE2
{
    u32 m_nType;
    u32 m_nPad;
    union
    {
        void* pPtr;
        SQInstanceHE2* pInstance;
    } m_Val;
};


namespace
{
struct Panel
{
    struct Methods
    {
        void* slots0[24];
        const char* (*Name)(Panel*);
        void* slots1[179];
        bool (*IsGrid)(Panel*);
        void* slots2[60];
        void (*SetIndex)(Panel*, int);
    }* methods;
};
struct HudElement
{
    byte pad[0x28];
    Panel* panel;
};
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void* Cast_141056980(void*, const SQObjectHE2*, const SQTypeTagHE2*);
extern "C" SQTypeTagHE2 g_ElementTag_142337A70;
}

// @decomp va=0x140987d80 symbol=HudGrid_SetIndex_140987D80 status=cleaned name=HudGrid_SetIndex subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void HudGrid_SetIndex_140987D80(SQObjectHE2* object, int index)
{
    if (object)
    {
        auto element = static_cast<HudElement*>(Cast_141056980(object, object, &g_ElementTag_142337A70));
        if (element)
        {
            if (!element->panel->methods->IsGrid(element->panel))
                return Warning_1408DDB70("No GridButtonListPanel element with name '%s'.", element->panel->methods->Name(element->panel));
            return element->panel->methods->SetIndex(element->panel, index);
        }
    }
    Warning_1408DDB70("First parameter is not a hud element");
}
} // namespace src_m13
