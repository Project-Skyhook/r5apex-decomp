#include "game/server/entity_handle_cast.h"
#include "tier0/pointer_bits.h"

namespace
{
struct Point
{
    u32 x, y, z;
};
struct ParentAttachment
{
    byte pad[0xd8];
    u32 parent;
    byte gap[4];
    Point localPosition;
    Point worldPosition;
};
extern "C" const Point* TransformAttachment_140C1C060(Point*, void*, const Point*);
}

// @decomp va=0x140c968f0 size=142 symbol=GetAttachmentPosition_140C968F0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE const Point* GetAttachmentPosition_140C968F0(ParentAttachment* self, bool local)
{
    void* parent = ServerHandles::ResolveEntity<void>(PointerOps::ThroughSimd(self)->parent);
    ParentAttachment* receiver = PointerOps::ThroughCarry(PointerOps::ThroughSimd(self));
    if (local || !parent)
        return &self->localPosition;
    Point position;
    const Point* transformed = TransformAttachment_140C1C060(&position, parent, &self->localPosition);
    receiver->worldPosition.x = transformed->x;
    receiver->worldPosition.y = PointerOps::ThroughCarry(transformed)->y;
    receiver->worldPosition.z = transformed->z;
    return &receiver->worldPosition;
}
