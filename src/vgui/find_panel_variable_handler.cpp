#include "tier0/platform.h"

extern "C" void* RBTree_GetGlobal_1404cf280();
extern "C" s32* RBTree_GetLinks_1404d52e0(void* tree, s32 node);

namespace {
struct RBTreeGlobalNode {
    u8 pad0[0x10];
    const void* key;         // +0x10
    void* val;               // +0x18
};

struct RBTreeGlobal {
    bool (*less)(const void** a, const void** b); // +0x00
    RBTreeGlobalNode* mem;   // +0x08
    u8 pad10[0x10];
    s32 root;                // +0x20
};

static __forceinline s32 FindNode(RBTreeGlobal* tree, const void* input) {
    struct alignas(16) Lookup { const void* key; };
    Lookup probe{input};
    s32 node = tree->root;
    while (node != -1) {
        if (tree->less(&probe.key, &tree->mem[node].key)) {
            node = RBTree_GetLinks_1404d52e0(tree, node)[0];
        } else if (tree->less(&tree->mem[node].key, &probe.key)) {
            node = RBTree_GetLinks_1404d52e0(tree, node)[1];
        } else {
            break;
        }
    }
    return node;
}

}

// @decomp va=0x1404cf2e0 symbol=FindPanelVariableHandler_1404CF2E0 status=cleaned subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void* FindPanelVariableHandler_1404CF2E0(const void* key) {
    RBTreeGlobal* tree = static_cast<RBTreeGlobal*>(RBTree_GetGlobal_1404cf280());
    s32 node = key ? FindNode(tree, key) : -1;
    RBTree_GetGlobal_1404cf280();
    if (node == -1)
        return nullptr;

    tree = static_cast<RBTreeGlobal*>(RBTree_GetGlobal_1404cf280());
    return tree->mem[node].val;
}
