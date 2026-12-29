// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <xmmintrin.h>
#include <windows.h>
#include <intrin.h>
#include <cfloat>

// --- Merged from ce1_hud_chat_mode.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: OpenActiveHudChat.
// ---------------------------------------------------------------------------

namespace
{
struct HudChat
{
    struct Methods
    {
        void* reserved[40];
        bool (*IsActive)(HudChat*);
    }* methods;
    byte reserved08[0x330 - 8];
    HudChat* next;
};
extern "C" HudChat* g_HudChatList_14D415190;
extern "C" void SetChatMode_1406F4320(HudChat*, int);
extern "C" void OpenChatInput_1406F4150(HudChat*, int, bool);
}

// @decomp va=0x1405cd180 symbol=OpenActiveHudChat_1405CD180 status=cleaned name=OpenActiveHudChat subsys=client_entities
extern "C" DECOMP_NOINLINE void OpenActiveHudChat_1405CD180(void*, int mode)
{
    for (HudChat* chat = g_HudChatList_14D415190; chat; chat = chat->next)
    {
        if (chat->methods->IsActive(chat))
        {
            SetChatMode_1406F4320(chat, mode);
            OpenChatInput_1406F4150(chat, 1, true);
            break;
        }
    }
}
} // namespace src_u0

// --- Merged from ce1_indexed_transform.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHLClient::vfunc_37 (GetIndexedTransform).
// ---------------------------------------------------------------------------

namespace
{
struct Transform
{
    float rows[3][4];
};
struct TransformProvider
{
    struct Methods
    {
        void* reserved[24];
        const Transform* (*GetTransform)(const TransformProvider*);
    }* methods;
};
struct ClientEntity
{
    byte reserved[0xac8];
    TransformProvider* provider;
};
struct EntityList
{
    ClientEntity** items;
    byte reserved[0x10];
    int count;
};
extern "C" EntityList g_EntityList_16447AE00;
}

// @decomp va=0x1405c0cc0 symbol=GetIndexedTransform_1405C0CC0 status=cleaned name=CHLClient::vfunc_37 subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetIndexedTransform_1405C0CC0(void*, int index, Transform* output)
{
    if (index < 0 || index >= g_EntityList_16447AE00.count)
        return false;
    const ClientEntity* entity = g_EntityList_16447AE00.items[index];
    if (!entity)
        return false;
    TransformProvider* provider = entity->provider;
    if (provider)
    {
        const Transform* transform = provider->methods->GetTransform(provider);
        _mm_storeu_ps(output->rows[0], _mm_loadu_ps(transform->rows[0]));
        _mm_storeu_ps(output->rows[1], _mm_loadu_ps(transform->rows[1]));
        _mm_storeu_ps(output->rows[2], _mm_loadu_ps(transform->rows[2]));
        return true;
    }
    return false;
}
} // namespace src_u1

// --- Merged from ce1_inline_brush_model.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: IsInlineBrushModel.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte reserved[0x48];
    const void* model;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved[3];
        const char* (*GetModelName)(ModelInfo*, const void*);
        void* reserved20[8];
        int (*GetModelType)(ModelInfo*, const void*);
    }* methods;
};
extern "C" ModelInfo* g_ModelInfo_14D413E20;
}

// @decomp va=0x14061cf40 symbol=IsInlineBrushModel_14061CF40 status=cleaned name=IsInlineBrushModel subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsInlineBrushModel_14061CF40(const ClientEntity* entity)
{
    if (entity->model && g_ModelInfo_14D413E20->methods->GetModelType(g_ModelInfo_14D413E20, entity->model) == 1
        && g_ModelInfo_14D413E20->methods->GetModelName(g_ModelInfo_14D413E20, entity->model)[0] == '*')
        return true;
    return false;
}
} // namespace src_u2

// --- Merged from ce1_interpolation_state.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: UpdateInterpolationState.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct InterpolationState
{
    float time;
    Vector3 previous;
    Vector3 current;
};

struct ClientEntity
{
    byte reserved[0xe0];
    InterpolationState* renderState;
    InterpolationState* updateState;
    byte reservedF0[0x108 - 0xf0];
    Vector3 previous;
    byte reserved114[0x428 - 0x114];
    Vector3 current;
    byte reserved434[0x7fc - 0x434];
    bool updateRenderState;
};

struct ConVar
{
    byte reserved[0x6c];
    int value;
};

extern "C" ConVar* g_Interpolate_141F200D8;

FORCEINLINE void CopyPosition(Vector3& destination, const Vector3& source)
{
    destination.x = source.x;
    destination.y = source.y;
    destination.z = source.z;
}
}

// @decomp va=0x14061b700 symbol=UpdateInterpolationState_14061B700 status=cleaned name=UpdateInterpolationState subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateInterpolationState_14061B700(ClientEntity* entity, float time)
{
    InterpolationState* updateState = entity->updateState;
    updateState->time = time;
    CopyPosition(updateState->current, entity->current);

    if (g_Interpolate_141F200D8->value && entity->updateRenderState)
        CopyPosition(entity->renderState->current, entity->current);

    CopyPosition(entity->previous, entity->renderState->previous);
}
} // namespace src_u3

// --- Merged from ce1_invoke_entity_callback.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InvokeEntityCallback.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity;

