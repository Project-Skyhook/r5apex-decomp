// @decomp-ltcg
// Physics linked-list unlink helper with iterator safety check.

#include <stddef.h>
#include <stdint.h>

typedef unsigned char u8;
typedef long long s64;

#define DECOMP_NOINLINE __declspec(noinline)

struct PhysRec32_w3e_pl {
    u8 data[32];
};

struct PhysBlk32_w3e_pl {
    PhysBlk32_w3e_pl* next;
    ptrdiff_t count;
    PhysRec32_w3e_pl recs[1];
};

struct PhysIter32_w3e_pl {
    PhysBlk32_w3e_pl* block;
    ptrdiff_t index;
};

struct PhysNode_w3e_pl {
    u8 pad00[0x10];
    PhysNode_w3e_pl* next;
    PhysNode_w3e_pl* prev;
};

struct PhysList_w3e_pl {
    u8 pad00[0x18];
    PhysNode_w3e_pl* head;
    PhysNode_w3e_pl* tail;
    u8 pad28[8];
    s64 count;
    u8 pad38[8];
    PhysIter32_w3e_pl it;
};

static DECOMP_NOINLINE bool IsAfter32_w3e_pl(void*, const PhysRec32_w3e_pl* r, const PhysIter32_w3e_pl& it) {
    PhysBlk32_w3e_pl* b = it.block;
    if (!b || it.index < 0 || it.index >= b->count) {
        return false;
    }
    const PhysRec32_w3e_pl* first = b->recs;
    if (r >= first && r < first + b->count) {
        return reinterpret_cast<intptr_t>(r) > reinterpret_cast<intptr_t>(b->recs + it.index);
    }
    for (b = b->next; b; b = b->next) {
        const PhysRec32_w3e_pl* bf = b->recs;
        if (r >= bf && r < bf + b->count) {
            return true;
        }
    }
    return false;
}

// @decomp va=0x14059a610 size=111 status=cleaned symbol=PhysList_Unlink_59a610_w3e
extern "C" DECOMP_NOINLINE void PhysList_Unlink_59a610_w3e(PhysList_w3e_pl* self, PhysNode_w3e_pl* node) {
    if (!node || IsAfter32_w3e_pl(self, reinterpret_cast<PhysRec32_w3e_pl*>(node), self->it)) {
        return;
    }
    if (node->next == node) {
        return;
    }
    if (node->next) {
        node->next->prev = node->prev;
    } else {
        self->head = node->prev;
    }
    if (node->prev) {
        node->prev->next = node->next;
    } else {
        self->tail = node->next;
    }
    node->prev = node;
    node->next = node;
    --self->count;
}
