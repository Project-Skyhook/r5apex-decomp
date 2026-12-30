#include "game/shared/attachment_transform.h"

using namespace AttachmentTransform;

namespace
{
struct Entity
{
    struct Table
    {
        void* pad[0x920 / 8];
        bool (*Attachment)(Entity*, int, Matrix&);
    } *vt;
    u8 reserved[0x230 - 8];
    u32 flags;
    u8 pad[0x400 - 0x234];
    Matrix transform;
};
extern "C" void UpdateOrigin_140D00790(Entity*);
}

// @decomp va=0x140cc8510 size=336 symbol=GetLocalAttachment_140CC8510 status=cleaned subsys=server_and_world
extern "C" bool GetLocalAttachment_140CC8510(Entity* self, int index, Matrix* result)
{
    Matrix attachment;
    bool valid = self->vt->Attachment(self, index, attachment);
    if (u8(self->flags >> 11) & 1)
        UpdateOrigin_140D00790(self);
    Matrix inverse;
    Inverse_14042B730(self->transform, inverse);
    result->Concat(inverse, attachment);
    return valid;
}