struct ScriptArgument
{
    union
    {
        void* instance;
        const char* string;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

extern "C" void* g_ClientVM_14D4D9700;
extern "C" void* g_Callback_1417222E8;
extern "C" void* GetScriptInstance_1407D9330(ClientEntity*);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x1405f4c30 symbol=InvokeEntityCallback_1405F4C30 status=cleaned name=InvokeEntityCallback subsys=client_entities
extern "C" DECOMP_NOINLINE void InvokeEntityCallback_1405F4C30(ClientEntity* entity, const char* reason)
{
    void* callback = g_Callback_1417222E8;
    if (!callback)
        return;

    ScriptArgument reasonArgument;
    reasonArgument.flags = 0;
    reasonArgument.type = 0x22;
    reasonArgument.string = reason;

    ScriptArgument parameters[2];
    void* instance = entity ? GetScriptInstance_1407D9330(entity) : nullptr;
    parameters[0].flags = 0;
    parameters[0].type = 0x23;
    parameters[1] = reasonArgument;
    parameters[0].instance = instance;
    CallScript_141055BF0(g_ClientVM_14D4D9700, callback, parameters, 2, nullptr, nullptr);
}
} // namespace src_u4

// --- Merged from ce1_key_large.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::HudElementKeyInput.
// ---------------------------------------------------------------------------

namespace
{
struct ClientMode
{
    struct Methods
    {
        void* slots[28];
        int (*KeyInput)(ClientMode*, bool, int, const char*);
    }* methods;
    byte reserved[32];
    int inputDepth;
};
struct Variant
{
    union
    {
        u64 raw;
        float number;
        bool boolean;
        int integer;
    };
    unsigned data;
    u16 flags;
    u16 type;

    Variant() { type = 0; flags = 0; raw = 0; }
};
struct InputContext
{
    void* key;
    void* view;
    void* move;
    void* reserved;
};
extern "C" InputContext g_Contexts_1647B56A0[];
extern "C" size_t g_Depth_1647B57A0;
extern "C" void* g_VM_14D4D9700;
extern "C" void Call_141055BF0(void*, void*, Variant*, int, Variant*, void*);
extern "C" const char* TypeName_140716240(u16);
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE bool Invoke(void* function, int key)
{
    if (function)
    {
        Variant args[1];
        Variant result;
        args[0].integer = key;
        args[0].type = 5;
        Call_141055BF0(g_VM_14D4D9700, function, args, 1, &result, nullptr);
        if (result.type != 6)
            Warning_1408DDB70("HudInputContext: Expected return value type bool. Found %s", TypeName_140716240(result.type));
        else if (result.boolean)
            return true;
    }
    return false;
}
}

extern "C" ClientMode g_Fullscreen_141F29880;
extern "C" byte __ImageBase;

// @decomp va=0x1405cd6b0 symbol=HudElementKeyInput_1405CD6B0 status=cleaned name=ClientModeShared::HudElementKeyInput subsys=client_entities
extern "C" DECOMP_NOINLINE int HudElementKeyInput_1405CD6B0(ClientMode* mode, bool down, int code, const char* binding)
{
    if (&g_Fullscreen_141F29880 != mode &&
        !g_Fullscreen_141F29880.methods->KeyInput(&g_Fullscreen_141F29880, down, code, binding))
        return 0;
    if (mode->inputDepth <= 0)
        return 1;
    if (down && g_Depth_1647B57A0)
    {
        const int* keys = reinterpret_cast<const int*>(&__ImageBase + 0x28590E90);
        const InputContext* contexts = reinterpret_cast<const InputContext*>(&__ImageBase + 0x247B56A0);
        int key = keys[code];
        if (key >= 0 && Invoke(contexts[g_Depth_1647B57A0 - 1].key, key))
            return 0;
    }
    return 1;
}
} // namespace src_u5

// --- Merged from ce1_layout_large.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::Layout.
// ---------------------------------------------------------------------------

namespace
{
struct Viewport
{
    struct Methods
    {
        void* slots[47];
        void* (*Parent)(Viewport*);
    }* methods;
};
struct ClientMode
{
    struct Methods
    {
        void* slots[41];
        void (*LayoutGui)(ClientMode*, void*);
    }* methods;
    void* reserved;
    Viewport* viewport;
    u64 state;
    int width, height;
};
struct Panel
{
    struct Methods
    {
        void* slots[12];
        void (*GetSize)(Panel*, void*, int&, int&);
    }* methods;
};
struct Engine
{
    struct Methods
    {
        void* slots[187];
        bool (*IsActive)(Engine*);
    }* methods;
};
extern "C" Panel* g_Panel_14D40B358;
extern "C" Engine* g_Engine_14D40B3B0;
extern "C" void SetBounds_1404C3930(Viewport*, int, int, int, int);
}

// @decomp va=0x1405cdb40 symbol=Layout_1405CDB40 status=cleaned name=ClientModeShared::Layout subsys=client_entities
extern "C" DECOMP_NOINLINE void Layout_1405CDB40(ClientMode* mode, bool force)
{
    void* parent = mode->viewport->methods->Parent(mode->viewport);
    if (!parent)
        return;
    int width, height;
    g_Panel_14D40B358->methods->GetSize(g_Panel_14D40B358, parent, width, height);
    bool changed = width != mode->width || height != mode->height;
    bool skip = g_Engine_14D40B3B0 && !g_Engine_14D40B3B0->methods->IsActive(g_Engine_14D40B3B0);
    SetBounds_1404C3930(mode->viewport, 0, 0, width, height);
    if ((changed && !skip) || force)
        mode->methods->LayoutGui(mode, parent);
}
} // namespace src_u6

// --- Merged from ce1_list_large.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveEntry.
// ---------------------------------------------------------------------------

