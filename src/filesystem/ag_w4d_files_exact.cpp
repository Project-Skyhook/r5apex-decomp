// Source Engine filesystem: exact material subrect accessors.
#include "tier0/platform.h"

namespace
{
struct SubRectParam
{
    u16 id;
    u16 offset;
    u8  type;
    u8  flags;
};
static_assert(sizeof(SubRectParam) == 6, "SubRectParam size");

struct MatVtbl107
{
    void* pad[0x358 / 8];
    s32(__fastcall* GetIntParam)(void* self, s16 idx);
};

struct MatBaseObj
{
    MatVtbl107* vtable;
};

struct MatSubRect
{
    u8            pad_00[0x08];
    MatBaseObj*   base;
    u8            pad_10[0x30];
    SubRectParam* params;
    u8*           data;
};
} // namespace

// @decomp va=0x1403b67c0 symbol=CMaterialSubRect_vfunc_107 status=cleaned name=CMaterialSubRect::vfunc_107 subsys=files_and_rpak
extern "C" DECOMP_NOINLINE s32 CMaterialSubRect_vfunc_107(MatSubRect* self, s16 idx)
{
    if (idx < 1000)
        return self->base->vtable->GetIntParam(self->base, idx);
    SubRectParam* p = self->params + (idx - 1000);
    u8* ptr = p->offset + self->data;
    return (p->type == 0) ? *reinterpret_cast<s32*>(ptr) : static_cast<s32>(*reinterpret_cast<float*>(ptr));
}
