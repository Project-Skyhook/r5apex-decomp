// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine game/shared: UpdateShapeCollectionSupport implementation.
#include "tier0/platform.h"

namespace
{
struct SweepShape
{
    u8 pad_00[0x10];
    s32 type;
    u8 pad_14[0x2e4c];
    u8 support[0x30];
    f32 dimension[7];
};

struct ShapeCollection
{
    u8 pad_00[0xd0];
    SweepShape** shapes;
    u32 count;
};
}

extern "C" void UpdateShapeSupport_140A9C2F0(SweepShape*, f32, void*);

// @decomp va=0x140a870e0 symbol=UpdateShapeCollectionSupport_140A870E0 status=cleaned name=UpdateShapeCollectionSupport subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void UpdateShapeCollectionSupport_140A870E0(ShapeCollection** collection)
{
    ShapeCollection* shapes = *collection;
    for (u32 i = 0; i < shapes->count; ++i)
    {
        SweepShape* shape = shapes->shapes[i];
        f32 extent = -1.0f;
        switch (shape->type)
        {
        case 1:
        {
            const f32 y = shape->dimension[1];
            const f32 x = shape->dimension[0];
            const f32 z = shape->dimension[2];
            const f32 width = x < y ? x : y;
            extent = (width < z ? width : z) * 0.5f;
            break;
        }
        case 2:
            extent = shape->dimension[0];
            break;
        case 4:
            extent = shape->dimension[6];
            break;
        }
        UpdateShapeSupport_140A9C2F0(shape, extent, shape->support);
    }
}

