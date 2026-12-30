// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct LinkOwner
{
    u8 pad00[0x4288];
    struct IntrusiveNode* head;
};

struct RefObj
{
    u8 pad00[0x28];
    u32 flags;      // +0x28
    u32 field2c;    // +0x2c
    u64 field30;    // +0x30
};

struct IntrusiveNode
{
    void* vtable;           // +0x00
    s32 index;              // +0x08
    u32 pad0c;
    RefObj* ref;            // +0x10
    u8 pad18[0x10];
    IntrusiveNode* next;    // +0x28
    IntrusiveNode* prev;    // +0x30
    LinkOwner* owner;       // +0x38
};

extern "C" void* g_VtblNode_1414D61B8[];
extern "C" void* g_VtblBase_1414D5BC0[];

static FORCEINLINE void UnlinkChainNode(IntrusiveNode** root, IntrusiveNode* self)
{
    if (self->prev)
        self->prev->next = self->next;
    else
        *root = self->next;

    if (self->next)
        self->next->prev = self->prev;

    self->next = nullptr;
    self->prev = nullptr;
}

static DECOMP_NOINLINE void UnlinkNodeDtor_140B35EF0(IntrusiveNode* self)
{
    self->vtable = g_VtblNode_1414D61B8;
    if (self->index >= 0)
        UnlinkChainNode(&self->owner->head, self);

    self->vtable = g_VtblBase_1414D5BC0;
    if (self->ref)
    {
        self->ref->flags = 0x1000001u;
        self->ref->field2c = 0;
        self->ref->field30 = 0;
    }
}
}

extern "C" void operator_delete_14117FCF0(void*, size_t);

// @decomp va=0x140b36130 size=42 status=cleaned symbol=SQStructInstance_DeletingDtor_140B36130 name=SQStructInstance::vector_deleting_dtor subsys=particles
extern "C" DECOMP_NOINLINE void* SQStructInstance_DeletingDtor_140B36130(IntrusiveNode* self, u32 flags)
{
    UnlinkNodeDtor_140B35EF0(self);
    if (flags & 1)
        operator_delete_14117FCF0(self, 0x48);
    return self;
}
