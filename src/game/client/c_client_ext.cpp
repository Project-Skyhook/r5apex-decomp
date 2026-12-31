// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include "tier1/utl_tree_ops.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include "game/shared/script_class_registration.h"

// --- Merged from ce1_activate_viewport.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: FullscreenViewport::vfunc_277 (ActivateViewport).
// ---------------------------------------------------------------------------

namespace
{
struct ViewportHeader
{
    byte reserved[0x2d0];
};

struct ViewportInterface
{
    byte reserved[0x7a];
    bool active;
};

struct Viewport : ViewportHeader, ViewportInterface {};

extern "C" ViewportInterface* g_ActiveViewport_1693EF490;
extern "C" ViewportInterface* g_LastViewport_1693EF480;
}

// @decomp va=0x1405ce1d0 symbol=ActivateViewport_1405CE1D0 status=cleaned name=FullscreenViewport::vfunc_277 subsys=client_entities
extern "C" DECOMP_NOINLINE void ActivateViewport_1405CE1D0(Viewport* viewport)
{
    g_ActiveViewport_1693EF490 = static_cast<ViewportInterface*>(viewport);
    viewport->active = true;
    g_LastViewport_1693EF480 = &static_cast<ViewportInterface&>(*viewport);
}
} // namespace src_u0

// --- Merged from ce1_add_binding_listener.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CKeyBindingListenerMgr::AddListenerForBinding.
// ---------------------------------------------------------------------------

namespace
{
using Tree = UtlTree::CUtlRBTree<int, 56>;
using Links = UtlTree::RBNode<int, 56>;

struct ListenerList
{
    void** entries;
    s64 capacity, growth;
    int count;
};

struct Binding
{
    const char* name;
    ListenerList listeners;
};

struct KeyBindingListenerManager
{
    void** methods;
    ListenerList listeners[310];
    Tree namedBindings;
};

struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" Links* TreeLinks_1406BA860_W8(Tree*, int);
extern "C" char* CopyString_1401B3310(const char*);
extern "C" int NewTreeNode_1406BA540(Tree*);
extern "C" void CUtlRBTree32_38_InsertRebalance_6bc330(Tree*, int);
extern "C" void UtlVec8_AddMultipleToTail(ListenerList*, int);

FORCEINLINE void InitializeBinding(Binding& binding, const char* name)
{
    binding.listeners.growth = 0;
    binding.listeners.count = 0;
    binding.name = name;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&binding.listeners.entries), _mm_setzero_si128());
}

FORCEINLINE Binding& NodeBinding(Tree& tree, int index)
{
    return *reinterpret_cast<Binding*>(tree.m_pElements[index].m_pad);
}

FORCEINLINE int FindBinding(Tree& tree, const Binding& value)
{
    int index = tree.m_Root;
    while (index != -1)
    {
        if (tree.m_LessFunc(&value, &NodeBinding(tree, index)))
            index = TreeLinks_1406BA860_W8(&tree, index)->m_Left;
        else if (tree.m_LessFunc(&NodeBinding(tree, index), &value))
            index = TreeLinks_1406BA860_W8(&tree, index)->m_Right;
        else
            break;
    }
    return index;
}

FORCEINLINE void FreeEntries(ListenerList& list)
{
    void** entries = list.entries;
    if (entries)
    {
        Allocator* allocator = g_pMemAlloc;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            entries = list.entries;
            g_pMemAlloc = allocator;
        }
        allocator->methods->Free(allocator, entries);
        list.entries = nullptr;
    }
    list.capacity = 0;
}

FORCEINLINE void Destroy(ListenerList& list)
{
    list.count = 0;
    if (list.growth >= 0)
    {
        FreeEntries(list);
        if (list.growth >= 0)
            FreeEntries(list);
    }
}

FORCEINLINE int FindListener(const ListenerList& list, int count, const void* listener)
{
    if (count <= 0)
        return -1;
    int index = 0;
    void** entries = list.entries;
    for (s64 offset = 0; offset < count; ++index, ++offset, ++entries)
    {
        if (*entries == listener)
            return index;
    }
    return -1;
}
}

// @decomp va=0x1406b3300 symbol=InsertNamedBinding_1406B3300 status=cleaned name=CKeyBindingListenerMgr::InsertNamedBinding subsys=client_entities
extern "C" DECOMP_NOINLINE int InsertNamedBinding_1406B3300(Tree* tree, const Binding& key)
{
    int index = tree->m_Root;
    int parent = -1;
    bool left = false;
    while (index != -1)
    {
        parent = index;
        bool less = tree->m_LessFunc(&key, tree->m_pElements[index].m_pad);
        auto* links = TreeLinks_1406BA860_W8(tree, index);
        if (less)
        {
            index = links->m_Left;
            left = true;
        }
        else
        {
            index = links->m_Right;
            left = false;
        }
    }

    int inserted = NewTreeNode_1406BA540(tree);
    auto& node = tree->m_pElements[inserted];
    node.m_Parent = parent;
    node.m_Left = -1;
    node.m_Right = -1;
    node.m_Tag = 0;
    if (parent != -1)
    {
        Links* owner = &tree->m_pElements[parent];
        if (left)
            owner->m_Left = inserted;
        else
            owner->m_Right = inserted;
    }
    else
        tree->m_Root = inserted;

    CUtlRBTree32_38_InsertRebalance_6bc330(tree, inserted);
    ++tree->m_NumElements;
    auto* value = reinterpret_cast<Binding*>(tree->m_pElements[inserted].m_pad);
    value->name = key.name;
    auto& items = value->listeners;
    items.entries = nullptr;
    items.capacity = 0;
    items.growth = 0;
    items.count = 0;

    const int count = key.listeners.count;
    void* const* data = key.listeners.entries;
    _ReadBarrier();
    items.count = 0;
    if (count)
    {
        UtlVec8_AddMultipleToTail(&items, count);
        const s64 tail = items.count - count;
        if (tail > 0 && count > 0)
            memmove(items.entries + count, items.entries, tail * sizeof(void*));
        for (int i = 0; i < count; ++i)
            items.entries[i] = data[i];
    }
    return inserted;
}

// @decomp va=0x1405c10f0 symbol=AddListenerForBinding_1405C10F0 status=cleaned name=CKeyBindingListenerMgr::AddListenerForBinding subsys=client_entities
extern "C" DECOMP_NOINLINE void AddListenerForBinding_1405C10F0(KeyBindingListenerManager* manager, void* listener, const char* name)
{
    int index = -1;
    if (name)
    {
        Binding key;
        key.listeners.growth = 0;
        key.listeners.count = 0;
        key.name = name;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.listeners.entries), _mm_setzero_si128());
        index = FindBinding(manager->namedBindings, key);
        Destroy(key.listeners);
    }

    if (index == -1)
    {
        const char* copied = CopyString_1401B3310(name);
        Binding key;
        key.listeners.growth = 0;
        key.listeners.count = 0;
        key.name = copied;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&key.listeners.entries), _mm_setzero_si128());
        index = InsertNamedBinding_1406B3300(&manager->namedBindings, key);
        Destroy(key.listeners);
    }

    const s64 offset = s64(index) * sizeof(Links);
    auto* entry = reinterpret_cast<byte*>(manager->namedBindings.m_pElements) + offset;
    auto& list = reinterpret_cast<Binding*>(entry + 16)->listeners;
    const int count = list.count;
    if (FindListener(list, count, listener) == -1)
    {
        UtlVec8_AddMultipleToTail(&list, 1);
        list.entries[count] = listener;
    }
}
} // namespace src_u1

// --- Merged from ce1_ambient_update.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: C_AmbientGeneric::vfunc_9 (UpdateAmbientSound).
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity;
struct ClientNetworkable;
extern "C" bool IsAmbientSoundReady_1405E2AA0(ClientEntity*);
extern "C" void UpdateNetworkable_14061B960(ClientNetworkable*, int, float, float);
}

// @decomp va=0x1405e2bd0 symbol=UpdateAmbientSound_1405E2BD0 status=cleaned name=C_AmbientGeneric::vfunc_9 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateAmbientSound_1405E2BD0(ClientNetworkable* networkable, int updateType,
                                                             float oldTime, float newTime)
{
    if (updateType != 2 || IsAmbientSoundReady_1405E2AA0(
            reinterpret_cast<ClientEntity*>(reinterpret_cast<byte*>(networkable) - 0x18)))
        UpdateNetworkable_14061B960(networkable, updateType, oldTime, newTime);
}
} // namespace src_u2

// --- Merged from ce1_animating_model_reset.cpp ---
namespace src_u3 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ResetAnimatingModel.
// ---------------------------------------------------------------------------

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        const void* (*GetModel)(Renderable*);
    }* methods;
};
struct ClientAnimating
{
    byte reserved[0x10];
    Renderable renderable;
    byte reserved18[0xe44 - 0x18];
    int modelIndex;
    byte reservedE48[0xef8 - 0xe48];
    bool initialized;
    byte reservedEF9[0x1088 - 0xef9];
    void* animationState;
    byte reserved1090[0x10e0 - 0x1090];
    void* studioHeader;
};
extern "C" void DestroyStudioHeader_1405EBE90(void*);
extern "C" void DestroyAnimationState_1405EBF70(void*);
extern "C" void InitStudioHeader_1407CA870(ClientAnimating*);
extern "C" void RebuildModelState_1406ED380(ClientAnimating*);
}

// @decomp va=0x1405ec360 symbol=ResetAnimatingModel_1405EC360 status=cleaned name=ResetAnimatingModel subsys=client_entities
extern "C" DECOMP_NOINLINE void ResetAnimatingModel_1405EC360(ClientAnimating* entity)
{
    if (entity->studioHeader)
    {
        DestroyStudioHeader_1405EBE90(entity->studioHeader);
        entity->studioHeader = nullptr;
    }

    entity->initialized = false;
    if (entity->animationState)
    {
        DestroyAnimationState_1405EBF70(entity->animationState);
        entity->animationState = nullptr;
    }

    entity->modelIndex = -1;
    if (entity->renderable.methods->GetModel(&entity->renderable))
    {
        InitStudioHeader_1407CA870(entity);
        RebuildModelState_1406ED380(entity);
    }
}
} // namespace src_u3

// --- Merged from ce1_bind_view.cpp ---
namespace src_u4 {
// ---------------------------------------------------------------------------
// Source Engine client entities: BindCurrentView.
// ---------------------------------------------------------------------------

namespace
{
struct CommandArgs
{
    int unused;
    int count;
    byte reserved[0x418 - 8];
    const char* key;
};

struct Vector3
{
    float x, y, z;
};

struct EngineClient
{
    struct Methods
    {
        void* reserved[23];
        void (*Execute)(EngineClient*, const char*);
    }* methods;
};

extern "C" void GetViewPosition_1405D6590(Vector3*, Vector3*);
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" EngineClient* g_Engine_14D415040;
}

// @decomp va=0x1405d6700 symbol=BindCurrentView_1405D6700 status=cleaned name=BindCurrentView subsys=client_entities
extern "C" DECOMP_NOINLINE void BindCurrentView_1405D6700(const CommandArgs* args)
{
    Vector3 position, angles;
    GetViewPosition_1405D6590(&position, &angles);
    const char* key = "";
    if (args->count > 1)
        key = args->key;
    char command[256];
    Format_14047CBE0(command, sizeof(command), "bind %s \"setpos %f %f %f;setang %f %f %f\"\n",
        key, position.x, position.y, position.z, angles.x, angles.y, angles.z);
    g_Engine_14D415040->methods->Execute(g_Engine_14D415040, command);
}
} // namespace src_u4

// --- Merged from ce1_blend_lookup.cpp ---
namespace src_u5 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetBlend.
// ---------------------------------------------------------------------------

namespace
{
struct BlendEnvelope
{
    float startValue;
    float targetValue;
    float startTime;
    float endTime;
};

struct ClientEntity
{
    byte reserved[0xb98];
    BlendEnvelope original;
    bool overriding;
    BlendEnvelope override;
};

struct Globals
{
    byte reserved[0x10];
    float currentTime;
};

extern "C" Globals* g_Globals_14171F448;
FORCEINLINE float EvaluateBlend(const BlendEnvelope& envelope, float time)
{
    const float fraction = (time - envelope.startTime) / (envelope.endTime - envelope.startTime);
    const __m128 clampedLow = _mm_max_ss(_mm_set_ss(fraction), _mm_setzero_ps());
    const float t = _mm_cvtss_f32(_mm_min_ss(clampedLow, _mm_set_ss(1.0f)));
    return envelope.startValue + t * (envelope.targetValue - envelope.startValue);
}
}