namespace
{
struct Node
{
    unsigned handle;
    byte data[14];
    u16 next;
};
struct List
{
    Node* nodes;
    byte storage[20];
    u16 freeHead;
};
struct Request
{
    int key;
    u16 index;
    float time;
};
struct Manager
{
    void* vtable;
    List list;
    byte reserved[16];
    Request* pending;
    byte padding[28];
    bool iterating;
};
struct Target
{
    struct Methods
    {
        void* slots[4];
        void (*SetIndex)(Target*, u16);
    }* methods;
};
struct Entity
{
    struct Methods
    {
        void* slots[7];
        Target* (*GetTarget)(Entity*);
    }* methods;
};
struct Registry
{
    struct Methods
    {
        void* slots[3];
        Entity* (*Find)(Registry*, const unsigned*);
    }* methods;
};
extern "C" Registry g_Registry_1421B3FA8;
extern "C" int Append_1406987A0(Request**);
extern "C" void Unlink_1406B66E0(List*, u16);
}

// @decomp va=0x1405d6b40 symbol=RemoveEntry_1405D6B40 status=cleaned name=RemoveEntry subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveEntry_1405D6B40(Manager* mgr, u16 index)
{
    if (index == 0xffff)
        return;
    if (mgr->iterating)
    {
        int i = Append_1406987A0(&mgr->pending);
        mgr->pending[i].key = -1;
        mgr->pending[i].index = index;
        mgr->pending[i].time = -1.0f;
        return;
    }
    List& list = mgr->list;
    unsigned handle = list.nodes[index].handle;
    Entity* entity = g_Registry_1421B3FA8.methods->Find(&g_Registry_1421B3FA8, &handle);
    if (entity)
    {
        Target* target = entity->methods->GetTarget(entity);
        if (target)
            target->methods->SetIndex(target, 0xffff);
    }
    Unlink_1406B66E0(&list, index);
    list.nodes[index].next = list.freeHead;
    list.freeHead = index;
}
} // namespace src_u7

// --- Merged from ce1_lookup_large.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CClassMap::Lookup.
// ---------------------------------------------------------------------------

namespace
{
struct ClassInfo
{
    void* factory;
    int size;
    char name[44];
};
struct Entry
{
    const char* key;
    ClassInfo value;
};
struct Links
{
    u16 left, right, parent, color;
};
struct Node
{
    Links links;
    Entry data;
};
struct Tree
{
    bool (*less)(const Entry&, const Entry&);
    Node* nodes;
    s64 capacity, grow;
    u16 root;
};
struct ClassMap
{
    void* vtable;
    Tree tree;
};
extern "C" Links* GetLinks_1406BAB90(Tree*, u16);
extern "C" ClassInfo g_Result_142865BD8;

static FORCEINLINE u16 Find(Tree& tree, const Entry& key)
{
    u16 i = tree.root;
    while (i != 0xffff)
    {
        if (tree.less(key, tree.nodes[i].data))
            i = GetLinks_1406BAB90(&tree, i)->left;
        else if (tree.less(tree.nodes[i].data, key))
            i = GetLinks_1406BAB90(&tree, i)->right;
        else
            break;
    }
    return i;
}
}

// @decomp va=0x1405c5200 symbol=Lookup_1405C5200 status=cleaned name=CClassMap::Lookup subsys=client_entities
extern "C" DECOMP_NOINLINE const char* Lookup_1405C5200(ClassMap* map, const char* name)
{
    if (name)
    {
        Entry key;
        key.value.name[0] = 0;
        key.value.factory = nullptr;
        key.value.size = -1;
        key.key = name;
        u16 i = Find(map->tree, key);
        if (i != 0xffff)
        {
            g_Result_142865BD8 = map->tree.nodes[i].data.value;
            return g_Result_142865BD8.name;
        }
    }
    return nullptr;
}
} // namespace src_u8

// --- Merged from ce1_model_available.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: IsModelAvailable, HasEngineModel.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    struct Methods
    {
        void* reserved[11];
        const void* (*GetModel)(ClientEntity*);
    }* methods;
    byte reserved08[0x40];
    const void* model;
    byte reserved50[0x401];
    bool modelReady;
};

struct ModelInfo
{
    struct Methods
    {
        void* reserved[16];
        bool (*CheckModel)(ModelInfo*, const void*);
    }* methods;
};

struct EngineClient
{
    struct Methods
    {
        void* reserved[26];
        bool (*CheckModel)(EngineClient*, const void*);
    }* methods;
};

extern "C" ModelInfo* g_ModelInfo_14D413E20;
extern "C" EngineClient* g_EngineClient_14D412780;
}

// @decomp va=0x14061a3e0 symbol=IsModelAvailable_14061A3E0 status=cleaned name=IsModelAvailable subsys=client_entities
extern "C" DECOMP_NOINLINE bool IsModelAvailable_14061A3E0(ClientEntity* entity)
{
    return g_ModelInfo_14D413E20->methods->CheckModel(g_ModelInfo_14D413E20, entity->model)
        || entity->modelReady;
}

// @decomp va=0x14061a590 symbol=HasEngineModel_14061A590 status=cleaned name=HasEngineModel subsys=client_entities
extern "C" DECOMP_NOINLINE int HasEngineModel_14061A590(ClientEntity* entity)
{
    const void* model = entity->methods->GetModel(entity);
    if (model && g_EngineClient_14D412780->methods->CheckModel(g_EngineClient_14D412780, model))
        return 1;
    return 0;
}
} // namespace src_u9

// --- Merged from ce1_move_large.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::MoveInput.
// ---------------------------------------------------------------------------

namespace
{
struct ClientMode
{
    byte reserved[40];
    int inputDepth;
};
struct Variant
{
    union
    {
        u64 raw;
        float number;
        bool boolean;
        int integer;
    };
    unsigned data;
    u16 flags;
    u16 type;

