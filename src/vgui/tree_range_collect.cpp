#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct CUtlVecPtr {
    void** mem;              // +0x00
    s64 allocCount;          // +0x08
    s64 growSize;            // +0x10
    s32 size;                // +0x18
};
struct TreeRangeNode {
    u8 pad0[0x27c];
    s32 itemIndex;           // +0x27c
    u8 pad280[0x10];
    TreeRangeNode** children;// +0x290
    u8 pad298[0x10];
    s32 childCount;          // +0x2a8
    u8 pad2ac[4];
    u8 bExpanded;            // +0x2b0
};
extern "C" void CUtlVecPtr_AddToTail_14029f440(void* vec);
}

// @decomp va=0x140507180 symbol=TreeRange_CollectNodes status=cleaned name=TreeRange_CollectNodes subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TreeRange_CollectNodes(TreeRangeNode* node, CUtlVecPtr* out, bool* done, bool* started, s32 startIdx, s32 endIdx) {
    if (*started == true) {
        s32 idx = out->size;
        CUtlVecPtr_AddToTail_14029f440(out);
        out->mem[idx] = node;
        if (node->itemIndex == startIdx || node->itemIndex == endIdx) {
            *done = true;
            return;
        }
    } else if (node->itemIndex == startIdx || node->itemIndex == endIdx) {
        s32 idx = out->size;
        *started = true;
        CUtlVecPtr_AddToTail_14029f440(out);
        out->mem[idx] = node;
        if (startIdx == endIdx) {
            *done = true;
            return;
        }
    }

    if (node->bExpanded) {
        s32 n = node->childCount;
        s32 i = 0;
        while (i < n) {
            if (!*done)
                TreeRange_CollectNodes(node->children[i], out, done, started, startIdx, endIdx);
            i++;
        }
    }
}
