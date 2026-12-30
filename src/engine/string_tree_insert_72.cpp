#include "tier0/platform.h"
#include <string.h>

namespace
{
struct StrKeyRec
{
    u32 field00;        // +0x00
    u32 pad04;
    const char* ptr;    // +0x08
    u8 pad10[0x10];
    u64 cap;            // +0x20
    u32 field28;        // +0x28
    u32 pad2c;
    u8 vec30[0x10];     // +0x30
};

struct StrTreeNode48
{
    u16 left;           // +0x00
    u16 right;          // +0x02
    u16 parent;         // +0x04
    u16 tag;            // +0x06
    u32 field08;        // +0x08
    u32 pad0c;
    u64 stringStorage[4];     // +0x10
    u32 field30;        // +0x30
    u32 pad34;
    u8 vec38[0x10];     // +0x38
};

struct StrTree48
{
    bool (__fastcall* less)(const StrKeyRec* a, const void* b); // +0x00
    StrTreeNode48* mem; // +0x08
    u16 allocCount;     // +0x10
    u8 pad12[0x0e];
    u16 root;           // +0x20
    u16 numElements;    // +0x22
};
extern "C" {
    StrTreeNode48* GetTreeNode_14026BF70(StrTree48* t, u16 idx);
    u16 AllocateTreeNode_14026BD70(StrTree48* t);
    void Rebalance_14026EA90(StrTree48* t, u16 idx);
    void CUtlString_SetDirect_14047FA30(void* dst, const char* src, size_t len);
}
}

// @decomp va=0x140269f80 symbol=StrTree48_Insert status=cleaned name=StrTree48_Insert subsys=engine_core
extern "C" DECOMP_NOINLINE u16 StrTree48_Insert(StrTree48* self, const StrKeyRec* rec)
{
    u16 cur = self->root;
    u16 parent = 0xffff;
    bool leftChild = false;
    while (cur != 0xffff)
    {
        parent = cur;
        bool isLess = self->less(rec, &self->mem[cur].field08);
        StrTreeNode48* n = GetTreeNode_14026BF70(self, cur);
        if (isLess)
        {
            cur = n->left;
            leftChild = true;
        }
        else
        {
            cur = n->right;
            leftChild = false;
        }
    }
    u16 idx = AllocateTreeNode_14026BD70(self);
    StrTreeNode48* node = &self->mem[idx];
    node->parent = parent;
    node->left = 0xffff;
    node->right = 0xffff;
    node->tag = 0;
    if (parent != 0xffff)
    {
        if (leftChild)
            self->mem[parent].left = idx;
        else
            self->mem[parent].right = idx;
    }
    else
    {
        self->root = idx;
    }
    Rebalance_14026EA90(self, idx);
    ++self->numElements;
    StrTreeNode48* dst = &self->mem[idx];
    dst->field08 = rec->field00;
    auto* words = dst->stringStorage;
    words[3] = words[2] = words[1] = words[0] = 0;

    const char* s;
    if (!rec->cap)
        s = "";
    else
        s = rec->ptr;
    size_t len = s ? strlen(s) + 1 : 0;
    CUtlString_SetDirect_14047FA30(dst->stringStorage, s, len);
    dst->field30 = rec->field28;
    memcpy(dst->vec38, rec->vec30, sizeof(dst->vec38));
    return idx;
}