    Variant() { type = 0; flags = 0; raw = 0; }
};
struct InputContext
{
    void* key;
    void* view;
    void* move;
    void* reserved;
};
extern "C" InputContext g_Contexts_1647B56A0[];
extern "C" size_t g_Depth_1647B57A0;
extern "C" void* g_VM_14D4D9700;
extern "C" void Call_141055BF0(void*, void*, Variant*, int, Variant*, void*);
extern "C" const char* TypeName_140716240(u16);
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE bool Invoke(void* function, float x, float y)
{
    if (function)
    {
        Variant args[2];
        args[0].number = x;
        args[0].type = 1;
        args[1].number = y;
        args[1].type = 1;
        Variant result;
        Call_141055BF0(g_VM_14D4D9700, function, args, 2, &result, nullptr);
        if (result.type != 6)
            Warning_1408DDB70("HudInputContext: Expected return value type bool. Found %s", TypeName_140716240(result.type));
        else if (result.boolean)
            return true;
    }
    return false;
}
}

// @decomp va=0x1405cd890 symbol=MoveInput_1405CD890 status=cleaned name=ClientModeShared::MoveInput subsys=client_entities
extern "C" DECOMP_NOINLINE bool MoveInput_1405CD890(ClientMode* mode, float x, float y)
{
    if (mode->inputDepth > 0 && g_Depth_1647B57A0)
        return Invoke(g_Contexts_1647B56A0[g_Depth_1647B57A0 - 1].move, y, x);
    return false;
}
} // namespace src_u10

// --- Merged from ce1_parented_transform.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: SaveParentedTransform.
// ---------------------------------------------------------------------------

namespace
{
struct Vector3
{
    float x, y, z;
};

struct ClientEntity
{
    byte reserved[0x118];
    unsigned parent;
    byte reserved11C[0x18];
    Vector3 angles;
    byte reserved140[12];
    Vector3 origin;
    byte reserved158[0x4e4 - 0x158];
    Vector3 previousOrigin;
    Vector3 previousAngles;
    float previousTime;
    bool hasPreviousTransform;
};

struct EntitySlot
{
    ClientEntity* entity;
    unsigned serial;
    byte reserved[20];
};

struct Globals
{
    byte reserved[0x10];
    float time;
};

extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" Globals* g_Globals_14171F448;

FORCEINLINE void Copy(Vector3& to, const Vector3& from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
}

FORCEINLINE bool HasParent(unsigned handle)
{
    if (handle == 0xffffffff)
        return false;

    const EntitySlot& slot = g_EntitySlots_141F33F58[static_cast<u16>(handle)];
    return slot.serial == (handle >> 16) && slot.entity;
}
}

// @decomp va=0x14061aa40 symbol=SaveParentedTransform_14061AA40 status=cleaned name=SaveParentedTransform subsys=client_entities
extern "C" DECOMP_NOINLINE void SaveParentedTransform_14061AA40(ClientEntity* entity)
{
    if (HasParent(entity->parent))
    {
        Copy(entity->previousOrigin, entity->origin);
        Copy(entity->previousAngles, entity->angles);
        entity->previousTime = g_Globals_14171F448->time;
        entity->hasPreviousTransform = true;
    }
    else
    {
        entity->hasPreviousTransform = false;
    }
}
} // namespace src_u11

// --- Merged from ce1_pending_entities.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: QueuePendingEntity.
// ---------------------------------------------------------------------------

namespace
{
struct ClientNetworkable
{
    byte reserved[0x438];
    bool queued;
    byte reserved439[0x719 - 0x439];
    bool pending;
    byte reserved71A[0x9c4 - 0x71a];
    int queueIndex;
};

struct ClientEntity;

template<class T>
struct List
{
    T* items;
    s64 capacity, growth;
    int count;
};

extern "C" List<ClientEntity*> g_PendingEntities_164201428;
extern "C" CRITICAL_SECTION g_EntityChangeLock_16434FEB8;
extern "C" void GrowEntities_1406B65D0(List<ClientEntity*>*, s64);
extern "C" void UpdatePendingEntity_140A6E650(ClientEntity*);
}

// @decomp va=0x14061e8e0 symbol=QueuePendingEntity_14061E8E0 status=cleaned name=QueuePendingEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void QueuePendingEntity_14061E8E0(ClientNetworkable* networkable)
{
    if (!networkable->pending)
        return;

    EnterCriticalSection(&g_EntityChangeLock_16434FEB8);
    auto* entity = reinterpret_cast<ClientEntity*>(reinterpret_cast<byte*>(networkable) - 0x18);
    if (networkable->queueIndex < 0)
    {
        const int index = g_PendingEntities_164201428.count;
        const s64 growth = s64(index + 1) - g_PendingEntities_164201428.capacity;
        if (growth > 0)
            GrowEntities_1406B65D0(&g_PendingEntities_164201428, growth);
        ++g_PendingEntities_164201428.count;
        g_PendingEntities_164201428.items[index] = entity;
        networkable->queueIndex = index;
    }
    networkable->pending = false;
    networkable->queued = true;
    UpdatePendingEntity_140A6E650(entity);
    LeaveCriticalSection(&g_EntityChangeLock_16434FEB8);
}
} // namespace src_u12

// --- Merged from ce1_pose_value.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetPoseValue.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};

struct ClientAnimating
{
    byte reserved[0x10];
    Renderable renderable;
    byte reserved18[0xf34 - 0x18];
    float pose[24];
    byte reservedF94[0x10e0 - 0xf94];
    void* studioHeader;
};

extern "C" void InitStudioHeader_1407CA870(ClientAnimating*);
extern "C" float GetPoseValue_1401D4920(void*, int, float);

FORCEINLINE void EnsureStudioHeader(ClientAnimating* entity)
{
    if (!entity->studioHeader && entity->renderable.methods->GetModel(&entity->renderable))
        InitStudioHeader_1407CA870(entity);
}
}