// @decomp va=0x1405f1510 symbol=GetBlend_1405F1510 status=cleaned name=GetBlend subsys=client_entities
extern "C" DECOMP_NOINLINE float GetBlend_1405F1510(const ClientEntity* entity)
{
    const float time = g_Globals_14171F448->currentTime;
    if (entity->overriding)
        return EvaluateBlend(entity->override, time);
    return EvaluateBlend(entity->original, time);
}
} // namespace src_u5

// --- Merged from ce1_bone_states.cpp ---
namespace src_u6 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InvalidateBoneStates.
// ---------------------------------------------------------------------------

namespace
{
struct BoneState
{
    byte reserved[0x48];
    unsigned flags;
    byte reserved4C[4];
};

struct BoneStates
{
    BoneState* entries;
    byte reserved[0x10];
    int count;
    byte reserved1C[4];
};

struct ClientAnimating
{
    byte reserved[0x1098];
    BoneStates boneStates[2];
    bool active;
};
}

// @decomp va=0x1405ee630 symbol=InvalidateBoneStates_1405EE630 status=cleaned name=InvalidateBoneStates subsys=client_entities
extern "C" DECOMP_NOINLINE void InvalidateBoneStates_1405EE630(ClientAnimating* entity)
{
    entity->active = false;
    for (int i = 0; i < entity->boneStates[0].count; ++i)
        entity->boneStates[0].entries[i].flags |= 0x7fffffff;
    for (int i = 0; i < entity->boneStates[1].count; ++i)
        entity->boneStates[1].entries[i].flags |= 0x7fffffff;
}
} // namespace src_u6

// --- Merged from ce1_callback_notice.cpp ---
namespace src_u7 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHLClient::vfunc_155 (ClientCallback155).
// ---------------------------------------------------------------------------

namespace
{
struct ScriptArgument
{
    union
    {
        u64 raw;
        int integer;
        const char* string;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

struct ClientNotification
{
    int code;
    int reserved;
    volatile int kind;
    char text[20];
    s64 identifier;
};

extern "C" void* volatile g_UIVM_14D4151F0;
extern "C" void* g_Callback155_1417203A8;
extern "C" ptrdiff_t Format_14047CBE0(char*, size_t, const char*, ...);
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);
}

// @decomp va=0x1405c35b0 symbol=ClientCallback155_1405C35B0 status=cleaned name=CHLClient::vfunc_155 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback155_1405C35B0(void*, const ClientNotification* notification)
{
    void* callback = g_Callback155_1417203A8;
    if (!callback)
        return;

    char id[32];
    Format_14047CBE0(id, sizeof(id), "%lld", notification->identifier);
    const int kind = notification->kind;
    void* vm = g_UIVM_14D4151F0;
    ScriptArgument arguments[4];
    arguments[0].raw = 0;
    arguments[0].integer = kind;
    arguments[1].raw = 0;
    arguments[1].integer = notification->code;
    arguments[2].string = id;
    arguments[3].string = notification->text;
    arguments[0].flags = 0;
    arguments[0].type = 5;
    arguments[1].flags = 0;
    arguments[1].type = 5;
    arguments[2].flags = 0;
    arguments[2].type = 0x22;
    arguments[3].flags = 0;
    arguments[3].type = 0x22;
    CallScript_141055BF0(vm, callback, arguments, 4, nullptr, nullptr);
}
} // namespace src_u7

// --- Merged from ce1_class_size.cpp ---
namespace src_u8 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CClassMap::GetClassSize.
// ---------------------------------------------------------------------------

namespace
{
struct ClassEntry
{
    void* (*create)();
    int size;
    char name[60];
};

struct ClassEntryStorage
{
    byte reserved[16];
    ClassEntry entries[1];
};

struct ClassMap
{
    byte reserved00[16];
    ClassEntryStorage* storage;
    byte reserved18[0x12];
    u16 count;
};
}

// @decomp va=0x1405c53b0 symbol=GetClassSize_1405C53B0 status=cleaned name=CClassMap::GetClassSize subsys=client_entities
extern "C" DECOMP_NOINLINE int GetClassSize_1405C53B0(const ClassMap* map, const char* name)
{
    for (ptrdiff_t i = 0; i < map->count; ++i)
    {
        const ClassEntry* entry = &map->storage->entries[static_cast<u16>(i)];
        if (entry && strcmp(entry->name, name) == 0)
            return entry->size;
    }
    return -1;
}
} // namespace src_u8

// --- Merged from ce1_clear_shadow_resources.cpp ---
namespace src_u9 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClearShadowResources.
// ---------------------------------------------------------------------------

namespace
{
struct ShadowTexture
{
    struct Methods
    {
        void* reserved[13];
        void (*Release)(ShadowTexture*);
        void* reserved70;
        void (*ChangeReferences)(ShadowTexture*, int);
        void* reserved80[14];
        void (*DeleteIfUnused)(ShadowTexture*);
    }* methods;
};

struct ShadowEntry
{
    byte reserved[0xc];
    unsigned flags;
    byte reserved10[0x10];
    int firstIndex;
    int activeCount;
    int secondIndex;
    byte reserved2C[0x132 - 0x2c];
    uint16 next;
    byte reserved134[0x140 - 0x134];
};

struct ClientShadowManager
{
    void** methods;
    int handle;
    byte reserved0C[0xc];
    ShadowTexture* primary[16];
    uint16 slots[16];
    ShadowTexture* secondary[32];
    ShadowTexture* depth;
    ShadowTexture* color;
    ShadowTexture* extra;
    ShadowEntry* entries;
    byte reserved1D8[0x10];
    uint16 first;
    byte reserved1EA[0x16];
    byte dirtyBits[0x80];
};

extern "C" void* g_MaterialSystem_14D40B378;
extern "C" void* FillBytes_14119FFD0(void*, int, size_t);
extern "C" void ReleaseShadowHandle_140745210(int);

FORCEINLINE void ReleaseTexture(ShadowTexture*& material, void*& materialSystem, int change = -1)
{
    if (material && materialSystem)
    {
        material->methods->ChangeReferences(material, change);
        material->methods->DeleteIfUnused(material);
        materialSystem = g_MaterialSystem_14D40B378;
        material = nullptr;
    }
}
}


// @decomp va=0x1405cfb90 symbol=ClearShadowResources_1405CFB90 status=cleaned name=ClearShadowResources subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearShadowResources_1405CFB90(ClientShadowManager* manager)
{
    for (uint16 index = manager->first; index != 0xffff; index = manager->entries[index].next)
    {
        ShadowEntry& entry = manager->entries[index];
        entry.flags |= 3;
        entry.secondIndex = -1;
        entry.firstIndex = -1;
        entry.activeCount = 0;
    }
    FillBytes_14119FFD0(manager->dirtyBits, 0, sizeof(manager->dirtyBits));
    if (manager->extra)
    {
        manager->extra->methods->Release(manager->extra);
        manager->extra = nullptr;
    }
    if (manager->handle != -1)
    {
        ReleaseShadowHandle_140745210(manager->handle);
        manager->handle = -1;
    }

    void* materialSystem = g_MaterialSystem_14D40B378;
    auto** secondary = manager->secondary + 1;
    auto* slot = manager->slots;
    size_t remaining = 16;
    auto** primary = manager->primary;
    do
    {
        ReleaseTexture(*primary, materialSystem);
        *slot = 0xffff;
        ReleaseTexture(secondary[-1], materialSystem);
        ReleaseTexture(secondary[0], materialSystem);
        ++primary;
        ++slot;
        secondary += 2;
    } while (--remaining);
    ReleaseTexture(manager->depth, materialSystem, int(remaining) - 1);
    ReleaseTexture(manager->color, materialSystem);
}
} // namespace src_u9

// --- Merged from ce1_client_callbacks.cpp ---
namespace src_u10 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHLClient::vfunc_152, CHLClient::vfunc_153, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct ScriptArgument
{
    union
    {
        u64 raw;
        int integer;
    };
    unsigned data;
    u16 flags;
    u16 type;
};

extern "C" void* g_UIVM_14D4151F0;
extern "C" void* g_Callback152_1417202A8;
extern "C" void* g_Callback153_1417202E8;
extern "C" void* g_Callback154_141720308;
extern "C" void CallScript_141055BF0(void*, void*, ScriptArgument*, int, void*, void*);

FORCEINLINE void Invoke(void* callback, int value)
{
    if (callback)
    {
        ScriptArgument argument;
        argument.raw = 0;
        argument.flags = 0;
        argument.type = 5;
        argument.integer = value;
        CallScript_141055BF0(g_UIVM_14D4151F0, callback, &argument, 1, nullptr, nullptr);
    }
}

}

// @decomp va=0x1405c34c0 symbol=ClientCallback152_1405C34C0 status=cleaned name=CHLClient::vfunc_152 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback152_1405C34C0(void*, int value)
{
    Invoke(g_Callback152_1417202A8, value);
}

// @decomp va=0x1405c3510 symbol=ClientCallback153_1405C3510 status=cleaned name=CHLClient::vfunc_153 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback153_1405C3510(void*, int value)
{
    Invoke(g_Callback153_1417202E8, value);
}

// @decomp va=0x1405c3560 symbol=ClientCallback154_1405C3560 status=cleaned name=CHLClient::vfunc_154 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClientCallback154_1405C3560(void*, int value)
{
    Invoke(g_Callback154_141720308, value);
}
} // namespace src_u10

// --- Merged from ce1_client_tracking.cpp ---
namespace src_u11 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveTrackedEntity.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    byte reserved[0x9dc];
    int listIndex;
};

extern "C" ClientEntity** g_TrackedEntities_164201428;
extern "C" int g_TrackedCount_164201440;
}

// @decomp va=0x140616820 symbol=RemoveTrackedEntity_140616820 status=cleaned name=RemoveTrackedEntity subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveTrackedEntity_140616820(ClientEntity* entity)
{
    if (g_TrackedCount_164201440 > 0)
    {
        const int last = g_TrackedCount_164201440 - 1;
        if (entity->listIndex != last)
            g_TrackedEntities_164201428[entity->listIndex] = g_TrackedEntities_164201428[last];
        --g_TrackedCount_164201440;
    }

    if (entity->listIndex < g_TrackedCount_164201440)
        g_TrackedEntities_164201428[entity->listIndex]->listIndex = entity->listIndex;
    entity->listIndex = -1;
}
} // namespace src_u11

// --- Merged from ce1_collision_mask.cpp ---
namespace src_u12 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetCollisionMask.
// ---------------------------------------------------------------------------

namespace
{
struct ClientEntity
{
    struct Methods
    {
        void* slots[152];
        bool (*UsesHitboxes)(ClientEntity*);
    }* methods;
};

extern "C" bool HasSpecialCollision_1405F5580(ClientEntity*);
}

// @decomp va=0x1405dd820 symbol=GetCollisionMask_1405DD820 status=cleaned name=GetCollisionMask subsys=client_entities
extern "C" DECOMP_NOINLINE unsigned GetCollisionMask_1405DD820(ClientEntity* entity)
{
    if (!HasSpecialCollision_1405F5580(entity))
        return entity->methods->UsesHitboxes(entity) ? 0x0222400b : 0x0202400b;
    return 0x0200420b;
}
} // namespace src_u12

