// @decomp-flags /d2SSAOptimizer-
// Source Engine: Physics packed parser value accessor.
#include "tier0/platform.h"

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
