// @decomp-flags /d2ssa-sdsu-trees- /d2SSAOptimizer-
#include "tier1/utl_buffer_purge.h"

extern "C" void ClearTree_14026B600();
extern ContainerPurge::Tree<u32> g_tree_14173CB90;

// @decomp va=0x14026a870 symbol=PurgeTree_14026A870 status=matched name=sub_14026a870 subsys=engine_core
extern "C" DECOMP_NOINLINE void PurgeTree_14026A870()
{
    ClearTree_14026B600();
    g_tree_14173CB90.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_14173CB90.memory);
    g_tree_14173CB90.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_1404D5220();
extern ContainerPurge::Tree<u32> g_tree_1428657C0;

// @decomp va=0x1404d50b0 symbol=PurgeTree_1404D50B0 status=matched name=sub_1404d50b0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeTree_1404D50B0()
{
    ClearTree_1404D5220();
    g_tree_1428657C0.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_1428657C0.memory);
    g_tree_1428657C0.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_1404D4D20();
extern ContainerPurge::Tree<u32> g_tree_142865800;

// @decomp va=0x1404d5130 symbol=PurgeTree_1404D5130 status=matched name=sub_1404d5130 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeTree_1404D5130()
{
    ClearTree_1404D4D20();
    g_tree_142865800.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_142865800.memory);
    g_tree_142865800.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_14053BF20();
extern ContainerPurge::Tree<u32> g_tree_141F0B0D0;

// @decomp va=0x14053bfd0 symbol=PurgeTree_14053BFD0 status=matched name=sub_14053bfd0 subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void PurgeTree_14053BFD0()
{
    ClearTree_14053BF20();
    g_tree_141F0B0D0.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_141F0B0D0.memory);
    g_tree_141F0B0D0.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_14070F210();
extern ContainerPurge::Tree<u32> g_tree_1422D3B30;

// @decomp va=0x14070d6c0 symbol=PurgeTree_14070D6C0 status=matched name=sub_14070d6c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_14070D6C0()
{
    ClearTree_14070F210();
    g_tree_1422D3B30.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_1422D3B30.memory);
    g_tree_1422D3B30.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_14070F8A0();
extern ContainerPurge::Tree<u32> g_tree_1422C8CF0;

// @decomp va=0x14070d820 symbol=PurgeTree_14070D820 status=matched name=sub_14070d820 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_14070D820()
{
    ClearTree_14070F8A0();
    g_tree_1422C8CF0.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_1422C8CF0.memory);
    g_tree_1422C8CF0.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_1408FE960();
extern ContainerPurge::Tree<u32> g_tree_142323380;

// @decomp va=0x1408fff20 symbol=PurgeTree_1408FFF20 status=matched name=sub_1408fff20 subsys=client_entities
extern "C" DECOMP_NOINLINE void PurgeTree_1408FFF20()
{
    ClearTree_1408FE960();
    g_tree_142323380.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_142323380.memory);
    g_tree_142323380.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140C8DC60();
extern ContainerPurge::Tree<u32> g_tree_14238CDD0;

// @decomp va=0x140c8f9f0 symbol=PurgeTree_140C8F9F0 status=matched name=sub_140c8f9f0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeTree_140C8F9F0()
{
    ClearTree_140C8DC60();
    g_tree_14238CDD0.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_14238CDD0.memory);
    g_tree_14238CDD0.lastAllocated = static_cast<u32>(-1);
}

extern "C" void ClearTree_140E7CEC0();
extern ContainerPurge::Tree<u32> g_tree_1427BA0D0;

// @decomp va=0x140e7cf80 symbol=PurgeTree_140E7CF80 status=matched name=sub_140e7cf80 subsys=server_and_world
extern "C" DECOMP_NOINLINE void PurgeTree_140E7CF80()
{
    ClearTree_140E7CEC0();
    g_tree_1427BA0D0.freeHead = static_cast<u32>(-1);
    BufferCleanup::Purge(g_tree_1427BA0D0.memory);
    g_tree_1427BA0D0.lastAllocated = static_cast<u32>(-1);
}

extern "C" const u8 VectorBaseTable_141329E00[];

// @decomp va=0x1401fb290 symbol=DestroyVectorOwner_1401FB290 status=matched name=sub_1401fb290 subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_1401FB290(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x20);
    *reinterpret_cast<int*>(self + 0x38) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_141329E00;
}

extern "C" const u8 VectorBaseTable_14132A0D0[];

// @decomp va=0x1401fb5b0 symbol=DestroyVectorOwner_1401FB5B0 status=matched name=sub_1401fb5b0 subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_1401FB5B0(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x10);
    *reinterpret_cast<int*>(self + 0x28) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_14132A0D0;
}

extern "C" const u8 VectorBaseTable_141329A98[];

// @decomp va=0x140259fe0 symbol=DestroyVectorOwner_140259FE0 status=matched name=sub_140259fe0 subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140259FE0(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x10);
    *reinterpret_cast<int*>(self + 0x28) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_141329A98;
}

// @decomp va=0x14025a550 symbol=DestroyVectorOwner_14025A550 status=matched name=sub_14025a550 subsys=engine_core
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_14025A550(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x28);
    *reinterpret_cast<int*>(self + 0x40) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_141329A98;
}

// @decomp va=0x1402bd570 symbol=DestroyVectorOwner_1402BD570 status=matched name=sub_1402bd570 subsys=network
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_1402BD570(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x28);
    *reinterpret_cast<int*>(self + 0x40) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_141329E00;
}

extern "C" const u8 VectorBaseTable_1413A9260[];

// @decomp va=0x14058ad60 symbol=DestroyVectorOwner_14058AD60 status=matched name=sub_14058ad60 subsys=physics
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_14058AD60(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x10);
    *reinterpret_cast<int*>(self + 0x28) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_1413A9260;
}

// @decomp va=0x1406e4cd0 symbol=DestroyVectorOwner_1406E4CD0 status=matched name=sub_1406e4cd0 subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_1406E4CD0(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 8);
    *reinterpret_cast<int*>(self + 0x20) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_141329A98;
}

extern "C" const u8 VectorBaseTable_14132A030[];

// @decomp va=0x140716530 symbol=DestroyVectorOwner_140716530 status=matched name=sub_140716530 subsys=client_entities
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140716530(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x28);
    *reinterpret_cast<u64*>(self + 0xc8) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_14132A030;
}

// @decomp va=0x140d7f5b0 symbol=DestroyVectorOwner_140D7F5B0 status=matched name=sub_140d7f5b0 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140D7F5B0(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x10);
    *reinterpret_cast<int*>(self + 0x28) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_14132A030;
}

// @decomp va=0x140e28270 symbol=DestroyVectorOwner_140E28270 status=matched name=sub_140e28270 subsys=server_and_world
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140E28270(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x10);
    *reinterpret_cast<int*>(self + 0x28) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_141329A98;
}

extern "C" const u8 VectorBaseTable_141510548[];

// @decomp va=0x140e81700 symbol=DestroyVectorOwner_140E81700 status=matched name=sub_140e81700 subsys=ai_and_nav
extern "C" DECOMP_NOINLINE void DestroyVectorOwner_140E81700(u8* self)
{
    auto& memory = *reinterpret_cast<BufferCleanup::Buffer*>(self + 0x18);
    *reinterpret_cast<int*>(self + 0x30) = 0;
    // Both the vector and its storage release any owned allocation.
    BufferCleanup::Purge(memory);
    BufferCleanup::Purge(memory);
    *reinterpret_cast<const u8**>(self) = VectorBaseTable_141510548;
}