// @decomp va=0x1405fa3c0 symbol=GetPoseValue_1405FA3C0 status=cleaned name=GetPoseValue subsys=client_entities
extern "C" DECOMP_NOINLINE float GetPoseValue_1405FA3C0(ClientAnimating* entity, int index)
{
    EnsureStudioHeader(entity);
    if (entity->studioHeader && index >= 0)
        return GetPoseValue_1401D4920(entity->studioHeader, index, entity->pose[index]);
    return 0.0f;
}
} // namespace src_u13

// --- Merged from ce1_post_render_particles.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::PostRender.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleEffect
{
    byte reserved[0xb0];
    u32 flags;
};
struct ParticleEntry
{
    ParticleEffect* effect;
    u16 previous;
    u16 next;
    byte reserved[4];
};
struct ParticleManager
{
    byte reserved[0x70];
    ParticleEntry* entries;
    byte reserved78[0x10];
    u16 first;
};
extern "C" ParticleManager* ParticleMgr_Get();
}

// @decomp va=0x1405cce80 symbol=ClientModePostRender_1405CCE80 status=cleaned name=ClientModeShared::PostRender subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientModePostRender_1405CCE80(void*)
{
    ParticleManager* manager = ParticleMgr_Get();
    for (u16 index = manager->first; index != 0xffff; index = manager->entries[index].next)
    {
        ParticleEffect* effect = manager->entries[index].effect;
        u32 flags = effect->flags;
        flags = (flags & 0x20) ? (flags | 0x40) : (flags & ~0x40);
        effect->flags = flags & ~0x800;
    }
}
} // namespace src_u14

// --- Merged from ce1_precache_large.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_WeaponX::SetWeaponName.
// ---------------------------------------------------------------------------

namespace
{
struct Weapon
{
    byte data[0x16a0];
    int nameIndex;
};
struct Entity
{
    struct Methods
    {
        void* slots[26];
        void (*Precache)(Entity*);
        void* reserved[166];
        Weapon* (*GetWeapon)(Entity*);
    }* methods;
};
struct Factory
{
    struct Methods
    {
        void* slots[3];
        Entity* (*Create)(Factory*, const char*);
    }* methods;
};
struct WeaponNames
{
    struct Methods
    {
        void* slots[9];
        int (*Find)(WeaponNames*, const char*);
    }* methods;
};
extern "C" int g_Precaching_14D4138EC;
extern "C" WeaponNames* g_Names_14D415010;
extern "C" Factory* GetClassMap_1405C4DE0();
extern "C" void Warning_1408DDB70(const char*, ...);
extern "C" void Remove_1406207F0(Entity*);
}

// @decomp va=0x1405c37e0 symbol=PrecacheWeapon_1405C37E0 status=cleaned name=C_WeaponX::SetWeaponName subsys=client_entities
extern "C" DECOMP_NOINLINE bool PrecacheWeapon_1405C37E0(const char* name)
{
    ++g_Precaching_14D4138EC;
    Factory* factory = GetClassMap_1405C4DE0();
    Entity* entity = factory->methods->Create(factory, "weaponx");
    --g_Precaching_14D4138EC;
    if (!entity)
        return false;
    Weapon* weapon = entity->methods->GetWeapon(entity);
    weapon->nameIndex = g_Names_14D415010->methods->Find(g_Names_14D415010, name);
    if (weapon->nameIndex == 0xffff)
        Warning_1408DDB70("Client script tried to precache weapon %s, which was not precached on the server. Make sure it is precached (PrecacheWeapon()) on the server.", name);
    entity->methods->Precache(entity);
    Remove_1406207F0(entity);
    return true;
}
} // namespace src_u15

// --- Merged from ce1_refresh_combat_attachments.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RefreshCombatAttachments.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[0x58 / 8];
        void* (*GetModel)(Renderable*);
        void* reserved60[(0xd0 - 0x60) / 8];
        int (*LookupAttachment)(Renderable*, const char*);
    }* methods;
};

struct CombatEntity
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*UsesDirectAttachments)(CombatEntity*);
        void* reserved4C0[(0x598 - 0x4c0) / 8];
        bool (*HasScriptAttachments)(CombatEntity*);
    }* methods;
    byte reserved08[8];
    Renderable renderable;
    byte reserved18[0xe78 - 0x18];
    int propGun;
    int propGunAlt;
    byte reserved0E80[0x10e0 - 0xe80];
    void* studioHeader;
    byte reserved10E8[0x173c - 0x10e8];
    int muzzleFlash;
    int muzzleFlash2;
    int rifleHolster;
    int sidearmHolster;
    int antiTitanHolster;
    byte reserved1750[0x1a34 - 0x1750];
    int scriptIndex;
};

struct AttachmentScript
{
    byte reserved[0x95c];
    bool useDefaultHolsters;
    byte tail[0x1ac8 - 0x95d];
};

extern "C" void OnModelChanged_1405FC7D0(CombatEntity*);
extern "C" void InitStudioHeader_1407CA870(CombatEntity*);
extern "C" AttachmentScript* g_AttachmentScripts_16570C5C0;

FORCEINLINE int Lookup(Renderable& renderable, const char* name)
{
    return renderable.methods->LookupAttachment(&renderable, name);
}
}