// --- Merged from ce1_combat_large.cpp ---
namespace src_u13 {
// ---------------------------------------------------------------------------
// Source Engine client entities: InitCombatCharacter.
// ---------------------------------------------------------------------------

namespace
{
using Method = void (*)();
struct C_BaseCombatCharacter
{
    Method* vtable;
    byte reserved08[8];
    Method* interfaces[4];
    byte reserved30[0x742 - 0x30];
    u16 index;
    byte reserved744[0x804 - 0x744];
    float distance;
    byte reserved808[0x9e8 - 0x808];
    u64 flags;
    byte reserved9F0[0x1688 - 0x9f0];
    volatile int activeWeapon;
    byte reserved168C[0x16b0 - 0x168c];
    Method* volatile inventory;
    int weapons[18];
    int reserved1700;
    int selected[4];
    byte reserved1714[8];
    bool changing;
    int owner;
    byte reserved1724[12];
    int previous[3];
    byte reserved173C[8];
    u32 pending[3];
    byte state;
    byte mode;
    float times[3];
    byte reserved1760[8];
    int equipment[3];
    int reserved1774;
    int slots[5];
};

struct LODInfo
{
    float distance;
    byte reserved[12];
};
extern "C" LODInfo g_LOD_1643F2B64[];
extern "C" void InitOverlay_1405FCD60(C_BaseCombatCharacter*);
extern "C" Method g_VTable_1413DE0D0[];
extern "C" Method g_VTable_1413DEFC0[];
extern "C" Method g_VTable_1413EA108[];
extern "C" Method g_VTable_1413DD298[];
extern "C" Method g_VTable_1413DDFA0[];
extern "C" Method g_VTable_1413E2988[];
}

// @decomp va=0x140602440 symbol=InitCombatCharacter_140602440 status=cleaned name=InitCombatCharacter subsys=client_entities
extern "C" DECOMP_NOINLINE C_BaseCombatCharacter* InitCombatCharacter_140602440(C_BaseCombatCharacter* self)
{
    InitOverlay_1405FCD60(self);
    self->vtable = g_VTable_1413DE0D0;
    self->interfaces[0] = g_VTable_1413DEFC0;
    self->interfaces[1] = g_VTable_1413EA108;
    self->interfaces[2] = g_VTable_1413DD298;
    self->interfaces[3] = g_VTable_1413DDFA0;
    self->activeWeapon = -1;
    self->inventory = g_VTable_1413E2988;
    self->weapons[0] = -1;
    self->weapons[1] = -1;
    self->weapons[2] = -1;
    self->weapons[3] = -1;
    self->weapons[4] = -1;
    self->weapons[5] = -1;
    self->weapons[6] = -1;
    self->weapons[7] = -1;
    self->weapons[8] = -1;
    self->weapons[9] = -1;
    self->weapons[10] = -1;
    self->weapons[11] = -1;
    self->weapons[12] = -1;
    self->weapons[13] = -1;
    self->weapons[14] = -1;
    self->weapons[15] = -1;
    self->weapons[16] = -1;
    self->weapons[17] = -1;
    self->selected[0] = -1;
    self->selected[1] = -1;
    self->selected[2] = -1;
    self->selected[3] = -1;
    self->owner = -1;
    self->previous[0] = -1;
    self->previous[1] = -1;
    self->previous[2] = -1;
    self->equipment[0] = -1;
    self->equipment[1] = -1;
    self->equipment[2] = -1;
    self->slots[0] = -1;
    self->slots[1] = -1;
    self->slots[2] = -1;
    self->slots[3] = -1;
    self->slots[4] = -1;
    LODInfo& lod = g_LOD_1643F2B64[self->index];
    _ReadWriteBarrier();
    self->pending[0] = UINT32_MAX;
    self->pending[1] = UINT32_MAX;
    self->pending[2] = UINT32_MAX;
    self->state = 1;
    self->mode = 3;
    self->times[0] = -1000.0f;
    self->times[1] = -1000.0f;
    self->times[2] = -1000.0f;
    self->changing = false;
    self->distance = 1000000.0f;
    lod.distance = 1000000.0f;
    self->flags = 1;
    return self;
}
} // namespace src_u13

// --- Merged from ce1_destroy_leaf_system.cpp ---
namespace src_u14 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyClientLeafSystem.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct Storage
{
    void* items;
    s64 capacity;
    s64 growth;
    int count;
};
struct LeafSystem
{
    void** methods;
    Storage mainStorage;
    byte reserved28[0x126c48 - 0x28];
    byte pairList[0x12acd0 - 0x126c48];
    Storage entryStorage;
    byte reserved12ACF0[0x12ad18 - 0x12acf0];
    Storage pendingStorage;
    byte pool[12];
    int outstandingBlocks;
};

extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void (*g_Report_14D40E7E8)(const char*, ...);
extern "C" void PurgePool_140479530(void*);
extern "C" void PurgePairList_1405C6AB0(void*);
extern "C" void DestroyClientGameSystem_14083B410(void*);
extern "C" void* g_LeafSystemVTable_1413DD418[];
extern "C" void* g_ClientFrameSystemVTable_1413DB128[];
extern "C" void* g_ClientGameSystemVTable_1413EA028[];

FORCEINLINE void PurgeStorage(Storage& storage)
{
    void* items = storage.items;
    if (items)
    {
        Allocator* allocator = g_pMemAlloc;
        if (!allocator)
        {
            allocator = CreateGlobalMemAlloc();
            items = storage.items;
            g_pMemAlloc = allocator;
        }
        allocator->methods->Free(allocator, items);
        storage.items = nullptr;
    }
    storage.capacity = 0;
}

FORCEINLINE void DestroyStorage(Storage& storage)
{
    storage.count = 0;
    if (storage.growth >= 0)
    {
        PurgeStorage(storage);
        _ReadWriteBarrier();
        if (storage.growth >= 0)
            PurgeStorage(storage);
    }
}
}

// @decomp va=0x1405c6bb0 symbol=DestroyClientLeafSystem_1405C6BB0 status=cleaned name=DestroyClientLeafSystem subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientLeafSystem_1405C6BB0(LeafSystem* leafSystem)
{
    leafSystem->methods = g_LeafSystemVTable_1413DD418;
    _ReadWriteBarrier();
    if (leafSystem->outstandingBlocks > 0 && g_Report_14D40E7E8)
        g_Report_14D40E7E8("Memory leak: mempool blocks left in memory: %d\n", leafSystem->outstandingBlocks);
    PurgePool_140479530(leafSystem->pool);
    DestroyStorage(leafSystem->pendingStorage);
    DestroyStorage(leafSystem->entryStorage);
    PurgePairList_1405C6AB0(leafSystem->pairList);
    DestroyStorage(leafSystem->mainStorage);
    leafSystem->methods = g_ClientFrameSystemVTable_1413DB128;
    DestroyClientGameSystem_14083B410(leafSystem);
    leafSystem->methods = g_ClientGameSystemVTable_1413EA028;
    DestroyClientGameSystem_14083B410(leafSystem);
}
} // namespace src_u14

// --- Merged from ce1_destroy_shadow_manager.cpp ---
namespace src_u15 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DestroyClientShadowManager.
// ---------------------------------------------------------------------------

namespace
{
struct Allocator
{
    struct Methods
    {
        void* reserved[5];
        void (*Free)(Allocator*, void*);
    }* methods;
};
struct ShadowTexture
{
    struct Methods
    {
        void* reserved[15];
        void (*ChangeReferences)(ShadowTexture*, int);
        void* reserved80[14];
        void (*DeleteIfUnused)(ShadowTexture*);
    }* methods;
};
struct VectorStorage
{
    void* data;
    s64 capacity;
    s64 growSize;
};
struct ClientShadowManager
{
    void** methods;
    byte reserved08[8];
    ShadowTexture* fallback;
    ShadowTexture* primary[16];
    byte reserved98[0x20];
    ShadowTexture* secondary[32];
    ShadowTexture* depth;
    ShadowTexture* color;
    byte reserved1C8[8];
    VectorStorage updates;
};
extern "C" Allocator* g_pMemAlloc;
extern "C" Allocator* CreateGlobalMemAlloc();
extern "C" void* g_MaterialSystem_14D40B378;
extern "C" void* g_ClientGameSystemVTable_1413EA028[];
extern "C" void ClearUpdates_1406B3480(VectorStorage*);
extern "C" void DestroyClientGameSystem_14083B410(ClientShadowManager*);

FORCEINLINE void ReleaseTexture(ShadowTexture*& material, int change = -1)
{
    if (material && g_MaterialSystem_14D40B378)
    {
        material->methods->ChangeReferences(material, change);
        material->methods->DeleteIfUnused(material);
        material = nullptr;
    }
}
}

// @decomp va=0x1405cf100 symbol=DestroyClientShadowManager_1405CF100 status=cleaned name=DestroyClientShadowManager subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyClientShadowManager_1405CF100(ClientShadowManager* owner)
{
    VectorStorage& storage = owner->updates;
    ClearUpdates_1406B3480(&storage);
    if (storage.growSize >= 0)
    {
        void* data = storage.data;
        if (data)
        {
            Allocator* allocator = g_pMemAlloc;
            if (!allocator)
            {
                allocator = CreateGlobalMemAlloc();
                data = storage.data;
                g_pMemAlloc = allocator;
            }
            allocator->methods->Free(allocator, data);
            storage.data = nullptr;
        }
        storage.capacity = 0;
    }

    ReleaseTexture(owner->color);
    ReleaseTexture(owner->depth);
    s64 remaining = 32;
    ShadowTexture** material = owner->secondary + remaining;
    do
    {
        --material;
        --remaining;
        ReleaseTexture(*material);
    } while (remaining);

    remaining = 16;
    material = owner->primary + remaining;
    do
    {
        --material;
        --remaining;
        ReleaseTexture(*material);
    } while (remaining);

    ReleaseTexture(owner->fallback, static_cast<int>(remaining) - 1);
    owner->methods = g_ClientGameSystemVTable_1413EA028;
    DestroyClientGameSystem_14083B410(owner);
}
} // namespace src_u15

// --- Merged from ce1_detach_particles.cpp ---
namespace src_u16 {
// ---------------------------------------------------------------------------
// Source Engine client entities: DetachEntityEffects.
// ---------------------------------------------------------------------------

namespace
{
struct ParticleCollection
{
    byte reserved[0x7a0];
    byte flags;
    byte reserved7A1[15];
    int attachment;
};

struct EffectEntry
{
    byte reserved[0x20];
    ParticleCollection* particles;
};

struct EffectList
{
    EffectEntry* entries;
    byte reserved[0x10];
    int count;
};

struct ClientEntity
{
    byte reserved[0x818];
    EffectList effects;
};

extern "C" void RemoveEffect_14090D200(EffectList*, int);
extern "C" void StopParticleEmission_140B18DF0(ParticleCollection*, bool, bool, bool, bool);
}

// @decomp va=0x14061e690 symbol=DetachEntityEffects_14061E690 status=cleaned name=DetachEntityEffects subsys=client_entities
extern "C" DECOMP_NOINLINE void DetachEntityEffects_14061E690(ClientEntity* entity)
{
    for (int i = entity->effects.count - 1; i >= 0; --i)
    {
        ParticleCollection* particles = entity->effects.entries[i].particles;
        RemoveEffect_14090D200(&entity->effects, i);
        particles->attachment = -1;
        StopParticleEmission_140B18DF0(particles, false, true, false, false);
        particles->flags |= 0x20;
    }
}
} // namespace src_u16

// --- Merged from ce1_dispatch_client.cpp ---
namespace src_u17 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CHLClient::vfunc_142 (DispatchClientMessage).
// ---------------------------------------------------------------------------

namespace
{
struct Context;
struct Message;

struct EngineClient
{
    struct Methods
    {
        void* reserved[158];
        bool (*SkipDispatch)(EngineClient*);
    }* methods;
};

struct ConVar
{
    byte reserved[0x6c];
    int value;
};

extern "C" EngineClient* g_Engine_14D415040;
extern "C" ConVar* g_DispatchTracing_1422C9508;
extern "C" bool ProcessMessage_1406F4AA0(Context*, Message*, unsigned);
extern "C" void TraceMessage_1406F4460(Message*, int, Context*);
}

// @decomp va=0x1405c31e0 symbol=DispatchClientMessage_1405C31E0 status=cleaned name=CHLClient::vfunc_142 subsys=client_entities
extern "C" DECOMP_NOINLINE bool DispatchClientMessage_1405C31E0(void*, Context* context, Message* message, unsigned type)
{
    if (g_Engine_14D415040->methods->SkipDispatch(g_Engine_14D415040))
        return true;

    const int trace = g_DispatchTracing_1422C9508->value;
    type = ProcessMessage_1406F4AA0(context, message, type);
    if (trace)
        TraceMessage_1406F4460(message, 0, context);
    return type != 0;
}
} // namespace src_u17

// --- Merged from ce1_draw_local.cpp ---
namespace src_u18 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::ShouldDrawLocalPlayer.
// ---------------------------------------------------------------------------

namespace
{
struct ClientPlayer
{
    byte reserved[0x38];
    int index;
};

struct EngineClient
{
    struct Methods
    {
        void* slots[18];
        bool (*IsLocalPlayer)(EngineClient*, int);
    }* methods;
};

extern "C" EngineClient* g_EngineClient_14D412780;
extern "C" bool ShouldDrawPlayer_140674A50(ClientPlayer*);
}

// @decomp va=0x1405cce40 symbol=ShouldDrawLocalPlayer_1405CCE40 status=cleaned name=ClientModeShared::ShouldDrawLocalPlayer subsys=client_entities
extern "C" DECOMP_NOINLINE bool ShouldDrawLocalPlayer_1405CCE40(void*, ClientPlayer* player)
{
    EngineClient* engine = g_EngineClient_14D412780;
    if (engine->methods->IsLocalPlayer(engine, player->index))
    {
        if (!ShouldDrawPlayer_140674A50(player))
            return false;
    }
    return true;
}
} // namespace src_u18

// --- Merged from ce1_effect_list.cpp ---
namespace src_u19 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CEffectsList::vfunc_1, CEffectsList::vfunc_3, and 1 more.
// ---------------------------------------------------------------------------

namespace
{
struct Effect
{
    struct Methods
    {
        void (*Destroy)(Effect*, unsigned);
        void (*Update)(Effect*, void*, float);
        void* reserved;
        bool (*Active)(Effect*);
        void (*Cleanup)(Effect*);
    }* methods;
};

struct EffectsList
{
    void* vtable;
    int count;
    Effect* effects[1024];
};
}

