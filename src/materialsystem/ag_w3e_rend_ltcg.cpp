// @decomp-ltcg
// Rendering linked-list unlink helper with iterator safety check.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct RendRec64_w3e_rl {
    u8 data[64];
};

struct RendBlk64_w3e_rl {
    RendBlk64_w3e_rl* next;
    ptrdiff_t count;
    RendRec64_w3e_rl recs[1];
};

struct RendIter64_w3e_rl {
    RendBlk64_w3e_rl* block;
    ptrdiff_t index;
};

struct RendNode_w3e_rl {
    u8 pad00[0x30];
    RendNode_w3e_rl* next;
    RendNode_w3e_rl* prev;
};

struct RendList_w3e_rl {
    u8 pad00[0x18];
    RendNode_w3e_rl* head;
    RendNode_w3e_rl* tail;
    u8 pad28[8];
    s64 count;
    u8 pad38[8];
    RendIter64_w3e_rl it;
};

extern "C" RendList_w3e_rl g_RendList_w3e_rl;

static DECOMP_NOINLINE bool IsAfter64_w3e_rl(void*, const RendRec64_w3e_rl* r, const RendIter64_w3e_rl& it) {
    RendBlk64_w3e_rl* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count) {
        return false;
    }
    const RendRec64_w3e_rl* first = b->recs;
    if (r >= first && r < first + b->count) {
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    }
    for (b = b->next; b; b = b->next) {
        const RendRec64_w3e_rl* bf = b->recs;
        if (r >= bf && r < bf + b->count) {
            return true;
        }
    }
    return false;
}

// @decomp va=0x1403ddeb0 size=123 status=cleaned symbol=RendList_Unlink_3ddeb0_w3e
extern "C" DECOMP_NOINLINE void RendList_Unlink_3ddeb0_w3e(void*, RendNode_w3e_rl* node) {
    if (!node || IsAfter64_w3e_rl(&g_RendList_w3e_rl, reinterpret_cast<RendRec64_w3e_rl*>(node), g_RendList_w3e_rl.it)) {
        return;
    }
    if (node->next == node) {
        return;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        g_RendList_w3e_rl.head = node->prev;
    }
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        g_RendList_w3e_rl.tail = node->next;
    }
    node->prev = node;
    node->next = node;
    --g_RendList_w3e_rl.count;
}