// @decomp va=0x1406026a0 symbol=RefreshCombatAttachments_1406026A0 status=cleaned name=RefreshCombatAttachments subsys=client_entities
extern "C" DECOMP_NOINLINE void RefreshCombatAttachments_1406026A0(CombatEntity* entity)
{
    OnModelChanged_1405FC7D0(entity);
    if (!entity->studioHeader && entity->renderable.methods->GetModel(&entity->renderable))
        InitStudioHeader_1407CA870(entity);

    if (entity->studioHeader)
    {
        bool direct = entity->methods->UsesDirectAttachments(entity);
        bool script = entity->methods->HasScriptAttachments(entity);
        if (direct || (script &&
            g_AttachmentScripts_16570C5C0[(entity->methods->HasScriptAttachments(entity) ? entity : nullptr)->scriptIndex].useDefaultHolsters != direct))
        {
            entity->rifleHolster = Lookup(entity->renderable, "RIFLE_HOLSTER");
            entity->sidearmHolster = Lookup(entity->renderable, "SIDEARM_HOLSTER");
            entity->antiTitanHolster = Lookup(entity->renderable, "ANTI_TITAN_HOLSTER");
        }

        if (direct || script)
        {
            int muzzleFlash = Lookup(entity->renderable, "muzzle_flash");
            if (muzzleFlash == 0)
                muzzleFlash = -1;
            entity->muzzleFlash = muzzleFlash;
            if (muzzleFlash != -1)
            {
                int muzzleFlash2 = Lookup(entity->renderable, "muzzle_flash2");
                if (muzzleFlash2 == 0)
                    muzzleFlash2 = -1;
                entity->muzzleFlash2 = muzzleFlash2;
            }
        }

        entity->propGun = Lookup(entity->renderable, "PROPGUN");
        entity->propGunAlt = Lookup(entity->renderable, "PROPGUN_ALT");
    }
    else
    {
        entity->propGun = -1;
        entity->propGunAlt = -1;
    }
}
} // namespace src_u16

// --- Merged from ce1_register_interface.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RegisterEntityInterface.
// ---------------------------------------------------------------------------

namespace
{
struct EntityInterface
{
    byte reserved[0x7ac];
    int handle;
};

struct EntityCore
{
    byte header[0x10];
};

struct Entity : EntityCore, EntityInterface {};

struct Registry
{
    struct Methods
    {
        int (*Add)(Registry*, EntityInterface*);
    }* methods;
};

extern "C" Registry g_Registry_1417406D0;
}

// @decomp va=0x140617aa0 symbol=RegisterEntityInterface_140617AA0 status=cleaned name=RegisterEntityInterface subsys=client_entities
extern "C" DECOMP_NOINLINE void RegisterEntityInterface_140617AA0(EntityInterface* entity)
{
    int* handle = &entity->handle;
    if (*handle == -1)
    {
        auto* base = reinterpret_cast<Entity*>(reinterpret_cast<byte*>(entity) - sizeof(EntityCore));
        EntityInterface* object = static_cast<EntityInterface*>(base);
        *handle = g_Registry_1417406D0.methods->Add(&g_Registry_1417406D0, object);
    }
}
} // namespace src_u17

// --- Merged from ce1_reset_client_entity.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ResetClientEntityState.
// ---------------------------------------------------------------------------

namespace
{
struct RenderSlot
{
    byte reserved[3];
    byte partition;
    byte reserved04[12];
};

struct Globals
{
    byte reserved[0x10];
    float currentTime;
    byte reserved14[0x2c];
    int frame;
};

struct ClientEntity
{
    byte reserved00[8];
    int handle;
    byte reserved0C[0x2c];
    int entityIndex;
    byte reserved3C[0x14];
    u16 shadowIndex;
    byte shadowFlags;
    byte partition;
    byte reserved54[4];
    u32 flags;
    byte reserved5C[0x34];
    bool visible;
    byte reserved91[0x441 - 0x91];
    byte drawState;
    byte reserved442[0x460 - 0x442];
    ClientEntity* owner;
    void* stateData[3];
    u32 state;
    byte stateByte;
    byte stateParts[2];
    byte reserved487[8];
    byte interpolationParts[2];
    byte reserved491[3];
    bool useInterpolation;
    byte reserved495[7];
    int updateCount;
    void* interpolationData[3];
    float bounds[6];
    u32 interpolationFlags;
    byte reserved4D4[0x501 - 0x4d4];
    byte updateReady;
    byte updateNeeded;
    byte reserved503[0x742 - 0x503];
    u16 renderIndex;
    byte reserved744[8];
    int initializedFrame;
    byte reserved750[0x7bc - 0x750];
    int changeHandle;
    u16 occlusionIndex;
    byte reserved7C2[0x8c0 - 0x7c2];
    int physicsHandle;
};

extern "C" Globals* g_Globals_14171F448;
extern "C" volatile float g_InitialBounds_167215060[3];
extern "C" RenderSlot g_RenderSlots_1643F2B60[];
extern "C" byte g_RenderPartitions_1643F2B63[][16];
extern "C" void RemoveRenderable_1405C8870(ClientEntity*, u16);
extern "C" u16 AllocateRenderSlot_1405C86D0();
extern "C" void UpdateRenderSlot_1405C5430(RenderSlot*, int, float, float);
}

