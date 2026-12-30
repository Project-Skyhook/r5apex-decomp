#include "game/shared/attachment_transform.h"

using namespace AttachmentTransform;

namespace
{
struct Renderable
{
    struct Table
    {
        void* pad[28];
        bool (*Attachment)(Renderable*, int, Matrix&);
    } *vt;
};

struct Entity
{
    byte pad[16];
    Renderable render;
    byte pad2[0x870-24];
    Matrix transform;
};
extern "C" void UpdateOrigin_14061F810(Entity*);
}

// @decomp va=0x1405eefa0 symbol=GetLocalAttachment_1405EEFA0 status=cleaned name=GetLocalAttachment subsys=client_entities
extern "C" bool GetLocalAttachment_1405EEFA0(Entity* self, int index, Matrix* result)
{
    Matrix attachment;
    if (!self->render.vt->Attachment(&self->render, index, attachment))
        return false;
    UpdateOrigin_14061F810(self);
    Matrix inverse;
    Inverse_14042B730(self->transform, inverse);
    result->Concat(inverse, attachment);
    return true;
}
