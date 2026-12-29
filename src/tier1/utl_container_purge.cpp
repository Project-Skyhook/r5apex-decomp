// Source Engine tier1: UtlRBTree purge instantiations clearing nodes and freeing backing memory.
#include "tier1/utl_buffer_purge.h"

extern "C" void ClearTree_1402264B0(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x140224700 symbol=PurgeTree_140224700 status=cleaned name=UtlRBTree::Purge_140224700 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTree_140224700(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_1402264B0(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_14026B460(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x14026a680 symbol=PurgeTree_14026A680 status=cleaned name=UtlRBTree::Purge_14026A680 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTree_14026A680(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_14026B460(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140362F10(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x140362c90 symbol=PurgeTree_140362C90 status=cleaned name=UtlRBTree::Purge_140362C90 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void PurgeTree_140362C90(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_140362F10(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140362FA0(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x140362ea0 symbol=PurgeTree_140362EA0 status=cleaned name=UtlRBTree::Purge_140362EA0 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void PurgeTree_140362EA0(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_140362FA0(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_14048A9B0(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x14048a940 symbol=PurgeTree_14048A940 status=cleaned name=UtlRBTree::Purge_14048A940 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeTree_14048A940(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_14048A9B0(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_1404D4DE0(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x1404d51b0 symbol=PurgeTree_1404D51B0 status=cleaned name=UtlRBTree::Purge_1404D51B0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeTree_1404D51B0(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_1404D4DE0(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_1406BA700(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x1406b6ef0 symbol=PurgeTree_1406B6EF0 status=cleaned name=UtlRBTree::Purge_1406B6EF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1406B6EF0(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_1406BA700(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_14070F460(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x14070d740 symbol=PurgeTree_14070D740 status=cleaned name=UtlRBTree::Purge_14070D740 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_14070D740(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_14070F460(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_14070F690(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x14070d7b0 symbol=PurgeTree_14070D7B0 status=cleaned name=UtlRBTree::Purge_14070D7B0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_14070D7B0(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_14070F690(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140712220(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x14070faf0 symbol=PurgeTree_14070FAF0 status=cleaned name=UtlRBTree::Purge_14070FAF0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_14070FAF0(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_140712220(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140712710(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x14070ff50 symbol=PurgeTree_14070FF50 status=cleaned name=UtlRBTree::Purge_14070FF50 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_14070FF50(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_140712710(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140A6D760(ContainerPurge::Tree<u32>* tree);

// @decomp va=0x140a6d7f0 symbol=PurgeTree_140A6D7F0 status=cleaned name=UtlRBTree::Purge_140A6D7F0 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void PurgeTree_140A6D7F0(ContainerPurge::Tree<u32>* tree)
{
    ClearTree_140A6D760(tree);
    tree->freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140F35B90(ContainerPurge::Tree<u8>* tree);

// @decomp va=0x140f35c40 symbol=PurgeTree_140F35C40 status=cleaned name=UtlRBTree::Purge_140F35C40 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void PurgeTree_140F35C40(ContainerPurge::Tree<u8>* tree)
{
    ClearTree_140F35B90(tree);
    tree->freeHead = static_cast<u8>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u8>(-1);
}

extern "C" void ClearTree_1401E9D70(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x1401e9bb0 symbol=PurgeTree_1401E9BB0 status=cleaned name=UtlRBTree::Purge_1401E9BB0 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTree_1401E9BB0(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_1401E9D70(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_1403E6FA0(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x1403e73f0 symbol=PurgeTree_1403E73F0 status=cleaned name=UtlRBTree::Purge_1403E73F0 subsys=rendering
extern "C" DECOMP_NOINLINE void PurgeTree_1403E73F0(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_1403E6FA0(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_14052DB10(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x14052de30 symbol=PurgeTree_14052DE30 status=cleaned name=UtlRBTree::Purge_14052DE30 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeTree_14052DE30(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_14052DB10(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_1406BAAD0(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x1406b7120 symbol=PurgeTree_1406B7120 status=cleaned name=UtlRBTree::Purge_1406B7120 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1406B7120(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_1406BAAD0(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_1407B3FA0(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x1407b29c0 symbol=PurgeTree_1407B29C0 status=cleaned name=UtlRBTree::Purge_1407B29C0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1407B29C0(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_1407B3FA0(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_1407B6A20(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x1407b42d0 symbol=PurgeTree_1407B42D0 status=cleaned name=UtlRBTree::Purge_1407B42D0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1407B42D0(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_1407B6A20(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_1407B6B90(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x1407b4500 symbol=PurgeTree_1407B4500 status=cleaned name=UtlRBTree::Purge_1407B4500 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1407B4500(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_1407B6B90(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_1407B70C0(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x1407b49e0 symbol=PurgeTree_1407B49E0 status=cleaned name=UtlRBTree::Purge_1407B49E0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1407B49E0(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_1407B70C0(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}

extern "C" void ClearTree_140E7FDA0(ContainerPurge::Tree<u16>* tree);

// @decomp va=0x140e7eb20 symbol=PurgeTree_140E7EB20 status=cleaned name=UtlRBTree::Purge_140E7EB20 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeTree_140E7EB20(ContainerPurge::Tree<u16>* tree)
{
    ClearTree_140E7FDA0(tree);
    tree->freeHead = static_cast<u16>(-1);
    BufferCleanup::Purge(tree->memory);
    tree->lastAllocated = static_cast<u16>(-1);
}
