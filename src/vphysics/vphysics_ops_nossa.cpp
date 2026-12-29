// @decomp-flags /d2SSAOptimizer-
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"

// --- Merged from vphysics_ops_nossa.cpp ---
namespace ag_u0 {
// Physics container cleanup destructor.

namespace AgNm1Physics
{
struct PhysChild_54d7e0
{
    void* pad0;
    PhysChild_54d7e0** items; // 0x08
};

struct PhysBaseObj_54d7e0
{
    struct Vtbl
    {
        void* pad0;
        void (*Destroy)(PhysBaseObj_54d7e0*, s32); // +0x08
    }* vtbl;
};

struct PhysContainer_54d7e0
{
    PhysBaseObj_54d7e0* obj; // 0x00
    u8 subA[0x10];           // 0x08
    u8 subB[0x08];           // 0x18
    void** rawItems;         // 0x20
    u8 pad28[0x08];          // 0x28
    s32 count;               // 0x30
    u32 pad34;
    void* extra;             // 0x38
    u8 pad40[0x08];          // 0x40
    PhysChild_54d7e0* child; // 0x48
};
} // namespace AgNm1Physics

extern "C" void Phys_CleanupItem(void* item);
extern "C" void Phys_CleanupSub(void* sub);
extern "C" void Phys_DestroyExtra(void* extra);
extern "C" void Phys_FreeSized(void* ptr, size_t size);

// @decomp va=0x14054d7e0 symbol=PhysContainer_Destroy status=cleaned name=sub_14054d7e0 subsys=physics
extern "C" DECOMP_NOINLINE void PhysContainer_Destroy(AgNm1Physics::PhysContainer_54d7e0* self)
{
    for (s32 i = 0; i < self->count; ++i)
        Phys_CleanupItem(self->child->items[i]);

    Phys_CleanupSub(self->subA);

    if (self->obj)
        self->obj->vtbl->Destroy(self->obj, 1);
    void* extra = self->extra;
    self->obj = nullptr;
    if (extra)
    {
        Phys_DestroyExtra(extra);
        Phys_FreeSized(extra, 0x18);
    }
    self->extra = nullptr;

    for (s32 i = 0; i < self->count; ++i)
    {
        u64 off = (u64)i * sizeof(void*);
        Phys_FreeSized(*(void**)(off + (u8*)self->rawItems), 0x10);
    }

    Phys_CleanupSub(self->subB);
    Phys_CleanupSub(self->subB);
    Phys_CleanupSub(self->subA);
}
} // namespace ag_u0

// --- Merged from vphysics_ops_nossa_2.cpp ---
namespace ag_u1 {
// Source Engine: Physics packed parser value accessor.

struct PackedParserToken_595e
{
    u16 kind;
    u16 type;
    u16 index;
    u16 pad06;
};

struct PackedParserObj_595e
{
    u64 pad00;
    u16* header;
    PackedParserToken_595e* tokens;
    u16* offsets;
    u8* base;
    s32 curIdx;
    s32 foundIdx;
};

struct PackedParserTypeEntry_595e
{
    void* val;
    u8** table;
    u64 pad10;
};

extern "C" PackedParserTypeEntry_595e g_PackedParserTypes_595e[];

// @decomp va=0x140595e50 symbol=CVPhysicsPackedParser_GetValue_595e50 status=cleaned name=CVPhysicsPackedParser::vfunc_1 subsys=physics
extern "C" DECOMP_NOINLINE void* CVPhysicsPackedParser_GetValue_595e50(PackedParserObj_595e* self)
{
    PackedParserToken_595e* tok = &self->tokens[self->foundIdx];
    u16 type = tok->type;
    if (type >= 7)
        return self->base + self->offsets[tok->index];
    if (tok->kind == 0)
        return g_PackedParserTypes_595e[type].table[static_cast<u64>(tok->index) * 4];
    return g_PackedParserTypes_595e[type].val;
}
} // namespace ag_u1