// @decomp va=0x140616e80 symbol=ResetClientEntityState_140616E80 status=cleaned name=ResetClientEntityState subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetClientEntityState_140616E80(ClientEntity* entity)
{
    constexpr u16 invalidIndex = 0xffff;
    entity->physicsHandle = -1;
    entity->handle = -1;
    entity->occlusionIndex = invalidIndex;
    entity->changeHandle = -1;
    entity->visible = true;
    entity->entityIndex = -1;
    entity->owner = entity;
    entity->stateData[0] = nullptr;
    entity->stateData[1] = nullptr;
    entity->stateData[2] = nullptr;
    entity->updateCount = 0;
    entity->stateParts[0] = 0;
    entity->stateParts[1] = 0;
    entity->state = 0;
    entity->stateByte = 0;
    entity->useInterpolation = false;
    entity->bounds[0] = g_InitialBounds_167215060[0];
    entity->bounds[1] = g_InitialBounds_167215060[1];
    entity->bounds[2] = g_InitialBounds_167215060[2];
    entity->bounds[3] = g_InitialBounds_167215060[0];
    entity->bounds[4] = g_InitialBounds_167215060[1];
    entity->bounds[5] = g_InitialBounds_167215060[2];
    _ReadWriteBarrier();
    entity->interpolationData[0] = nullptr;
    entity->interpolationData[1] = nullptr;
    entity->interpolationData[2] = nullptr;
    entity->interpolationFlags = 0;
    entity->interpolationParts[0] = 0;
    entity->interpolationParts[1] = 0;

    const u16 renderIndex = entity->renderIndex;
    if (renderIndex != 0xfffd)
    {
        if (renderIndex != invalidIndex)
            RemoveRenderable_1405C8870(entity, renderIndex);
        entity->renderIndex = invalidIndex;
        entity->renderIndex = AllocateRenderSlot_1405C86D0();
    }

    entity->shadowIndex = invalidIndex;
    entity->shadowFlags = 0xff;
    if (entity->partition != 0xff)
    {
        const auto index = entity->renderIndex;
        entity->partition = 0xff;
        g_RenderPartitions_1643F2B63[index][0] = 0xff;
    }

    Globals* globals = g_Globals_14171F448;
    if (entity->drawState)
    {
        RenderSlot& slot = g_RenderSlots_1643F2B60[entity->renderIndex];
        const float time = globals->currentTime;
        entity->drawState = 0;
        UpdateRenderSlot_1405C5430(&slot, 0, time, 0.0f);
    }
    entity->flags &= ~0x01000000u;
    entity->initializedFrame = globals->frame;
    entity->updateReady = 1;
    entity->updateNeeded = 1;
}
} // namespace src_u18

// --- Merged from ce1_sequence_index.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ResolveSequenceIndex.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* methods;
};

struct ClientAnimating
{
    byte reserved[0x10];
    Renderable renderable;
    byte reserved18[0xf34 - 0x18];
    float pose[24];
    byte reservedF94[0x10e0 - 0xf94];
    void* studioHeader;
};

union SequenceCount
{
    s64 raw;
    int limit;
};

extern "C" void InitStudioHeader_1407CA870(ClientAnimating*);
extern "C" int GetSequenceIndex_140B41910(void*, int, int, int*);

FORCEINLINE void EnsureStudioHeader(ClientAnimating* entity)
{
    if (!entity->studioHeader && entity->renderable.methods->GetModel(&entity->renderable))
        InitStudioHeader_1407CA870(entity);
}
}


// @decomp va=0x1405f9d40 symbol=ResolveSequenceIndex_1405F9D40 status=cleaned name=ResolveSequenceIndex subsys=client_entities
extern "C" DECOMP_NOINLINE int ResolveSequenceIndex_1405F9D40(ClientAnimating* entity, int group, int sequence, SequenceCount count)
{
    EnsureStudioHeader(entity);
    if (!entity->studioHeader)
        return -1;

    int& limit = count.limit;
    limit = 1;
    int index = GetSequenceIndex_140B41910(entity->studioHeader, group, sequence, &limit);
    if (limit != 1)
        index = -1;
    return index;
}
} // namespace src_u19

// --- Merged from ce1_shadow_projection_bounds.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CClientShadowMgr::vfunc_23 (GetShadowProjectionBounds).
// ---------------------------------------------------------------------------

namespace
{
struct Vector
{
    float x, y, z;
};
struct Matrix
{
    float elements[16];
};
struct Shadow
{
    byte reserved[0x70];
    Matrix worldToTexture;
    byte reservedB0[0x90];
};
struct ShadowManager
{
    byte reserved[0x1d0];
    Shadow* shadows;
};
extern "C" bool InvertMatrix_140431B00(const Matrix*, Matrix*);
extern "C" void ProjectVector_140432E10(const Matrix*, const Vector*, Vector*);

FORCEINLINE float Minimum(float first, float second)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(first), _mm_set_ss(second)));
}

FORCEINLINE float Maximum(float first, float second)
{
    return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(first), _mm_set_ss(second)));
}

FORCEINLINE void ExtendBounds(Vector& minimum, Vector& maximum, const Vector& point)
{
    minimum.x = Minimum(minimum.x, point.x);
    minimum.y = Minimum(minimum.y, point.y);
    minimum.z = Minimum(minimum.z, point.z);
    maximum.x = Maximum(maximum.x, point.x);
    maximum.y = Maximum(maximum.y, point.y);
    maximum.z = Maximum(maximum.z, point.z);
}
}

// @decomp va=0x1405d1370 symbol=GetShadowProjectionBounds_1405D1370 status=cleaned name=CClientShadowMgr::vfunc_23 subsys=client_entities
extern "C" DECOMP_NOINLINE void GetShadowProjectionBounds_1405D1370(ShadowManager* manager, u16 id,
                                                                     Vector* minimum, Vector* maximum)
{
    Matrix inverse;
    struct
    {
        alignas(16) Vector worldPoint;
        alignas(16) Vector corner;
    } points;
    auto& worldPoint = points.worldPoint;
    auto& corner = points.corner;
    InvertMatrix_140431B00(&manager->shadows[id].worldToTexture, &inverse);
    minimum->x = FLT_MAX;
    minimum->y = FLT_MAX;
    minimum->z = FLT_MAX;
    maximum->x = -FLT_MAX;
    maximum->y = -FLT_MAX;
    maximum->z = -FLT_MAX;

    worldPoint.x = 0;
    worldPoint.y = 0;
    worldPoint.z = 0;
    ProjectVector_140432E10(&inverse, &worldPoint, &corner);
    ExtendBounds(*minimum, *maximum, corner);

    corner.x = 0;
    corner.y = 0;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 0;
    corner.y = 1;
    corner.z = 0;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 0;
    corner.z = 0;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 0;
    corner.y = 1;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 0;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 1;
    corner.z = 0;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
    corner.x = 1;
    corner.y = 1;
    corner.z = 1;
    ProjectVector_140432E10(&inverse, &corner, &worldPoint);
    ExtendBounds(*minimum, *maximum, worldPoint);
}
} // namespace src_u20