// @decomp va=0x1405d3120 symbol=AddEffect_1405D3120 status=cleaned name=CEffectsList::vfunc_1 subsys=client_entities
extern "C" DECOMP_NOINLINE void AddEffect_1405D3120(EffectsList* list, Effect* effect)
{
    if (effect && list->count < 1024)
    {
        list->effects[list->count] = effect;
        ++list->count;
    }
}


// @decomp va=0x1405d3210 symbol=ClearEffects_1405D3210 status=cleaned name=CEffectsList::vfunc_3 subsys=client_entities
extern "C" DECOMP_NOINLINE void ClearEffects_1405D3210(EffectsList* list)
{
    int i = list->count - 1;
    if (i < 0)
        return;

    uintptr_t entryAddress = reinterpret_cast<uintptr_t>(list->effects + i);
    for (; i >= 0; --i, entryAddress -= sizeof(Effect*))
    {
        auto* entry = reinterpret_cast<Effect**>(entryAddress);
        Effect* effect = *entry;
        if (effect && i < list->count && i >= 0)
        {
            const int tail = --list->count;
            if (tail > 0 && i != tail)
                *entry = list->effects[tail];

            effect->methods->Cleanup(effect);
            effect->methods->Destroy(effect, 1);
        }
    }
}

// @decomp va=0x1405d3140 symbol=UpdateEffects_1405D3140 status=cleaned name=CEffectsList::vfunc_2 subsys=client_entities
extern "C" DECOMP_NOINLINE void UpdateEffects_1405D3140(EffectsList* list, void* context, float delta)
{
    for (int i = list->count - 1; i >= 0; --i)
    {
        Effect* effect = list->effects[i];
        if (effect)
        {
            effect->methods->Update(effect, context, delta);
            if (!effect->methods->Active(effect) && i < list->count && i >= 0)
            {
                effect = list->effects[i];
                const int tail = --list->count;
                if (tail > 0 && i != tail)
                    list->effects[i] = list->effects[tail];

                effect->methods->Cleanup(effect);
                effect->methods->Destroy(effect, 1);
            }
        }
    }
}
} // namespace src_u19

// --- Merged from ce1_enable_root_panel.cpp ---
namespace src_u20 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::EnableWithRootPanel.
// ---------------------------------------------------------------------------

