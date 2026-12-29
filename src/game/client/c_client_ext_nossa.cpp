// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_ops.h"
#include "tier0/platform.h"
#include "vscript/script_instance.h"

// --- Merged from ce1_remove_binding_listener.cpp ---
namespace src_u0 {
// ---------------------------------------------------------------------------
// Source Engine client entities: CKeyBindingListenerMgr::RemoveListener.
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
struct KeyBindingListenerManager
{
    void** methods;
    ListenerList listeners[310];
    Tree namedBindings;
};

extern "C" Links* TreeLinks_1406BA860(Tree*, int);
extern "C" void* MoveBytes_14119E100(void*, const void*, size_t);

FORCEINLINE int First(Tree* tree, int index)
{
    while (TreeLinks_1406BA860(tree, index)->m_Left != -1)
        index = TreeLinks_1406BA860(tree, index)->m_Left;
    return index;
}

FORCEINLINE int Next(Tree* tree, int index)
{
    int right = TreeLinks_1406BA860(tree, index)->m_Right;
    Links* current = TreeLinks_1406BA860(tree, index);
    if (right != -1)
        return First(tree, current->m_Right);

    int parent = current->m_Parent;
    while (TreeLinks_1406BA860(tree, TreeLinks_1406BA860(tree, index)->m_Parent)->m_Right == index)
    {
        index = parent;
        if (parent == -1)
            break;
        parent = TreeLinks_1406BA860(tree, index)->m_Parent;
    }
    return parent;
}

FORCEINLINE int Find(const ListenerList& list, const void* listener)
{
    for (int index = 0; index < list.count; ++index)
    {
        if (list.entries[index] == listener)
            return index;
    }
    return -1;
}

FORCEINLINE void RemoveOne(ListenerList& list, const void* listener)
{
    const int index = Find(list, listener);
    if (index != -1)
    {
        int count = list.count;
        const ptrdiff_t moved = count - index - 1;
        if (moved > 0)
        {
            MoveBytes_14119E100(list.entries + index, list.entries + (index + 1), moved * sizeof(void*));
            count = list.count;
        }
        list.count = count - 1;
    }
}
}

// @decomp va=0x1405c1350 symbol=RemoveKeyBindingListener_1405C1350 status=cleaned name=CKeyBindingListenerMgr::RemoveListener subsys=client_entities
extern "C" DECOMP_NOINLINE void RemoveKeyBindingListener_1405C1350(KeyBindingListenerManager* manager, const void* listener)
{
    ListenerList* list = manager->listeners;
    for (size_t remaining = 310; remaining; --remaining, ++list)
        RemoveOne(*list, listener);

    Tree* tree = &manager->namedBindings;
    for (int index = First(tree, tree->m_Root); index != -1; index = Next(tree, index))
    {
        Links& node = manager->namedBindings.m_pElements[index];
        auto* namedListeners = reinterpret_cast<ListenerList*>(node.m_pad + 8);
        RemoveOne(*namedListeners, listener);
    }
}
} // namespace src_u0

// --- Merged from ce1_spec_large.cpp ---
namespace src_u1 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ClientModeShared::HandleSpectatorKeyInput.
// ---------------------------------------------------------------------------

namespace
{
struct Handle
{
    union
    {
        u32 raw;
        struct { u16 index, serial; };
    };
};
struct Info
{
    void* entity;
    unsigned serial;
    byte pad[20];
};
struct Engine
{
    struct Methods
    {
        void* slots[23];
        void (*Command)(Engine*, const char*);
        void* reserved[223];
        bool (*IsPlayingDemo)(Engine*);
        void* reserved248[5];
        bool (*Spectating)(Engine*);
        void* slot254;
        byte (*ViewMode)(Engine*);
    }* methods;
};
extern "C" Engine* g_Engine_14D415040;
extern "C" Handle g_Player_141732B04;
extern "C" Info g_Entities_141F33F58[];
extern "C" int ObserverMode_14066D190(void*);
extern "C" bool HasBinding_1405CD3B0(const char*, const char*);

static FORCEINLINE void* Player()
{
    u32 raw = g_Player_141732B04.raw;
    if (raw != 0xffffffff)
    {
        Info& info = g_Entities_141F33F58[u16(raw)];
        if (info.serial == g_Player_141732B04.serial)
            return info.entity;
    }
    return nullptr;
}

static FORCEINLINE bool Spectating()
{
    return g_Engine_14D415040->methods->Spectating(g_Engine_14D415040);
}
}

// @decomp va=0x1405cd470 symbol=HandleSpectatorKeyInput_1405CD470 status=cleaned name=ClientModeShared::HandleSpectatorKeyInput subsys=client_entities
extern "C" DECOMP_NOINLINE int HandleSpectatorKeyInput_1405CD470(void*, int down, int key, const char* binding)
{
    if (!down)
        return 1;
    int mode = ObserverMode_14066D190(Player());
    if (mode == 5 || mode == 6 || mode == 2)
    {
        if (((Spectating() && g_Engine_14D415040->methods->ViewMode(g_Engine_14D415040) == 1) ||
             !Spectating()) && !g_Engine_14D415040->methods->IsPlayingDemo(g_Engine_14D415040))
        {
            switch (key)
            {
            case 108:
            case 126:
                g_Engine_14D415040->methods->Command(g_Engine_14D415040, "spec_next");
                return 0;
            case 109:
            case 127:
                g_Engine_14D415040->methods->Command(g_Engine_14D415040, "spec_prev");
                return 0;
            case 110:
            case 116:
                if (Spectating())
                    g_Engine_14D415040->methods->Command(g_Engine_14D415040, "spec_mode");
                return 0;
            }
        }
    }
    if (binding && (HasBinding_1405CD3B0(binding, "+duck") || HasBinding_1405CD3B0(binding, "+strafe")))
        return 0;
    return 1;
}
} // namespace src_u1

// --- Merged from ce5_handle_query_large.cpp ---
namespace src_u2 {
// ---------------------------------------------------------------------------
// Source Engine client entities: ScriptGetPlayerString.
// ---------------------------------------------------------------------------

using namespace ScriptBinding;

namespace ClientHandleQuery
{
using Entity = u8;
struct Entry { Entity* entity; u32 serial; u8 reserved[20]; };
struct Handle { union { u32 raw; struct { u16 index, serial; }; }; };
extern Entry g_entries_141F33F58[];
extern Handle g_handle_141732B04;
extern const char g_empty_141324120[];
extern "C" void SQ_PushString_141061A50(VM*, const char*, int);

extern "C" const char* GetPlayerString_14066D5A0(Entity*);

static FORCEINLINE Entity* CurrentPlayer()
{
    u32 raw = g_handle_141732B04.raw;
    if (raw != 0xffffffff)
    {
        Entry& slot = g_entries_141F33F58[u16(raw)];
        if (slot.serial == static_cast<volatile u16&>(g_handle_141732B04.serial))
            return slot.entity;
    }
    return nullptr;
}

}

using namespace ClientHandleQuery;


// @decomp va=0x1407aa5f0 symbol=ScriptGetPlayerString_1407AA5F0 status=cleaned name=ScriptGetPlayerString subsys=client_entities
extern "C" DECOMP_NOINLINE int ScriptGetPlayerString_1407AA5F0(VM* vm)
{
    Entity* player = CurrentPlayer();
    const char* name = player ? GetPlayerString_14066D5A0(player) : g_empty_141324120;
    SQ_PushString_141061A50(vm, name, -1);
    return Finish(vm, 1);
}
} // namespace src_u2
