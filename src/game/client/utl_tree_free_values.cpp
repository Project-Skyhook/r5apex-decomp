// @decomp-flags /d2ssa-sdsu-trees-
#include "tier1/utl_tree_free_values.h"

using namespace TreeValueCleanup;
using Index = int;
using TreeType = UtlTree::CUtlRBTree<Index, 32>;
using Node = UtlTree::RBNode<Index, 32>;

extern "C" Node* TreeLinks_140711BF0(TreeType*, Index);
extern "C" void TreeClear_14070D4B0(TreeType*);

// @decomp va=0x140709f90 symbol=TreeFreeValues_140709F90 status=matched name=sub_140709f90 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_140709F90(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140711BF0, TreeClear_14070D4B0>(tree);
}

extern "C" Node* TreeLinks_140711EC0(TreeType*, Index);
extern "C" void TreeClear_14070F460(TreeType*);

// @decomp va=0x14070f2c0 symbol=TreeFreeValues_14070F2C0 status=matched name=sub_14070f2c0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_14070F2C0(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140711EC0, TreeClear_14070F460>(tree);
}

extern "C" Node* TreeLinks_140711F50(TreeType*, Index);
extern "C" void TreeClear_14070F690(TreeType*);

// @decomp va=0x14070f4f0 symbol=TreeFreeValues_14070F4F0 status=matched name=sub_14070f4f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_14070F4F0(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140711F50, TreeClear_14070F690>(tree);
}

extern "C" Node* TreeLinks_1407122B0(TreeType*, Index);
extern "C" void TreeClear_140712220(TreeType*);

// @decomp va=0x14070f950 symbol=TreeFreeValues_14070F950 status=matched name=sub_14070f950 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_14070F950(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_1407122B0, TreeClear_140712220>(tree);
}

extern "C" Node* TreeLinks_1407127A0(TreeType*, Index);
extern "C" void TreeClear_140712710(TreeType*);

// @decomp va=0x14070fdb0 symbol=TreeFreeValues_14070FDB0 status=matched name=sub_14070fdb0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_14070FDB0(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_1407127A0, TreeClear_140712710>(tree);
}


using Tree_u16_24 = UtlTree::CUtlRBTree<u16, 24>;
using Node_u16_24 = UtlTree::RBNode<u16, 24>;

using Tree_u16_72 = UtlTree::CUtlRBTree<u16, 72>;
using Node_u16_72 = UtlTree::RBNode<u16, 72>;

extern "C" Node_u16_72* TreeLinks_1406BAB90(Tree_u16_72*, u16);
extern "C" void TreeClear_1406BAAD0(Tree_u16_72*);

// @decomp va=0x1406b6f60 symbol=TreeFreeValues_1406B6F60 status=matched name=sub_1406b6f60 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_1406B6F60(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_72*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 72, TreeLinks_1406BAB90, TreeClear_1406BAAD0>(tree);
}

extern "C" Node_u16_24* TreeLinks_1407B6720(Tree_u16_24*, u16);
extern "C" void TreeClear_1407B3FA0(Tree_u16_24*);

// @decomp va=0x1407b3de0 symbol=TreeFreeValues_1407B3DE0 status=matched name=sub_1407b3de0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_1407B3DE0(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_1407B6720, TreeClear_1407B3FA0>(tree);
}

extern "C" Node_u16_24* TreeLinks_1407B6AE0(Tree_u16_24*, u16);
extern "C" void TreeClear_1407B6A20(Tree_u16_24*);

// @decomp va=0x1407b4110 symbol=TreeFreeValues_1407B4110 status=matched name=sub_1407b4110 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_1407B4110(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_1407B6AE0, TreeClear_1407B6A20>(tree);
}

extern "C" Node_u16_24* TreeLinks_1407B7180(Tree_u16_24*, u16);
extern "C" void TreeClear_1407B70C0(Tree_u16_24*);

// @decomp va=0x1407b4820 symbol=TreeFreeValues_1407B4820 status=matched name=sub_1407b4820 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_1407B4820(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_1407B7180, TreeClear_1407B70C0>(tree);
}

using Tree_int_56 = UtlTree::CUtlRBTree<int, 56>;
using Node_int_56 = UtlTree::RBNode<int, 56>;

extern "C" Node_int_56* TreeLinks_1406BA860(Tree_int_56*, int);
extern "C" void TreeClear_1406BA700(Tree_int_56*);

// @decomp va=0x1406b6d50 symbol=TreeFreeValues_1406B6D50 status=matched name=sub_1406b6d50 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_1406B6D50(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_int_56*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 56, TreeLinks_1406BA860, TreeClear_1406BA700>(tree);
}

using Tree_u16_32 = UtlTree::CUtlRBTree<u16, 32>;
using Node_u16_32 = UtlTree::RBNode<u16, 32>;

extern "C" Node_u16_32* TreeLinks_1407B6C50(Tree_u16_32*, u16);
extern "C" void TreeClear_1407B6B90(Tree_u16_32*);

// @decomp va=0x1407b4340 symbol=TreeFreeValues_1407B4340 status=matched name=sub_1407b4340 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_1407B4340(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_32*>(receiver);
    // Keep the receiver's home slot separate from the saved registers.
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 32, TreeLinks_1407B6C50, TreeClear_1407B6B90>(tree);
}


extern "C" void Destroy_14070B2E0(void*);
extern "C" void SizedDelete_14117FCF0(void*, size_t);
extern "C" void TreeClear_14070D740(TreeType*);
extern "C" void TreeClear_1407B29C0(Tree_u16_24*);

namespace
{
template<size_t Size, void (*Destroy)(void*) = nullptr>
struct OwnedPayload
{
    static FORCEINLINE void Release(u8* fields)
    {
        void* value = reinterpret_cast<void**>(fields)[1];
        if (value)
        {
            if (Destroy)
                Destroy(value);
            SizedDelete_14117FCF0(value, Size);
        }
    }
};
}

// @decomp va=0x14070a3f0 symbol=TreeFreeValues_14070A3F0 status=matched name=sub_14070a3f0 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_14070A3F0(u64 receiver)
{
    auto* tree = reinterpret_cast<TreeType*>(receiver);
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<int, 32, TreeLinks_140711EC0, TreeClear_14070D740,
               OwnedPayload<0xd0, Destroy_14070B2E0>>(tree);
}

// @decomp va=0x1407a1a10 symbol=TreeFreeValues_1407A1A10 status=matched name=sub_1407a1a10 subsys=client_entities
extern "C" DECOMP_NOINLINE void TreeFreeValues_1407A1A10(u64 receiver)
{
    auto* tree = reinterpret_cast<Tree_u16_24*>(receiver);
    _addcarry_u64(0, receiver, 0, &receiver);
    FreeValues<u16, 24, TreeLinks_1407B6720, TreeClear_1407B29C0, OwnedPayload<0x28>>(tree);
}
