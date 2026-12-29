// Side A particles: Squirrel GC Mark methods

#include "tier0/platform.h"

namespace SqMark_W13
{
struct SQCollectable;

struct SQChain
{
    u8 pad00[0x4288];
    SQCollectable* head;
};

struct SQCollectable
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Mark(SQCollectable** chain) = 0;

    u32 uiRef;            // +0x08
    u32 pad0c;
    u8 pad10[0x18];
    SQCollectable* next;  // +0x28
    SQCollectable* prev;  // +0x30
    SQChain* owner;       // +0x38
};

struct SQObject
{
    u32 type;
    u32 pad04;
    SQCollectable* ptr;
};
static_assert(sizeof(SQObject) == 16, "SQObject size");

extern "C" void MarkObject_140B333B0(SQObject* obj, SQCollectable** chain);

static FORCEINLINE void RemoveFromChain(SQCollectable** root, SQCollectable* self)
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

static FORCEINLINE void MoveToChain(SQCollectable* self, SQCollectable** chain)
{
    RemoveFromChain(&self->owner->head, self);
    self->next = *chain;
    if (*chain)
        (*chain)->prev = self;
    *chain = self;
}

struct SQUserData : SQCollectable
{
    SQCollectable* delegate; // +0x40
};

struct SQArray : SQCollectable
{
    u8 pad40[0x08];
    SQObject* values;        // +0x48
    s32 size;                // +0x50
};

struct SQTableNode
{
    SQObject val;            // +0x00
    SQObject key;            // +0x10
    SQTableNode* next;       // +0x20
};
static_assert(sizeof(SQTableNode) == 0x28, "SQTableNode size");

struct SQTable : SQCollectable
{
    SQCollectable* delegate; // +0x40
    SQTableNode* nodes;      // +0x48
    s32 numOfNodes;          // +0x50
};

} // namespace SqMark_W13

using namespace SqMark_W13;

// @decomp va=0x140b2e530 symbol=SQUserData_Mark_140B2E530 status=cleaned name=SQUserData::vfunc_2 subsys=particles
extern "C" DECOMP_NOINLINE void SQUserData_Mark_140B2E530(SQUserData* self, SQCollectable** chain)
{
    if ((self->uiRef & 0x80000000) == 0)
    {
        self->uiRef |= 0x80000000;
        if (self->delegate)
            self->delegate->Mark(chain);
        MoveToChain(self, chain);
    }
}

// @decomp va=0x140b2de80 symbol=SQArray_Mark_140B2DE80 status=cleaned name=SQArray::Mark subsys=particles
extern "C" DECOMP_NOINLINE void SQArray_Mark_140B2DE80(SQArray* self, SQCollectable** chain)
{
    if ((self->uiRef & 0x80000000) == 0)
    {
        self->uiRef |= 0x80000000;
        s32 n = self->size;
        for (s32 i = 0; i < n; ++i)
            MarkObject_140B333B0(&self->values[static_cast<u32>(i)], chain);
        MoveToChain(self, chain);
    }
}

// @decomp va=0x140b2df50 symbol=SQTable_Mark_140B2DF50 status=cleaned name=SQTable::Mark subsys=particles
extern "C" DECOMP_NOINLINE void SQTable_Mark_140B2DF50(SQTable* self, SQCollectable** chain)
{
    if ((self->uiRef & 0x80000000) == 0)
    {
        self->uiRef |= 0x80000000;
        if (self->delegate)
            self->delegate->Mark(chain);
        s32 n = self->numOfNodes;
        for (s32 i = 0; i < n; ++i)
        {
            MarkObject_140B333B0(&self->nodes[i].key, chain);
            MarkObject_140B333B0(&self->nodes[i].val, chain);
        }
        MoveToChain(self, chain);
    }
}
