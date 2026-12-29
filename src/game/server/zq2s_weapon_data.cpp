// @decomp-ltcg
#include <new>
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct WeaponData
{
    u16 index;
};

struct Key
{
    const char* name;
    WeaponData* data;
};

struct Node
{
    u16 left, right, parent, tag;
    Key key;

    FORCEINLINE explicit Node(u16 parentIndex) : parent(parentIndex)
    {
        left = 0xffff;
        right = 0xffff;
        tag = 0;
    }
};

extern "C"
{
    extern bool (*g_Less_142391230)(const Key*, const Key*);
    extern Node* g_Nodes_142391238;
    extern u16 g_Root_142391250, g_Count_142391252;

    WeaponData* AllocateWeaponData_140C72BC0();
    const char* CopyWeaponName_1401B3310(const char*);
    u16 AllocTreeNode_140C913A0();
    void BalanceTree_140C922B0(void*, u16);
}

static DECOMP_NOINLINE Node* TreeLinks_140C915A0(void*, u16 index)
{
    struct Sentinel
    {
        u16 left, right, parent, color;

        Sentinel()
        {
            _ReadWriteBarrier();
            left = 0xffff;
            right = 0xffff;
            parent = 0xffff;
            color = 1;
        }
    };
    static Sentinel nil;
    return index == 0xffff ? reinterpret_cast<Node*>(&nil) : &g_Nodes_142391238[index];
}

static DECOMP_NOINLINE void BalanceWeaponTree_140C922B0(void*, u16 index)
{
    BalanceTree_140C922B0(nullptr, index);
}
}

// @decomp va=0x140c72d90 symbol=FindOrAddWeaponData_140C72D90 status=cleaned name=FindOrAddWeaponData subsys=server_and_world
extern "C" DECOMP_NOINLINE u16 FindOrAddWeaponData_140C72D90(const char* name)
{
    constexpr u16 invalid = 0xffff;
    Key key;
    if (name)
    {
        key.name = name;
        auto index = g_Root_142391250;
        if (index != invalid)
        {
            do
            {
                if (g_Less_142391230(&key, &g_Nodes_142391238[index].key))
                {
                    index = TreeLinks_140C915A0(nullptr, index)->left;
                    continue;
                }
                if (!g_Less_142391230(&g_Nodes_142391238[index].key, &key))
                    break;
                index = TreeLinks_140C915A0(nullptr, index)->right;
            } while (index != invalid);
            if (index != invalid)
                return index;
        }
    }

    auto* data = AllocateWeaponData_140C72BC0();
    key.name = CopyWeaponName_1401B3310(name);
    key.data = data;
    auto index = g_Root_142391250;
    u16 parent = invalid;
    bool left = false;
    while (index != invalid)
    {
        parent = index;
        if (g_Less_142391230(&key, &g_Nodes_142391238[index].key))
        {
            left = true;
            index = TreeLinks_140C915A0(nullptr, index)->left;
        }
        else
        {
            left = false;
            index = TreeLinks_140C915A0(nullptr, index)->right;
        }
    }

    const u16 added = AllocTreeNode_140C913A0();
    new (&g_Nodes_142391238[added]) Node(parent);
    _ReadWriteBarrier();
    if (parent != invalid)
    {
        Node& previous = static_cast<Node* volatile&>(g_Nodes_142391238)[parent];
        if (left)
            previous.left = added;
        else
            previous.right = added;
    }
    else
        g_Root_142391250 = added;

    BalanceWeaponTree_140C922B0(nullptr, added);
    Node& stored = static_cast<Node* volatile&>(g_Nodes_142391238)[added];
    auto nameCopy = static_cast<volatile Key&>(key).name;
    ++g_Count_142391252;
    stored.key.name = nameCopy;
    stored.key.data = static_cast<volatile Key&>(key).data;
    data->index = added;
    return added;
}