namespace
{
struct Panel
{
    struct Methods
    {
        void* slots00[15];
        void (*RequestFocus)(Panel*, int);
        void* slots80[22];
        void (*SetVisible)(Panel*, bool);
        void* slots138[9];
        void (*SetParent)(Panel*, Panel*);
        void* slots188[19];
        void (*SetViewportScheme)(Panel*, int);
        void* slots228[72];
        void (*SetKeyboardInputEnabled)(Panel*, bool);
        void* slots470[3];
        bool (*IsKeyboardInputEnabled)(Panel*);
    }* methods;
};
struct Surface
{
    struct Methods
    {
        void* reserved[67];
        void (*SetSurfaceScheme)(Surface*, int);
    }* methods;
};
struct ClientMode
{
    struct Methods
    {
        void* reserved[8];
        void (*Layout)(ClientMode*, bool);
    }* methods;
    byte reserved08[8];
    Panel* viewport;
    byte reserved18[4];
    int scheme;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1405cda70 symbol=EnableWithRootPanel_1405CDA70 status=cleaned name=ClientModeShared::EnableWithRootPanel subsys=client_entities
extern "C" DECOMP_NOINLINE void EnableWithRootPanel_1405CDA70(ClientMode* clientMode, Panel* root)
{
    if (root)
        clientMode->viewport->methods->SetParent(clientMode->viewport, root);

    clientMode->viewport->methods->SetKeyboardInputEnabled(clientMode->viewport, true);
    clientMode->viewport->methods->SetViewportScheme(clientMode->viewport, clientMode->scheme);
    g_Surface_14D40B3B0->methods->SetSurfaceScheme(g_Surface_14D40B3B0, clientMode->scheme);
    clientMode->viewport->methods->SetVisible(clientMode->viewport, true);
    if (clientMode->viewport->methods->IsKeyboardInputEnabled(clientMode->viewport))
        clientMode->viewport->methods->RequestFocus(clientMode->viewport, 0);
    clientMode->methods->Layout(clientMode, false);
}
} // namespace src_u20

// --- Merged from ce1_entity_large.cpp ---
namespace src_u21 {
// ---------------------------------------------------------------------------
// Source Engine client entities: Script_RegisterClientEntityClassFuncs.
// ---------------------------------------------------------------------------

namespace
{
using namespace ScriptClasses;
using Method = void (*)();
struct MemberFunction
{
    Method method;
    intptr_t offset;
    int adjustment;
};

static FORCEINLINE MemberFunction MakeMethod(Method target)
{
    return {target, 0, 0};
}

static FORCEINLINE MemberFunction CopyMethod(const MemberFunction& method)
{
    return method;
}

using Binder = void (*)(Entry*, void*, MemberFunction);

extern "C" int Append_140697E40(Entry** list);
extern "C" Descriptor g_Class_141F30CF0;
extern "C" bool g_Registered_16A295FE9;
extern "C" void Bind_140317360(Entry*, void*, MemberFunction);
extern "C" void Bind_1406981B0(Entry*, void*, MemberFunction);
extern "C" void Bind_140698220(Entry*, void*, MemberFunction);
extern "C" void Bind_140698290(Entry*, void*, MemberFunction);
extern "C" void Bind_140698300(Entry*, void*, MemberFunction);
extern "C" void Bind_140698D50(Entry*, void*, MemberFunction);
extern "C" void Bind_140698E30(Entry*, void*, MemberFunction);
extern "C" void Bind_140698EA0(Entry*, void*, MemberFunction);
extern "C" void Bind_1406993D0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699440(Entry*, void*, MemberFunction);
extern "C" void Bind_1406997E0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699C90(Entry*, void*, MemberFunction);
extern "C" void Bind_140699DA0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699E40(Entry*, void*, MemberFunction);
extern "C" void Bind_140699EB0(Entry*, void*, MemberFunction);
extern "C" void Bind_140699F20(Entry*, void*, MemberFunction);
extern "C" void Bind_140699FE0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A050(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A0C0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A160(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A2E0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A3B0(Entry*, void*, MemberFunction);
extern "C" void Bind_14069A750(Entry*, void*, MemberFunction);
extern "C" void Method_140611990();
extern "C" void Method_1406166B0();
extern "C" void Method_140616720();
extern "C" void Method_140616790();
extern "C" void Method_140617AE0();
extern "C" void Method_140619BF0();
extern "C" void Method_140619C70();
extern "C" void Method_140619CB0();
extern "C" void Method_140619CC0();
extern "C" void Method_140619CD0();
extern "C" void Method_140619DB0();
extern "C" void Method_140619DD0();
extern "C" void Method_140619DE0();
extern "C" void Method_140621D00();
extern "C" void Method_140623A30();
extern "C" void Method_1406247D0();
extern "C" void Method_140624850();
extern "C" void Method_1406249F0();
extern "C" void Method_140624A70();
extern "C" void Method_140624AF0();
extern "C" void Method_140624BA0();
extern "C" void Method_1406253D0();
extern "C" void Method_140699D00();
extern "C" void Method_140699D50();
extern "C" void Method_140699F90();
extern "C" void Method_14069A5C0();
extern "C" void Method_14069A610();
extern "C" void Method_14069A660();
extern "C" void Method_14069A6B0();
extern "C" void Method_14069A700();
extern "C" void Method_1406A68D0();
extern "C" void Method_1406A6930();
extern "C" void Method_1406A69A0();
extern "C" void Method_1406A6A60();
extern "C" void Method_1406A6B20();
extern "C" void Method_1406A6BE0();
extern "C" void Method_1406A6C50();
extern "C" void Method_1406A6CB0();
extern "C" void Method_1406A6D30();
extern "C" void Method_1406A6D80();
extern "C" void Method_1406A6E00();
extern "C" void Method_1406A6E50();
extern "C" void Method_1406A6EA0();
extern "C" void Method_1406A6F00();
extern "C" void Method_1406A6F60();
extern "C" void Method_1406A6FC0();
extern "C" void Method_1406A7030();
extern "C" void Method_1406A7080();
extern "C" void Method_1406A70D0();
extern "C" void Method_1406A7140();
extern "C" void Method_1406A71B0();
extern "C" void Method_1406A7220();
extern "C" void Method_1406A72D0();
extern "C" void Method_1406A7330();
extern "C" void Method_1406A7390();
extern "C" void Method_1406A7460();
extern "C" void Method_1406A7530();
extern "C" void Method_1406A7590();
extern "C" void Method_1406A75F0();
extern "C" void Method_1406A7650();
extern "C" void Method_1406A7700();
extern "C" void Method_1406A77B0();
extern "C" void Method_1406A7860();
extern "C" void Method_1406A78B0();
extern "C" void Method_1406A7900();
extern "C" void Method_1406A7AA0();
extern "C" void Method_1406A7B10();
extern "C" void Method_1406A7BD0();
extern "C" void Method_1406A7C30();
extern "C" void Method_1406A7C80();
extern "C" void Method_1406A7CD0();
extern "C" void Method_1406A7DA0();
extern "C" void Method_1406A7E70();
extern "C" void Method_1406A7F40();
extern "C" void Method_1406A8010();
extern "C" void Method_1406A8060();
extern "C" void Method_1406A80B0();
extern "C" void Method_1406A8130();
extern "C" void Method_1406A81A0();
extern "C" void Method_1406A8210();
extern "C" void Method_1406A8280();
extern "C" void Method_1406A82D0();
extern "C" void Method_1406A8350();
extern "C" void Method_1406A83A0();
extern "C" void Method_1406A8410();
extern "C" void Method_1406A84C0();
extern "C" void Method_1406A8570();
extern "C" void Method_1406A85E0();
extern "C" void Method_1406A8650();
extern "C" void Method_1406A86C0();
extern "C" void Method_1406A8730();
extern "C" void Method_1406A87A0();
extern "C" void Method_1406A8810();
extern "C" void Method_1406A8880();
extern "C" void Method_1406A88F0();
extern "C" void Method_1406A8960();
extern "C" void Method_1406A89D0();
extern "C" void Method_1406A8A60();
extern "C" void Method_1406A8B50();
extern "C" void Method_1406A8BB0();
extern "C" void Method_1406A8C20();
extern "C" void Method_1406A8C70();
extern "C" void Method_1406A8CF0();
extern "C" void Method_1406A8D70();
extern "C" void Method_1406A8E30();
extern "C" void Method_1406A8F30();
extern "C" void Method_1406A8FF0();
extern "C" void Method_1406A90B0();
extern "C" void Method_1406A9170();
extern "C" void Method_1406A91D0();
extern "C" void Method_1406A9280();
extern "C" void Method_1406A9330();
extern "C" void Method_1406A93E0();
extern "C" void Method_1406A9440();
extern "C" void Method_1406A94A0();
extern "C" void Method_1406A9500();
extern "C" void Method_1406A95B0();
extern "C" void Method_1406A9660();
extern "C" void Method_1406A96D0();
extern "C" void Method_1406A9730();
extern "C" void Method_1406A9790();
extern "C" void Method_1406A97F0();
extern "C" void Method_1406A9850();
extern "C" void Method_1406A98B0();
extern "C" void Method_1406A9910();
extern "C" void Method_1406A9970();
extern "C" void Method_1406A99D0();
extern "C" void Method_1406A9A30();
extern "C" void Method_1406A9A90();
extern "C" void Method_1406A9AF0();
extern "C" void Method_1406A9B50();
extern "C" void Method_1406A9BB0();
extern "C" void Method_1406A9C10();
extern "C" void Method_1406A9C60();
extern "C" void Method_1406A9CB0();
extern "C" void Method_1406A9D20();
extern "C" void Method_1406A9D90();
extern "C" void Method_1406A9E40();
extern "C" void Method_1406A9EF0();
extern "C" void Method_1406A9F50();
extern "C" void Method_1406A9FB0();
extern "C" void Method_1406AA010();
extern "C" void Method_1406AA080();
extern "C" void Method_1406AA0E0();
extern "C" void Method_1406AA130();
extern "C" void Method_1406AA1E0();
extern "C" void Method_1406AA270();
extern "C" void Method_1406AA2C0();
extern "C" void Method_1406AA310();
extern "C" void Method_1406AA360();
extern "C" void Method_1406AA3B0();
extern "C" void Method_1406AA400();
extern "C" void Method_1406AA450();
extern "C" void Method_1406AA4B0();
extern "C" void Method_1406AA500();
extern "C" void Method_1406AA550();
extern "C" void Method_1406AA5B0();
extern "C" void Method_1406AA610();
extern "C" void Method_1406AA670();
extern "C" void Method_1406AA6D0();
extern "C" void Method_1406AA730();
extern "C" void Method_1406AA790();
extern "C" void Method_1406AA7F0();
extern "C" void Method_1406AA850();
extern "C" void Method_1406AA8B0();
extern "C" void Method_1406AA910();
extern "C" void Method_1406AA9E0();
extern "C" void Method_1406AAA70();
extern "C" void Method_1406AAAD0();
extern "C" void Method_1406AAB30();
extern "C" void Method_1406AACA0();
extern "C" void Method_1406AAD10();
extern "C" void Method_1406AADA0();
extern "C" void Method_1406AAE30();
extern "C" void Method_1406AAF60();
extern "C" void Method_1406AAFF0();
extern "C" void Method_1406AB050();
extern "C" void Method_1406AB0E0();
extern "C" void Method_1406AB140();
extern "C" void Method_1406AB1D0();
extern "C" void Method_1406AB230();
extern "C" void Method_1406AB280();
extern "C" void Method_1406AB2F0();
extern "C" void Method_1406AB380();
extern "C" void Method_1406AB410();
extern "C" void Method_1406AB4A0();
extern "C" void Method_1406AB500();
extern "C" void Method_1406AB590();
extern "C" void Method_1406AB620();
extern "C" void Method_1406AB6B0();
extern "C" void Method_1406AB710();
extern "C" void Method_1406AB7A0();
extern "C" void Method_1406AB830();
extern "C" void Method_1406AB8A0();
extern "C" void Method_1406AB950();
extern "C" void Method_1406ABA00();
extern "C" void Method_1406ABAB0();
extern "C" void Method_1406ABB10();
extern "C" void Method_1406ABBC0();
extern "C" void Method_1406ABC70();
extern "C" void Method_1406ABD20();
extern "C" void Method_1406ABDD0();
extern "C" void Method_1406ABE80();
extern "C" void Method_1406ABEF0();
extern "C" void Method_1406ABFA0();
extern "C" void Method_1406AC000();
extern "C" void Method_1406AC060();
extern "C" void Method_1406AC0C0();
extern "C" void Method_1406AC120();
extern "C" void Method_1406AC1F0();
extern "C" void Method_1406AC250();
extern "C" void Method_1406AC2B0();
extern "C" void Method_1406AC380();
extern "C" void Method_1406AC450();
extern "C" void Method_1406AC4B0();
extern "C" void Method_1406AC510();
extern "C" void Method_1406AC5C0();
extern "C" void Method_1406AC670();
extern "C" void Method_1406AC700();
extern "C" void Method_1406AC760();
extern "C" void Method_1406AC7B0();
extern "C" void Method_1406AC800();
extern "C" void Method_1406AC880();
extern "C" void Method_1406AC8D0();
extern "C" void Method_1406AC980();
extern "C" void Method_1406AC9F0();
extern "C" void Method_1406ACA40();
extern "C" void Method_1406ACAA0();
extern "C" void Method_1406ACB00();
extern "C" void Method_1406ACBD0();
extern "C" void Method_1406ACC30();
extern "C" void Method_1406ACC90();
extern "C" void Method_1406ACCF0();
extern "C" void Method_1406ACD50();
extern "C" void Method_1406ACDB0();
extern "C" void Method_1406BD7AC();
extern "C" void Method_1407D4C00();
extern "C" void Method_1407D4DB0();
extern "C" void Method_1407D4F50();
extern "C" void Method_1407D4F90();
extern "C" void Method_1407D4FD0();
extern "C" void Method_1407D5030();
extern "C" void Method_1407D5090();
extern "C" void Method_1407D50D0();
extern "C" void Method_1407D5110();
extern "C" void Method_1407D5150();
extern "C" void Method_1407D5210();
extern "C" void Method_1407D52D0();
extern "C" void Method_1407D53E0();
extern "C" void Method_1407D55A0();
extern "C" void Method_1407D5600();
extern "C" void Method_1407D5660();
extern "C" void Method_1407D56A0();
extern "C" void Method_1407D56E0();
extern "C" void Method_1407D5720();
extern "C" void Method_1407D5760();
extern "C" void Method_1407D5780();
extern "C" void Method_1407D6020();
extern "C" void Method_1407D60D0();
extern "C" void Method_1407D6180();
extern "C" void Method_1407D6230();
extern "C" void Method_1407D6410();
extern "C" void Method_1407D65A0();
extern "C" void Method_1407D68A0();
extern "C" void Method_1407D6EB0();
extern "C" void Method_1407D9A70();
extern "C" void Method_1407D9B20();
extern "C" void Method_1407D9BF0();
extern "C" void Method_1407D9D00();
extern "C" void Method_1407D9F10();
extern "C" void Method_1407DA5E0();
extern "C" void Method_1407DA740();
extern "C" void Method_1407DAC50();
extern "C" void Method_1407DB560();
extern "C" void Method_1407DB680();
extern "C" void Method_1407DB6A0();
extern "C" void Method_1407DB6C0();
extern "C" void Method_1407DBC30();
extern "C" void Method_1407DBC70();
extern "C" void Method_1407DBC80();
extern "C" void Method_1407DBCB0();
extern "C" void Method_1407DBFE0();
extern "C" void Method_1407DC100();
extern "C" void Method_1407DC840();
extern "C" void Method_1407DCC30();
extern "C" void Method_1407DCD50();
extern "C" void Method_1407DCE00();
extern "C" void Method_1407DCEA0();
extern "C" void Method_1407DCFB0();

static DECOMP_FORCEINLINE void AddMethod(Entry*& list, const char* name, const char* native,
                                          const char* help, Method callback, int type,
                                          Binder bind = nullptr, Method target = nullptr,
                                          const char* result = nullptr, const char* params = nullptr,
                                          const char* signature = nullptr, int count = 0)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.signature = const_cast<char*>(signature);
    e.code = 0;
    e.optional = 0;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.paramCount = count;
    if (bind)
        bind(&e, nullptr, CopyMethod(MakeMethod(target)));
    else
        e.type = type;
    e.callback = reinterpret_cast<void*>(callback);
}

static DECOMP_FORCEINLINE void AddTypedMethod(Entry*& list, const char* name, const char* native,
                                               const char* help, Method callback,
                                               const char* result, const char* params)
{
    int index = Append_140697E40(&list);
    Entry& e = list[index];
    e.help = help;
    e.returnType = result;
    e.params = params;
    e.name = name;
    e.native = native;
    e.flags = 0;
    e.paramCount = 0;
    e.callback = reinterpret_cast<void*>(callback);
}
}

// @decomp va=0x14060a680 symbol=Script_RegisterClientEntityClassFuncs status=cleaned name=Script_RegisterClientEntityClassFuncs subsys=client_entities
extern "C" void Script_RegisterClientEntityClassFuncs()
{
    if (g_Registered_16A295FE9)
        return;
    g_Registered_16A295FE9 = true;
    Descriptor& desc = g_Class_141F30CF0;
    desc.description = "Root class of all client-side entities";
    desc.name = "C_BaseEntity";
    desc.native = "C_BaseEntity";
    desc.parent = nullptr;
    desc.next = nullptr;

    Entry*& methods = desc.entries;
    Entry*& extended = *reinterpret_cast<Entry**>(reinterpret_cast<u8*>(&desc) + 0x40);
    AddMethod(methods, "IsClientOnly", "IsClientOnly", "Returns whether this entity is client only", Method_1406ACDB0, 6);
    AddMethod(methods, "GetOrigin", "GetAbsOrigin", "", Method_1406ACD50, 3);
    AddMethod(methods, "GetLocalOrigin", "GetLocalOrigin", "", Method_1406ACCF0, 3);
    AddMethod(methods, "GetNoTarget", "GetNoTarget", "", Method_1406ACC90, 6);
    AddMethod(methods, "GetNoTargetSmartAmmo", "GetNoTargetSmartAmmo", "Get whether the smart ammo system can see this target", Method_1406ACC30, 6);
    AddMethod(methods, "EyePosition", "ScriptEyePosition", "Get vector to eye position - absolute coords", Method_1406ACBD0, 3);
    AddMethod(methods, "ShipHack_PositionBetweenEyes", "PositionBetweenEyes", "The position between the entity's eyes.", Method_1406ACB00, 3);
    AddMethod(methods, "SetOrigin", "ScriptSetOrigin", "Sets the position of the entity", Method_1406ACAA0, 0, Bind_140699C90, Method_1406249F0);
    AddMethod(methods, "SetLocalOrigin", "ScriptSetLocalOrigin", "Sets the position of the entity relative to parent", Method_1406ACA40, 0, Bind_140699C90, Method_140624A70);
    AddMethod(methods, "StopPhysics", "ScriptStopPhysics", "Stops physics for an entity", Method_1406AC9F0, 0);
    AddMethod(methods, "SetPhysics", "ScriptSetPhysics", "Sets the move type.", Method_1406AC980, 0, Bind_140698290, Method_1407DA5E0);
    AddMethod(methods, "GetPhysics", "ScriptGetPhysics", "Gets the move type.", Method_1406AC8D0, 5);
    AddTypedMethod(extended, "SetParent", "ScriptSetParent", "Parents this entity to another entity.", Method_140699D00, "void", "entity parentEnt, string attachment = \"\", bool maintainOffset = null, float blendTime = 0");
    AddTypedMethod(extended, "SetParentWithHitbox", "ScriptSetParentWithHitbox", "Parents this entity to another entity's hitbox.", Method_140699D50, "void", "entity parentEnt, int hitboxIdx, bool maintainOffset = null, float blendTime = 0");
    AddMethod(methods, "ClearParent", "ScriptClearParent", "Clears the parent of an entity. Must be a clientside entity", Method_1406AC880, 0);
    AddMethod(methods, "SetToSameParentAs", "ScriptSetToSameParentAs", "Sets this entity's move parent to be the same as the given entity's.", Method_1406AC800, 0, Bind_1406997E0, Method_1407DA740);
    AddMethod(methods, "MarkAsNonMovingAttachment", "MarkAsNonMovingAttachment", "Marks this entity as an attachment that never moves away from the attachment point", Method_1406AC7B0, 0);
    AddMethod(methods, "DontIncludeParentBbox", "DontIncludeParentBbox", "Don't create a giant bounding box even though we are attached to an attachment", Method_1406AC760, 0);
    AddMethod(methods, "GetParent", "ScriptGetMoveParent", "If in hierarchy, retrieves the entity's parent", Method_1406AC700, 13);
    AddMethod(methods, "GetParentAttachment", "ScriptGetMoveParentAttachment", "Gives the name of the attachment that we are parented to", Method_1406AC670, 34);
    AddMethod(methods, "GetParentAttachmentIndex", "ScriptGetMoveParentAttachmentIndex", "Gives the index of the attachment that we are parented to", Method_1406AC5C0, 5);
    AddMethod(methods, "GetParentHitbox", "ScriptGetMoveParentHitbox", "Gives the index of the hitbox that we are parented to", Method_1406AC510, 5);
    AddMethod(methods, "SetAttachOffsetOrigin", "ScriptSetAttachOffsetOrigin", "Sets the local position offset of an attached entity.", Method_1406AC4B0, 0, Bind_140699C90, Method_140624AF0);
    AddMethod(methods, "SetAttachOffsetAngles", "ScriptSetAttachOffsetAngles", "Sets the local angles offset of an attached entity.", Method_1406AC450, 0, Bind_140699C90, Method_140624BA0);
    AddMethod(methods, "GetAngles", "ScriptGetAngles", "Get entity pitch, yaw, roll as a vector", Method_1406AC380, 3);
    AddMethod(methods, "GetLocalAngles", "ScriptGetLocalAngles", "Get entity pitch, yaw, roll as a vector relative to parent", Method_1406AC2B0, 3);
    AddMethod(methods, "SetAngles", "ScriptSetAngles", "Set entity pitch, yaw, roll as a vector", Method_1406AC250, 0, Bind_140699C90, Method_1406247D0);
    AddMethod(methods, "SetLocalAngles", "ScriptSetLocalAngles", "Set entity pitch, yaw, roll as a vector relative to parent", Method_1406AC1F0, 0, Bind_140699C90, Method_140624850);
    AddMethod(methods, "EyeAngles", "ScriptEyeAngles", "Get eye angles", Method_1406AC120, 3);
    AddMethod(methods, "GetForwardVector", "ScriptGetForward", "Get the forward vector of the entity", Method_1406AC0C0, 3);
    AddMethod(methods, "GetRightVector", "ScriptGetRight", "Get the right vector of the entity", Method_1406AC060, 3);
    AddMethod(methods, "GetUpVector", "ScriptGetUp", "Get the up vector of the entity", Method_1406AC000, 3);
    AddMethod(methods, "SetVelocity", "ScriptSetAbsVelocity", "", Method_1406ABFA0, 0, Bind_140699C90, Method_1407D9B20);
    AddMethod(methods, "GetTeam", "GetTeamNumber", "", Method_1406ABEF0, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "Code_SetTeam", "ChangeTeam_Script", "", Method_1406ABE80, 0, Bind_140698290, Method_140621D00);
    AddMethod(methods, "GetGrade", "Script_GetGrade", "", Method_1406ABDD0, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "GetTeamMemberIndex", "Script_GetTeamMemberIndex", "", Method_1406ABD20, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "GetSquadID", "Script_GetSquadID", "", Method_1406ABC70, 5, nullptr, nullptr, "int", "");
    AddMethod(methods, "GetHealth", "GetHealth", "Gets this entity's health", Method_1406ABBC0, 5);
    AddMethod(methods, "GetMaxHealth", "GetMaxHealth", "Gets this entity's maximum health", Method_1406ABB10, 5);
    AddMethod(methods, "IsEntAlive", "ScriptIsAlive", "Is this entity alive?", Method_1406ABAB0, 6);
    AddMethod(methods, "GetArmorType", "ScriptGetArmorType", "Get the entity's armor type", Method_1406ABA00, 5);
    AddMethod(methods, "GetEntIndex", "ScriptEntIndex", "", Method_1406AB950, 5);
    AddMethod(methods, "GetEncodedEHandle", "GetEncodedEHandle", "", Method_1406AB8A0, 5);
    AddMethod(methods, "SetModel", "ScriptSetModel", "Set the file path of the model", Method_1406AB830, 0, Bind_140317360, Method_1407DBFE0, "bool", "asset");
    AddMethod(methods, "GetTitleForUI", "GetTitleForUI", "", Method_1406AB7A0, 34);
    AddMethod(methods, "GetBossPlayerName", "GetBossPlayerName", "Get's the entity's boss player's name", Method_1406AB710, 34);
    AddMethod(methods, "GetBossPlayer", "Script_GetBossPlayer", "Gets the boss player for an entity", Method_1406AB6B0, 13);
    AddMethod(methods, "GetCodeClassName", "GetClassname", "Avoid using outside of debug code.", Method_1406AB620, 34);
    AddMethod(methods, "GetTargetName", "GetEntityName", "", Method_1406AB590, 34);
    AddMethod(methods, "GetScriptName", "GetScriptName", "Returns the script_name of this entity", Method_1406AB500, 34);
    AddMethod(methods, "SetScriptName", "SetScriptName", "Sets the script_name of this entity", Method_1406AB4A0, 0, Bind_140698E30, Method_1407DB560);
    AddMethod(methods, "GetInstanceName", "GetInstanceName", "Returns the instance_name of this entity", Method_1406AB410, 34);
    AddMethod(methods, "GetNetworkedClassName", "ScriptGetSignifierName", "Works on both server and client. Can return null.", Method_1406AB380, 42);
    AddMethod(methods, "GetPreTemplateName", "GetPreTemplateName", "Get the entity name stripped of template unique decoration", Method_1406AB2F0, 34);
    AddMethod(methods, "SetSoundCodeControllerValue", "SetSoundCodeControllerValue", "Set sound 'code' controller for sounds attached to entity. Overrides code value (if any). (The client-side version of this script hook is not for server entities!)", Method_1406AB280, 0, Bind_1406993D0, Method_1407D9A70, "void", "float");
    AddMethod(methods, "UnsetSoundCodeControllerValue", "UnsetSoundCodeControllerValue", "Unset sound 'code' controller for sounds attached to entity. (The client-side version of this script hook is not for server entities!)", Method_1406AB230, 0, nullptr, nullptr, "void", "");
    AddMethod(methods, "SetValueForModelKey", "SetValueForModelKey", "type safe equivalent of ent.kv.model = model", Method_1406AB1D0, 0, Bind_140698E30, Method_1407D6020, "void", "asset");
    AddMethod(methods, "GetValueForModelKey", "GetValueForModelKey", "type safe equivalent of model = ent.kv.model", Method_1406AB140, 41, nullptr, nullptr, "asset", "");
    AddMethod(methods, "SetValueForTextureKey", "SetValueForTextureKey", "type safe equivalent of ent.kv.texture = texture", Method_1406AB0E0, 0, Bind_140698E30, Method_1407D60D0, "void", "asset");
    AddMethod(methods, "GetValueForTextureKey", "GetValueForTextureKey", "type safe equivalent of texture = ent.kv.texture", Method_1406AB050, 41, nullptr, nullptr, "asset", "");
    AddMethod(methods, "SetValueForEffectNameKey", "SetValueForEffectNameKey", "type safe equivalent of ent.kv.effect_name = effect_name", Method_1406AAFF0, 0, Bind_140698E30, Method_1407D6180, "void", "asset");
    AddMethod(methods, "GetValueForEffectNameKey", "GetValueForEffectNameKey", "type safe equivalent of effect_name = ent.kv.effect_name", Method_1406AAF60, 41, nullptr, nullptr, "asset", "");
    AddMethod(methods, "SetValueForKey", "ScriptSetValueForKey", "@", Method_1406AAE30, 0, Bind_140699DA0, Method_1407D6230);
    AddMethod(methods, "GetValueForKey", "ScriptGetKeyValueAsString", "Get a string representation of the specified key's value.", Method_1406AADA0, 0, Bind_140699E40, Method_1407D6410);
    AddMethod(methods, "GetTarget_Deprecated", "Script_GetTarget", "Shortcut for GetValueForKey( \"target\" )", Method_1406AAD10, 34);
    AddMethod(methods, "HasKey", "ScriptDoesKeyExist", "Returns true if the specified key exists on the entity.", Method_1406AACA0, 0, Bind_140317360, Method_1407D65A0);
    AddMethod(methods, "GetNextKey", "ScriptGetNextKey", "Takes a key in the entity's key value list and returns the next key. Useful for iterating through key values.", Method_1406AAB30, 0, Bind_140699EB0, Method_1407D68A0);
    AddMethod(methods, "ValidateScriptScope", "InitializeOrValidateScriptScope", "Ensure that an entity's script scope has been created", Method_1406AAAD0, 6);
    AddMethod(methods, "GetScriptScope", "GetScriptScope", "Retrieve the script-side data associated with an entity", Method_1406AAA70, 35);
    AddMethod(methods, "scope", "GetScriptScope", "Retrieve the script-side data associated with an entity", Method_1406AAA70, 35);
    AddMethod(methods, "GetScriptId", "GetScriptId", "Retrieve the unique identifier used to refer to the entity within the scripting system", Method_1406AA9E0, 34);
    AddMethod(methods, "GetWorldSpaceCenter", "RenderedWorldSpaceCenter", "Get the centerpoint of an entity.", Method_1406AA910, 3);
    AddMethod(methods, "GetOwner", "GetScriptOwnerEntity", "Gets this entity's owner", Method_1406AA8B0, 13);
    AddMethod(methods, "IsPlayer", "IsPlayer", "Returns true if entity is a player.", Method_1406AA850, 6);
    AddMethod(methods, "IsNPC", "IsNPC", "Returns true if entity is an NPC.", Method_1406AA7F0, 6);
    AddMethod(methods, "IsWorld", "IsWorld", "Returns true if entity is the world entity.", Method_1406AA790, 6);
    AddMethod(methods, "IsFuncBrush", "IsFuncBrush", "Returns true if entity is a func_brush entity.", Method_1406AA730, 6);
    AddMethod(methods, "IsPredictedProjectile", "IsPredictedProjectile", "Returns true if the entity is a predicted projectile.", Method_1406AA6D0, 6);
    AddMethod(methods, "IsProjectile", "IsProjectile", "Returns true if this is a projectile.", Method_1406AA670, 6);
    AddMethod(methods, "GetVelocity", "GetAbsVelocity", "Returns the absolute velocity of this entity.", Method_1406AA610, 3);
    AddMethod(methods, "GetLocalVelocity", "GetLocalVelocity", "Returns the local velocity of this entity.", Method_1406AA5B0, 3);
    AddMethod(methods, "RenderWithViewModels", "RenderWithViewModels", "Controls whether the given entity is drawn in the view model pass", Method_1406AA550, 0, Bind_140698EA0, Method_1407D9D00);
    AddMethod(methods, "EnableRenderWithViewModels", "EnableRenderWithViewModels", "Causes entity to render in the view model pass", Method_1406AA500, 0);
    AddMethod(methods, "DisableRenderWithViewModels", "DisableRenderWithViewModels", "Causes entity to NOT render in the view model pass", Method_1406AA4B0, 0);
    AddMethod(methods, "IsRenderingWithViewModels", "IsRenderingWithViewModels", "Returns true if the entity is rendering in the view model pass", Method_1406AA450, 6);
    AddMethod(methods, "EnableRenderWithCockpit", "ScriptEnableRenderWithCockpit", "Causes entity to render with the cockpit", Method_1406AA400, 0);
    AddMethod(methods, "DisableRenderWithCockpit", "ScriptDisableRenderWithCockpit", "Causes entity to NOT render with the cockpit", Method_1406AA3B0, 0);
    AddMethod(methods, "EnableRenderWithHud", "ScriptEnableRenderWithHud", "Causes entity to render with the hud", Method_1406AA360, 0);
    AddMethod(methods, "DisableRenderWithHud", "ScriptDisableRenderWithHud", "Causes entity to NOT render with the hud", Method_1406AA310, 0);
    AddMethod(methods, "EnableRenderWithViewModelsNoZoom", "ScriptEnableRenderWithViewModelsNoZoom", "Causes entity to render with viewmodels, but doesn't zoom in when ADS", Method_1406AA2C0, 0);
    AddMethod(methods, "DisableRenderWithViewModelsNoZoom", "ScriptDisableRenderWithViewModelsNoZoom", "Causes entity to NOT render with viewmodels, but doesn't zoom in when ADS", Method_1406AA270, 0);
    AddMethod(methods, "GetModelName", "ScriptGetModelName", "Returns the name of the model", Method_1406AA1E0, 41, nullptr, nullptr, "asset", "");
    AddMethod(methods, "GetBodygroupNameFromHitboxId", "GetBodygroupNameFromHitboxId", "Returns Body group name from the hitboxid.", Method_1406AA130, 0, Bind_140699F20, Method_1407D9BF0);
    AddMethod(methods, "Destroy", "ScriptDestroy", "Destroys the entity", Method_1406AA0E0, 0);
    AddMethod(methods, "SetDoDestroyCallback", "SetDoDestroyCallback", "If true, this entity will be do a callback to script before being destroyed", Method_1406AA080, 0, Bind_140698EA0, Method_1407D9F10);
    AddMethod(extended, "CreateTableFromModelKeyValues", "ScriptCreateTableFromModelKeyValues", "Creates and returns a script table from the entity's model's $keyvalues block.", Method_140699F90, 39, nullptr, nullptr, "table", "", ".");
    AddMethod(methods, "SetTakeDamageType", "ScriptSetTakeDamageType", "Sets the take damage type, DAMAGE_NO, DAMAGE_YES, DAMAGE_EVENTS_ONLY", Method_1406AA010, 0, Bind_140698290, Method_1407DAC50);
    AddMethod(methods, "IsMarkedForDeletion", "ScriptIsMarkedForDeletion", "True if this entity is being removed (deleted or killed).", Method_1406A9FB0, 6);
    AddMethod(methods, "IsIgnoredByAimAssist", "IsIgnoredByAimAssist", "True if this entity is ignored by the aimassist system.", Method_1406A9F50, 6);
    AddMethod(methods, "IsInvulnerable", "IsInvulnerableToDamage", "Returns whether the entity is invulnerable to damage.", Method_1406A9EF0, 6);
    AddMethod(methods, "Minimap_GetZOrder", "Script_Minimap_GetZOrder", "", Method_1406A9E40, 5);
    AddMethod(methods, "Minimap_GetCustomState", "Script_Minimap_GetCustomState", "", Method_1406A9D90, 5);
    AddMethod(methods, "SetVisibleForLocalPlayer", "Script_SetVisibleForLocalPlayer", "Make a client-side entity visible to a local player (0 = first player, 1 = next player, etc.).", Method_1406A9D20, 0, Bind_140698290, Method_1406166B0);
    AddMethod(methods, "SetInvisibleForLocalPlayer", "Script_SetInvisibleForLocalPlayer", "Make a client-side entity invisible to a local player (0 = first player, 1 = next player, etc.).", Method_1406A9CB0, 0, Bind_140698290, Method_140616720);
    AddMethod(methods, "Show", "Script_Show", "Make a client-side entity visible to a local player (0 = first player, 1 = next player, etc.).", Method_1406A9C60, 0);
    AddMethod(methods, "Hide", "Script_Hide", "Make a client-side entity invisible to a local player (0 = first player, 1 = next player, etc.).", Method_1406A9C10, 0);
    AddMethod(methods, "ForceShadowVisible", "Script_ForceShadowVisible", "Force entity to have shadows even if it isn't visible to the client.  Useful for making the thirdperson model cast a shadow while in first person.", Method_1406A9BB0, 0, Bind_140698EA0, Method_140616790);
    AddMethod(methods, "IsOnGround", "IsOnGround", "True if standing on something", Method_1406A9B50, 6);
    AddMethod(methods, "GetGroundEntity", "ScriptGetGroundEntity", "Return ground entity", Method_1406A9AF0, 13);
    AddMethod(methods, "HasPusherAncestor", "HasPusherAncestor", "If entity is parented to a pusher", Method_1406A9A90, 6);
    AddMethod(methods, "IsTitan", "IsTitan", "True if the entity is titan type.", Method_1406A9A30, 6);
    AddMethod(methods, "IsOperator", "IsOperator", "True if the entity is human type.", Method_1406A99D0, 6);
    AddMethod(methods, "IsHuman", "IsHuman", "True if the entity is human type.", Method_1406A9970, 6);
    AddMethod(methods, "IsMechanical", "IsMechanical", "True if the entity is mechanical type", Method_1406A9910, 6);
    AddMethod(methods, "HasGibModel", "HasGibModel", "True if the entity has gib models", Method_1406A98B0, 6);
    AddMethod(methods, "IsZipline", "IsZipline", "True if the entity is a zipline type.", Method_1406A9850, 6);
    AddMethod(methods, "IsRopeZipline", "IsRopeZipline", "True if the entity is a zipline type.", Method_1406A97F0, 6);
    AddMethod(methods, "IsBreakableGlass", "IsBreakableGlass", "True if the entity is breakable glass.", Method_1406A9790, 6);
    AddMethod(methods, "IsPlayerDecoy", "IsPlayerDecoy", "True if the entity is a player decoy.", Method_1406A9730, 6);
    AddMethod(methods, "IsHologram", "IsHologram", "True if the entity is a hologram.", Method_1406A96D0, 6);
    AddMethod(methods, "IsCloaked", "IsCloaked", "Return if player is cloaked", Method_1406A9660, 0, Bind_140699FE0, Method_1406BD7AC);
    AddMethod(methods, "GetCloakEndTime", "GetCloakEndTime", "Return when cloak ends (ie, when fade-in begins)", Method_1406A95B0, 1);
    AddMethod(methods, "GetCloakFadeFactor", "GetCloakFadeFactor", "Return the cloak fade time amount (0 = off, 1 = on)", Method_1406A9500, 1);
    AddMethod(methods, "SetCanCloak", "SetCanCloak", "Sets whether the entity can cloak or not", Method_1406A94A0, 0, Bind_140698EA0, Method_1407D4DB0);
    AddMethod(methods, "CanCloak", "CanCloak", "Gets whether the entity can cloak or not", Method_1406A9440, 6);
    AddMethod(methods, "IsPhaseShifted", "Script_IsPhaseShifted", "", Method_1406A93E0, 6);
    AddMethod(methods, "Highlight_GetCurrentContext", "Script_Highlight_GetCurrentContext", "Get the current highlight context.", Method_1406A9330, 5);
    AddMethod(methods, "Highlight_GetCurrentInsideOpacity", "Script_Highlight_GetCurrentInsideOpacity", "Get the inside opacity on the current context.", Method_1406A9280, 1);
    AddMethod(methods, "Highlight_GetCurrentOutlineOpacity", "Script_Highlight_GetCurrentOutlineOpacity", "Get the outline opacity on the current context.", Method_1406A91D0, 1);
    AddMethod(methods, "Highlight_GetInheritHighlight", "Script_Highlight_GetInheritHighlight", "Tells if this entity can inherit the highlighting settings from a parent entity if there is no local settings.", Method_1406A9170, 6);
    AddMethod(methods, "Highlight_GetInsideFunction", "Script_Highlight_GetInsideFunction", "Get the inside function slot on the given context. 0 for a disabled a function.", Method_1406A90B0, 0, Bind_140698D50, Method_1407D4F50);
    AddMethod(methods, "Highlight_GetOutlineFunction", "Script_Highlight_GetOutlineFunction", "Get the outline function slot on the given context. 0 for a disabled a function.", Method_1406A8FF0, 0, Bind_140698D50, Method_1407D4F90);
    AddMethod(methods, "Highlight_GetOutlineRadius", "Script_Highlight_GetOutlineRadius", "Get the outline radius on the given context.", Method_1406A8F30, 0, Bind_14069A050, Method_1407D4FD0);
    AddMethod(methods, "Highlight_GetParam", "Script_Highlight_GetParam", "Get custom parameters on the given context. Parameters are shared between inside and outline functions.", Method_1406A8E30, 0, Bind_14069A0C0, Method_1407D5030);
    AddMethod(methods, "Highlight_GetState", "Script_Highlight_GetState", "Get custom state on the given context. Parameters are shared between inside and outline functions.", Method_1406A8D70, 0, Bind_140698D50, Method_1407D5110);
    AddMethod(methods, "Highlight_IsEntityVisible", "Script_Highlight_IsEntityVisible", "Tells if this entity will be drawn.", Method_1406A8CF0, 0, Bind_140698220, Method_1407D5090);
    AddMethod(methods, "Highlight_IsAfterPostProcess", "Script_Highlight_IsAfterPostProcess", "Tells if this highlight will be drawn after all post-processes.", Method_1406A8C70, 0, Bind_140698220, Method_1407D50D0);
    AddMethod(methods, "Highlight_Enable", "Script_Highlight_Enable", "Enable highlighting on this entity.", Method_1406A8C20, 0);
    AddMethod(methods, "Highlight_SetCurrentContext", "Script_Highlight_SetCurrentContext", "Set the current highlight context. 0 by default. Server has priority over client. Use context -1 to disable highlighting.", Method_1406A8BB0, 0, Bind_140698290, Method_1407D5150);
    AddMethod(methods, "Highlight_SetInheritHighlight", "Script_Highlight_SetInheritHighlight", "Set if this entity can inherit the highlighting settings from a parent entity if there is no local settings. False by default. Shared by all contexts.", Method_1406A8B50, 0, Bind_140698EA0, Method_1407D5210);
    AddMethod(methods, "Highlight_SetFunctions", "Script_Highlight_SetFunctions", "Given( contextID, insideSlot, entityVisible, outlineSlot, outlineRadius, state, afterPostProcess ) Set function slots on the given context. Use slot 0 to disable a function", Method_1406A8A60, 0, Bind_14069A160, Method_1407D53E0);
    AddMethod(methods, "Highlight_SetParam", "Script_Highlight_SetParam", "Set custom parameters on the given context. Parameters are shared between inside and outline functions.", Method_1406A89D0, 0, Bind_14069A2E0, Method_1407D52D0);
    AddMethod(methods, "Highlight_HideInside", "Script_Highlight_HideInside", "Hide inside function in a given duration. 0 to hide immediately. Server has priority over client.", Method_1406A8960, 0, Bind_1406993D0, Method_1407D55A0);
    AddMethod(methods, "Highlight_HideOutline", "Script_Highlight_HideOutline", "Hide outline function in a given duration. 0 to hide immediately. Server has priority over client.", Method_1406A88F0, 0, Bind_1406993D0, Method_1407D5600);
    AddMethod(methods, "Highlight_ShowInside", "Script_Highlight_ShowInside", "Show inside function in a given duration. 0 to show immediately. Server has priority over client.", Method_1406A8880, 0, Bind_1406993D0, Method_1407D5660);
    AddMethod(methods, "Highlight_ShowOutline", "Script_Highlight_ShowOutline", "Show outline function in a given duration. 0 to show immediately. Server has priority over client.", Method_1406A8810, 0, Bind_1406993D0, Method_1407D56A0);
    AddMethod(methods, "Highlight_SetFadeInTime", "Script_Highlight_SetFadeInTime", "Sets fade in time for highlight.", Method_1406A87A0, 0, Bind_1406993D0, Method_140619CB0);
    AddMethod(methods, "Highlight_SetFadeOutTime", "Script_Highlight_SetFadeOutTime", "Sets fade out time for highlight.", Method_1406A8730, 0, Bind_1406993D0, Method_140619CC0);
    AddMethod(methods, "Highlight_SetVisibilityType", "Script_Highlight_SetVisibilityType", "Sets visibility type for highlight.", Method_1406A86C0, 0, Bind_140698290, Method_140619CD0);
    AddMethod(methods, "Highlight_SetLifeTime", "Script_Highlight_SetLifeTime", "Sets how long the highlight lasts for before fading out.", Method_1406A8650, 0, Bind_1406993D0, Method_140619DB0);
    AddMethod(methods, "Highlight_SetNearFadeDist", "Script_Highlight_SetNearFadeDist", "Sets fade dist", Method_1406A85E0, 0, Bind_1406993D0, Method_140619DD0);
    AddMethod(methods, "Highlight_SetFarFadeDist", "Script_Highlight_SetFarFadeDist", "Sets fade dist", Method_1406A8570, 0, Bind_1406993D0, Method_140619DE0);
    AddMethod(methods, "Highlight_GetNearFadeDist", "Script_Highlight_GetNearFadeDist", "", Method_1406A84C0, 1);
    AddMethod(methods, "Highlight_GetFarFadeDist", "Script_Highlight_GetFarFadeDist", "", Method_1406A8410, 1);
    AddMethod(methods, "Highlight_SetFlag", "Script_Highlight_SetFlag", "sets a flag to active or not on a highlight", Method_1406A83A0, 0, Bind_140698300, Method_140619BF0);
    AddMethod(methods, "Highlight_ResetFlags", "Script_Highlight_ResetFlags", "sets the highlight flags back to 0", Method_1406A8350, 0);
    AddMethod(methods, "Highlight_GetFlag", "Script_Highlight_GetFlag", "Gets whether or not a flag is active on a highlight", Method_1406A82D0, 0, Bind_140698220, Method_140619C70);
    AddMethod(methods, "Highlight_StartOn", "Script_Highlight_StartOn", "Starts the highlight as on no matter what.", Method_1406A8280, 0);
    AddMethod(methods, "HighlightEnableForTeam", "Script_HighlightEnableForTeam", "", Method_1406A8210, 0, Bind_140698290, Method_1407D56E0);
    AddMethod(methods, "HighlightDisableForTeam", "Script_HighlightDisableForTeam", "", Method_1406A81A0, 0, Bind_140698290, Method_1407D5720);
    AddMethod(methods, "HighlightSetTeamBitField", "Script_HighlightSetTeamBitField", "", Method_1406A8130, 0, Bind_140698290, Method_1407D5760);
    AddMethod(methods, "IsHighlightEnabledForTeam", "Script_IsHighlightEnabledForTeam", "", Method_1406A80B0, 0, Bind_140698220, Method_1407D5780);
    AddMethod(methods, "Highlight_PushPingedState", "Script_Highlight_PushPingedState", "", Method_1406A8060, 0, nullptr, nullptr, "void", "");
    AddMethod(methods, "Highlight_PopPingedState", "Script_Highlight_PopPingedState", "", Method_1406A8010, 0, nullptr, nullptr, "void", "");
    AddMethod(methods, "GetBoundingMins", "Script_GetBoundingMins", "Get a vector containing min bounds, centered on object", Method_1406A7F40, 3);
    AddMethod(methods, "GetBoundingMaxs", "Script_GetBoundingMaxs", "Get a vector containing max bounds, centered on object", Method_1406A7E70, 3);
    AddMethod(methods, "WorldSpaceSurroundingMins", "WorldSpaceSurroundingMins", "Returns minimum bounds in world-space. This takes into account all movement of the current animation.", Method_1406A7DA0, 3);
    AddMethod(methods, "WorldSpaceSurroundingMaxs", "WorldSpaceSurroundingMaxs", "Returns maximum bounds in world-space. This takes into account all movement of the current animation.", Method_1406A7CD0, 3);
    AddMethod(methods, "EnableHealthChangedCallback", "EnableHealthChangedCallback", "Registers the entity to have the script function ClientCallback_OnHealthChanged called when their health changes", Method_1406A7C80, 0);
    AddMethod(methods, "DisableHealthChangedCallback", "DisableHealthChangedCallback", "Unregisters the entity from having the script function ClientCallback_OnHealthChanged called when their health changes", Method_1406A7C30, 0);
    AddMethod(methods, "DoDeathCallback", "DoDeathCallback", "Turn on/off death callback on entity", Method_1406A7BD0, 0, Bind_140698EA0, Method_140623A30);
    AddMethod(methods, "LookupAttachment", "ScriptLookupAttachment", "Get the named attachment id", Method_1406A7B10, 0, Bind_1406981B0, Method_1407DC100);
    AddMethod(methods, "SetFadeDistance", "SetFadeDist", "Set the distance that this entity starts fading.", Method_1406A7AA0, 0, Bind_1406993D0, Method_140617AE0);
    AddMethod(methods, "DispatchImpactEffects", "Script_DispatchImpactEffects", "", Method_1406A7900, 0, Bind_14069A3B0, Method_1407D6EB0);
    AddMethod(methods, "EnableDraw", "EnableDraw", "Draw this entity", Method_1406A78B0, 0);
    AddMethod(methods, "DisableDraw", "DisableDraw", "Disabling rendering of this entity.  Attached effects with render.", Method_1406A7860, 0);
    AddMethod(methods, "GetLifeState", "Script_GetLifeState", "", Method_1406A77B0, 5);
    AddMethod(methods, "GetShieldHealth", "Script_GetShieldHealth", "", Method_1406A7700, 5);
    AddMethod(methods, "GetShieldHealthMax", "Script_GetShieldHealthMax", "", Method_1406A7650, 5);
    AddMethod(methods, "SetForceVisibleInPhaseShift", "Script_SetForceVisibleInPhaseShift", "Forces an entity to be visible during phase shift.", Method_1406A75F0, 0, Bind_140698EA0, Method_1407DB680);
    AddMethod(methods, "SetSeeOtherNonShifters", "Script_SetSeeOtherNonShifters", "Allows the shifter to see others while not in phase shift", Method_1406A7590, 0, Bind_140698EA0, Method_1407DB6A0);
    AddMethod(methods, "SetCanBeAimAssistTrackedWhilePhased", "Script_SetCanBeAimAssistTrackedWhilePhased", "Allows ent to have aimassist applied to them on non phased players while they are phased", Method_1406A7530, 0, Bind_140698EA0, Method_1407DB6C0);
    AddMethod(methods, "GetLinkEntArray", "ScriptGetLinkEntArray", "Returns array of entities that this entity is linked to", Method_1406A7460, 36, nullptr, nullptr, "array< entity >", "");
    AddMethod(methods, "GetLinkParentArray", "ScriptGetLinkParentArray", "Returns array of entities that are linked to this entity", Method_1406A7390, 36, nullptr, nullptr, "array< entity >", "");
    AddMethod(methods, "GetLinkEnt", "ScriptGetLinkEnt", "Returns the single entity this entity is linked to (if there is one)", Method_1406A7330, 13);
    AddMethod(methods, "GetLinkParent", "ScriptGetLinkParent", "Returns the single entity that connects to this entity (if there is one)", Method_1406A72D0, 13);
    AddMethod(methods, "GetPassThroughFlags", "Script_GetPassThroughFlags", "", Method_1406A7220, 5);
    AddMethod(methods, "SetPassThroughFlags", "Script_SetPassThroughFlags", "Sets flags for when pass through happens on this entity", Method_1406A71B0, 0, Bind_140698290, Method_1407DBC30);
    AddMethod(methods, "SetPassThroughThickness", "Script_SetPassThroughThickness", "Sets the thickness of and entity for pass through bullets.", Method_1406A7140, 0, Bind_140698290, Method_1407DBC70);
    AddMethod(methods, "SetPassThroughDirection", "Script_SetPassThroughDirection", "Sets the direction the shot has to come from to pass the ent", Method_1406A70D0, 0, Bind_1406993D0, Method_1407DBC80);
    AddMethod(methods, "DisableIdLights", "Script_DisableIdLights", "Disables Id lights on this entity", Method_1406A7080, 0);
    AddMethod(methods, "EnableIdLights", "Script_EnableIdLights", "Enables Id lights on this entity", Method_1406A7030, 0);
    AddMethod(methods, "SetVisibilityFlags", "Script_SetVisibilityFlags", "Set the visibility flags for a given entity", Method_1406A6FC0, 0, Bind_140698290, Method_1407DBCB0);
    AddMethod(methods, "SetAlive", "SetAlive", "Make this client entity alive or dead. Needed for id lights to work.", Method_1406A6F60, 0, Bind_140698EA0, Method_1406253D0, "void", "bool");
    AddMethod(methods, "SetPreventCrits", "Script_SetPreventCrits", "", Method_1406A6F00, 0, Bind_140698EA0, Method_1407D4C00);
    AddMethod(methods, "GetCritsPrevented", "Script_GetCritsPrevented", "", Method_1406A6EA0, 6);
    AddMethod(methods, "EnableRenderAlways", "ScriptEnableRenderAlways", "Set this entity to render always", Method_1406A6E50, 0);
    AddMethod(methods, "DisableRenderAlways", "ScriptDisableRenderAlways", "Set this entity to not render always", Method_1406A6E00, 0);
    AddMethod(methods, "IsInRealm", "ScriptIsInRealm", "Check if the entity belongs to the realm.", Method_1406A6D80, 0, Bind_140698220, Method_1407DC840, "bool", "int realmIndex");
    AddTypedMethod(extended, "DoesShareRealms", "ScriptDoesShareRealms", "Check if the entity shares a realm with this entity.", Method_14069A5C0, "bool", "entity otherEntity");
    AddTypedMethod(extended, "GetRealms", "ScriptGetRealms", "Get list of realms this entity belongs to.", Method_14069A610, "array < int >", "");
    AddTypedMethod(extended, "GetSharedRealms", "ScriptGetSharedRealms", "Get list of realms this entity shares with the other entity.", Method_14069A660, "array < int >", "entity otherEntity");
    AddMethod(methods, "RemoveFromAllRealms", "ScriptRemoveFromAllRealms", "Removes the entity from all the realms.", Method_1406A6D30, 0);
    AddTypedMethod(extended, "AddToOtherEntitysRealms", "ScriptAddToOtherEntitysRealms", "Add this entity to all the realms the other entity belongs to, in addition to the current realms the entity is in", Method_14069A6B0, "void", "entity otherEntity");
    AddTypedMethod(extended, "GetChildren", "Script_GetChildren", "Get list of children entities. ( Entities that have this as the move parent. )", Method_14069A700, "array < entity >", "");
    AddMethod(methods, "CopyHighlightState", "Script_CopyHighlightState", "Copy the highlight state of the entity ent to this entity.", Method_1406A6CB0, 0, Bind_1406997E0, Method_140611990, "void", "entity ent");
    AddMethod(methods, "IsHidden", "Script_IsHidden", "Check if the entity is hidden ( Hide function for client entities ).", Method_1406A6C50, 6, nullptr, nullptr, "bool", "");
    AddMethod(methods, "GetNetBool", "Script_GetNetBool", "Gets a bool network variable (see RegisterNetworkedVariable)", Method_1406A6BE0, 0, Bind_140317360, Method_1407DCC30);
    AddMethod(methods, "GetNetInt", "Script_GetNetInt", "Gets an int network variable (see RegisterNetworkedVariable)", Method_1406A6B20, 0, Bind_1406981B0, Method_1407DCD50);
    AddMethod(methods, "GetNetFloat", "Script_GetNetFloat", "Gets a float network variable (see RegisterNetworkedVariable)", Method_1406A6A60, 0, Bind_140699440, Method_1407DCE00);
    AddMethod(methods, "GetNetTime", "Script_GetNetTime", "Gets a time (float) network variable (see RegisterNetworkedVariable)", Method_1406A69A0, 0, Bind_140699440, Method_1407DCEA0);
    AddMethod(methods, "GetNetEnt", "Script_GetNetEnt", "Gets an entity network variable (see RegisterNetworkedVariable)", Method_1406A6930, 0, Bind_14069A750, Method_1407DCFB0);
    AddMethod(methods, "CanBeMeleed", "Script_CanBeMeleed", "Get Whether a script entity can be meleed - Damage and Lunge", Method_1406A68D0, 6);
}
} // namespace src_u21

// --- Merged from ce1_entity_pointer_list.cpp ---
namespace src_u22 {
// ---------------------------------------------------------------------------
// Source Engine client entities: RemoveEntityPointer.
// ---------------------------------------------------------------------------

struct EntityPointerList {
    void** entries;
    byte reserved[16];
    int count;
};

extern EntityPointerList g_EntityPointers_16434DC40;

FORCEINLINE int FindEntityPointer(const EntityPointerList& list, const void* entity) {
    for (int index = 0; index < list.count; ++index) {
        if (list.entries[index] == entity)
            return index;
    }
    return -1;
}

extern "C" int VecAddToTail_1401E97E0(EntityPointerList*, void* const*);

// @decomp va=0x1405f54c0 symbol=AddEntityPointer_1405F54C0 status=cleaned name=sub_1405f54c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void AddEntityPointer_1405F54C0(void* item)
{
    [item]()
    {
        if (FindEntityPointer(g_EntityPointers_16434DC40, item) == -1)
        {
            void* copy = item;
            VecAddToTail_1401E97E0(&g_EntityPointers_16434DC40, &copy);
        }
    }();
}

// @decomp va=0x1405f5520 symbol=RemoveEntityPointer_1405F5520 status=cleaned name=RemoveEntityPointer subsys=client_entities
extern "C" void RemoveEntityPointer_1405F5520(void* entity) {
    const int index = FindEntityPointer(g_EntityPointers_16434DC40, entity);
    if (index != -1 && g_EntityPointers_16434DC40.count > 0) {
        const int last = g_EntityPointers_16434DC40.count - 1;
        if (index != last)
            g_EntityPointers_16434DC40.entries[index] = g_EntityPointers_16434DC40.entries[last];
        --g_EntityPointers_16434DC40.count;
    }
}
} // namespace src_u22

// --- Merged from ce1_get_view.cpp ---
namespace src_u23 {
// ---------------------------------------------------------------------------
// Source Engine client entities: GetViewPosition.
// ---------------------------------------------------------------------------

namespace
{
#pragma pack(push, 4)
struct Vector3
{
    union
    {
        double xy;
        struct { float x, y; };
    };
    union
    {
        unsigned zBits;
        float z;
    };
};
#pragma pack(pop)

struct ClientPlayer
{
    struct Methods
    {
        void* reserved[151];
        bool (*IsPlayer)(ClientPlayer*);
    }* methods;
    byte reserved08[0x14c - 8];
    Vector3 origin;
    byte reserved158[0x1ebc - 0x158];
    Vector3 angles;
    byte reserved1EC8[0x3a92 - 0x1ec8];
    bool useAdjustedAngles;
    bool adjustedAnglesValid;
};

struct EntitySlot
{
    ClientPlayer* entity;
    unsigned serial;
    byte reserved[20];
};

union EntityHandle
{
    unsigned value;
    struct
    {
        u16 index;
        u16 serial;
    } parts;
};

extern "C" const Vector3 g_ViewOrigin_164323548;
extern "C" const Vector3 g_ViewAngles_16434FEF8;
extern "C" EntityHandle g_LocalPlayer_14172E9CC;
extern "C" EntitySlot g_EntitySlots_141F33F58[];
extern "C" void ComputeOrigin_14061F810(ClientPlayer*);
extern "C" void ComputeViewAngles_140856C10(ClientPlayer*, Vector3*);

FORCEINLINE void Copy(Vector3& to, const Vector3& from)
{
    to.x = from.x;
    to.y = from.y;
    to.z = from.z;
}
}

// @decomp va=0x1405d6590 symbol=GetViewPosition_1405D6590 status=cleaned name=GetViewPosition subsys=client_entities
extern "C" DECOMP_NOINLINE void GetViewPosition_1405D6590(Vector3* position, Vector3* angles)
{
    Copy(*position, g_ViewOrigin_164323548);
    Copy(*angles, g_ViewAngles_16434FEF8);

    if (g_LocalPlayer_14172E9CC.value == 0xffffffff)
        return;

    const EntitySlot& slot = g_EntitySlots_141F33F58[g_LocalPlayer_14172E9CC.parts.index];
    if (slot.serial != g_LocalPlayer_14172E9CC.parts.serial)
        return;

    ClientPlayer* player = slot.entity;
    if (!player)
        return;

    ComputeOrigin_14061F810(player);
    Copy(*position, player->origin);

    Vector3 viewAngles;
    if (player->methods->IsPlayer(player) && player->useAdjustedAngles &&
        player->methods->IsPlayer(player) && player->adjustedAnglesValid)
    {
        ComputeViewAngles_140856C10(player, &viewAngles);
    }
    else
    {
        const double xy = player->angles.xy;
        const unsigned z = player->angles.zBits;
        viewAngles.xy = xy;
        viewAngles.zBits = z;
    }

    Copy(*angles, viewAngles);
}
} // namespace src_u23
