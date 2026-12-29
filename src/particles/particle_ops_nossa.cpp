// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier1/utl_tree_ops.h"
#include "tier0/platform.h"

// --- Merged from particle_ops_nossa.cpp ---
namespace ag_u0 {
// Source Engine particles: 8-bit CUtlRBTree rotations.

using namespace UtlTree;

namespace AgW4lTree8
{
template <typename TreeT, typename NodeT, typename IdxT, NodeT* (*LinksFn)(TreeT*, IdxT)>
static FORCEINLINE void RotateLeftByte(TreeT* self, IdxT elem)
{
    const IdxT invalid = static_cast<IdxT>(-1);
    IdxT right = LinksFn(self, elem)->m_Right;
    IdxT child = LinksFn(self, right)->m_Left;
    self->m_pElements[elem].m_Right = child;
    if (LinksFn(self, right)->m_Left != invalid)
        self->m_pElements[LinksFn(self, right)->m_Left].m_Parent = elem;

    u64 promoted;
    if (right != invalid)
    {
        IdxT oldParent = LinksFn(self, elem)->m_Parent;
        self->m_pElements[right].m_Parent = oldParent;
        promoted = right;
    }
    else
    {
        promoted = invalid;
    }

    if (elem != self->m_Root)
    {
        IdxT left = LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Left;
        IdxT parent = LinksFn(self, elem)->m_Parent;
        NodeT* nodes = self->m_pElements;
        if (left == elem)
            nodes[parent].m_Left = right;
        else
            nodes[parent].m_Right = right;
    }
    else
    {
        self->m_Root = right;
    }
    self->m_pElements[promoted].m_Left = elem;
    if (elem != invalid)
        self->m_pElements[elem].m_Parent = right;
}

template <typename TreeT, typename NodeT, typename IdxT, NodeT* (*LinksFn)(TreeT*, IdxT)>
static FORCEINLINE void RotateRightByte(TreeT* self, IdxT elem)
{
    const IdxT invalid = static_cast<IdxT>(-1);
    IdxT left = LinksFn(self, elem)->m_Left;
    IdxT child = LinksFn(self, left)->m_Right;
    self->m_pElements[elem].m_Left = child;
    if (LinksFn(self, left)->m_Right != invalid)
    {
        IdxT childIndex = LinksFn(self, left)->m_Right;
        self->m_pElements[childIndex].m_Parent = elem;
    }

    u64 promoted;
    if (left != invalid)
    {
        IdxT oldParent = LinksFn(self, elem)->m_Parent;
        self->m_pElements[left].m_Parent = oldParent;
        promoted = left;
    }
    else
    {
        promoted = invalid;
    }

    if (elem != self->m_Root)
    {
        IdxT right = LinksFn(self, LinksFn(self, elem)->m_Parent)->m_Right;
        IdxT parent = LinksFn(self, elem)->m_Parent;
        NodeT* nodes = self->m_pElements;
        if (right == elem)
            nodes[parent].m_Right = left;
        else
            nodes[parent].m_Left = left;
    }
    else
    {
        self->m_Root = left;
    }
    self->m_pElements[promoted].m_Right = elem;
    if (elem != invalid)
        self->m_pElements[elem].m_Parent = left;
}
} // namespace AgW4lTree8

extern "C" RBNode<u8, 24>* TreeLinksByte_140F3F8A0(CUtlRBTree<u8, 24>*, u8);

// @decomp va=0x140f41610 symbol=Tree_RotateLeftByte_140F41610 status=cleaned name=sub_140f41610 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateLeftByte_140F41610(CUtlRBTree<u8, 24>* self, u8 elem)
{
    AgW4lTree8::RotateLeftByte<CUtlRBTree<u8, 24>, RBNode<u8, 24>, u8, TreeLinksByte_140F3F8A0>(self, elem);
}

// @decomp va=0x140f41750 symbol=Tree_RotateRightByte_140F41750 status=cleaned name=sub_140f41750 subsys=particles
extern "C" DECOMP_NOINLINE void Tree_RotateRightByte_140F41750(CUtlRBTree<u8, 24>* self, u8 elem)
{
    AgW4lTree8::RotateRightByte<CUtlRBTree<u8, 24>, RBNode<u8, 24>, u8, TreeLinksByte_140F3F8A0>(self, elem);
}
} // namespace ag_u0

// --- Merged from particle_ops_nossa_2.cpp ---
namespace ag_u1 {
// Server entity inventory lookup by weapon category.

namespace
{
struct Entity;
struct Entry { Entity* entity; u32 serial; u8 reserved[0x24]; };
static_assert(sizeof(Entry) == 0x30, "Entry size");
struct WeaponData { u8 gap[0x264]; int category; };
struct WeaponInfo { u8 gap[16]; WeaponData* data; };
struct Methods { void* gap[0xA18 / 8]; bool (*accept)(Entity*, Entity*, int); };
struct Inventory { u32 normal[9]; };
struct Entity
{
    Methods* methods;
    u8 gap1[0x1688];
    Inventory inventory;
    u8 gap2[0x2948 - 0x16b4];
    u16 weaponIndex;
};
} // namespace

extern "C" Entry g_EntInfos_14241F1A8[];
extern "C" WeaponInfo* g_Weapons_142391238;

// @decomp va=0x140b548e0 symbol=ParticleEnt_FindWeaponCategory2_140B548E0 status=cleaned name=ParticleEnt_FindWeaponCategory2 subsys=particles
extern "C" DECOMP_NOINLINE Entity* ParticleEnt_FindWeaponCategory2_140B548E0(Entity* self)
{
    for (s64 slot = 0; slot < 9; ++slot)
    {
        int i = int(slot);
        if (u32(i) >= 9)
            continue;
        u32 handle = self->inventory.normal[i];
        if (handle == ~0u)
            continue;
        u16 idx = u16(handle);
        if (g_EntInfos_14241F1A8[idx].serial != (handle >> 16))
            continue;
        Entity* weapon = g_EntInfos_14241F1A8[idx].entity;
        if (weapon && g_Weapons_142391238[weapon->weaponIndex].data->category == 2 &&
            self->methods->accept(self, weapon, 0))
            return weapon;
    }
    return nullptr;
}
} // namespace ag_u1