// --- Merged from ce1_stop_think.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DisableAmbientThink, C_ClientRagdoll::vfunc_123 (StopRagdollThink).
// ---------------------------------------------------------------------------

namespace
{
template <class Entity>
struct ThinkMethods
{
    void* slots[116];
    void (*SetNextThink)(Entity*, float);
};

struct AmbientEntity
{
    ThinkMethods<AmbientEntity>* methods;
    byte reserved[0xa04 - 8];
    bool thinkEnabled;
};

struct ClientRagdoll
{
    ThinkMethods<ClientRagdoll>* methods;
    byte reserved[0x1321 - 8];
    bool fading;
};

constexpr float kThinkNever = -1293.0f;
}

// @decomp va=0x1405e2c90 symbol=DisableAmbientThink_1405E2C90 status=cleaned name=DisableAmbientThink subsys=client_entities
extern "C" DECOMP_NOINLINE void DisableAmbientThink_1405E2C90(AmbientEntity* entity, bool enabled)
{
    auto* methods = entity->methods;
    entity->thinkEnabled = enabled;
    methods->SetNextThink(entity, kThinkNever);
}

// @decomp va=0x1405eb0d0 symbol=StopRagdollThink_1405EB0D0 status=cleaned name=C_ClientRagdoll::vfunc_123 subsys=client_entities
extern "C" DECOMP_NOINLINE void StopRagdollThink_1405EB0D0(ClientRagdoll* entity)
{
    auto* methods = entity->methods;
    entity->fading = true;
    methods->SetNextThink(entity, kThinkNever);
}
} // namespace src_u21

// --- Merged from ce1_view_large.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::ViewInput.
// ---------------------------------------------------------------------------

namespace
{
struct ClientMode
{
    byte reserved[40];
    int inputDepth;
};
struct Variant
{
    union
    {
        u64 raw;
        float number;
        bool boolean;
        int integer;
    };
    unsigned data;
    u16 flags;
    u16 type;

    Variant() { type = 0; flags = 0; raw = 0; }
};
struct InputContext
{
    void* key;
    void* view;
    void* move;
    void* reserved;
};
extern "C" InputContext g_Contexts_1647B56A0[];
extern "C" size_t g_Depth_1647B57A0;
extern "C" void* g_VM_14D4D9700;
extern "C" void Call_141055BF0(void*, void*, Variant*, int, Variant*, void*);
extern "C" const char* TypeName_140716240(u16);
extern "C" void Warning_1408DDB70(const char*, ...);

static FORCEINLINE bool Invoke(void* function, float x, float y)
{
    if (function)
    {
        Variant args[2];
        args[0].number = x;
        args[0].type = 1;
        args[1].number = y;
        args[1].type = 1;
        Variant result;
        Call_141055BF0(g_VM_14D4D9700, function, args, 2, &result, nullptr);
        if (result.type != 6)
            Warning_1408DDB70("HudInputContext: Expected return value type bool. Found %s", TypeName_140716240(result.type));
        else if (result.boolean)
            return true;
    }
    return false;
}
}

// @decomp va=0x1405cd7d0 symbol=ViewInput_1405CD7D0 status=cleaned name=ClientModeShared::ViewInput subsys=client_entities
extern "C" DECOMP_NOINLINE bool ViewInput_1405CD7D0(ClientMode* mode, float x, float y)
{
    if (mode->inputDepth > 0 && g_Depth_1647B57A0)
        return Invoke(g_Contexts_1647B56A0[g_Depth_1647B57A0 - 1].view, x, -y);
    return false;
}
} // namespace src_u22

// --- Merged from ce2_ability_bindings_large.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: AbilityBinding_getKey, AbilityBinding_getDisplayName.
// ---------------------------------------------------------------------------

struct AbilityBindings;
struct AbilityBindingsVTable
{
    void* reserved[53];
    const char* (*getKey)(AbilityBindings*, int, int, int);
    const char* (*getDisplayName)(AbilityBindings*, int, int, int);
    int (*getCount)(AbilityBindings*);
};
struct AbilityBindings
{
    AbilityBindingsVTable* vtable;
};

extern "C" AbilityBindings g_bindings_1422D0710;
extern "C" void ScriptError_1408DDB70(const char*, ...);

// @decomp va=0x14067b680 symbol=AbilityBinding_getKey status=cleaned name=AbilityBinding_getKey subsys=client_entities
extern "C" const char* AbilityBinding_getKey(void*, int index, int type)
{
    AbilityBindings* bindings = &g_bindings_1422D0710;
    if (index < 0 || index >= bindings->vtable->getCount(bindings))
    {
        ScriptError_1408DDB70("Invalid ability binding index %d", index);
        return "";
    }
    if (type < 0 || type > 1)
    {
        ScriptError_1408DDB70("Invalid key bind type.");
        return "";
    }
    return bindings->vtable->getKey(bindings, 0, index, type);
}

// @decomp va=0x14067b720 symbol=AbilityBinding_getDisplayName status=cleaned name=AbilityBinding_getDisplayName subsys=client_entities
extern "C" const char* AbilityBinding_getDisplayName(void*, int index, int type)
{
    AbilityBindings* bindings = &g_bindings_1422D0710;
    if (index < 0 || index >= bindings->vtable->getCount(bindings))
    {
        ScriptError_1408DDB70("Invalid ability binding index %d", index);
        return "";
    }
    if (type < 0 || type > 1)
    {
        ScriptError_1408DDB70("Invalid key bind type.");
        return "";
    }
    return bindings->vtable->getDisplayName(bindings, 0, index, type);
}
} // namespace src_u23
