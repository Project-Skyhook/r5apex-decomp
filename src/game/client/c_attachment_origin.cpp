#include "mathlib/vmatrix.h"

// @decomp va=0x1405eed60 symbol=GetAttachmentOrigin_1405EED60 status=cleaned name=GetAttachmentOrigin subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetAttachmentOrigin_1405EED60(u8* self, int index, Vector* out)
{
    using Attachment = bool (*)(u8*, int, matrix3x4_t*);
    matrix3x4_t matrix;
    u8* renderable = self + 0x10;
    if (!(*reinterpret_cast<Attachment**>(renderable))[0xe0 / 8](renderable, index, &matrix))
    {
        using Origin = const Vector* (*)(u8*);
        const Vector* origin = (*reinterpret_cast<Origin**>(self))[8](self);
        out->x = origin->x;
        out->y = origin->y;
        out->z = origin->z;
        return false;
    }
    out->x = matrix.m_flMatVal[0][3];
    out->y = matrix.m_flMatVal[1][3];
    out->z = matrix.m_flMatVal[2][3];
    return true;
}

namespace
{
struct Attachment
{
    u8 pad00[0x3c];
    Vector velocity;
    u8 pad48[8];
};
struct Animating
{
    void* methods;
    u8 pad08[0x1090];
    Attachment* attachments;
    u8 pad10A0[0x10];
    int count;
};
}

// @decomp va=0x1405eede0 symbol=GetAttachmentVelocity_1405EEDE0 status=cleaned name=GetAttachmentVelocity subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetAttachmentVelocity_1405EEDE0(Animating* self, int index, Vector* out, Quaternion* angular)
{
    using Prepare = bool (*)(Animating*);
    if (index < 1 || index > self->count || !(*reinterpret_cast<Prepare**>(self))[0x800 / 8](self))
        return false;
    const Vector& velocity = self->attachments[index - 1].velocity;
    out->x = velocity.x;
    out->y = velocity.y;
    out->z = velocity.z;
    angular->x = 0;
    angular->y = 0;
    angular->z = 0;
    angular->w = 0;
    return true;
}

namespace
{
struct ModelInfo
{
    struct Methods
    {
        void* reserved[0x118 / 8];
        bool (*Check)(ModelInfo*, void*, int, int, void*);
    }* methods;
};
extern "C" ModelInfo* g_ModelInfo_14D413E20;
}

// @decomp va=0x1405ec120 symbol=CheckRenderableModel_1405EC120 status=cleaned name=CheckRenderableModel subsys=client_entities
extern "C" DECOMP_NOINLINE int CheckRenderableModel_1405EC120(u8* self)
{
    int result = 0;
    using Query = void* (*)(u8*);
    using GetInt = int (*)(u8*);
    auto* methods = g_ModelInfo_14D413E20->methods;
    int value = *reinterpret_cast<int*>(self + 0xe38);
    void* owner = (*reinterpret_cast<Query**>(self - 0x10))[4](self - 0x10);
    int flags = (*reinterpret_cast<GetInt**>(self))[0x68 / 8](self);
    void* model = (*reinterpret_cast<Query**>(self))[0x58 / 8](self);
    if (methods->Check(g_ModelInfo_14D413E20, model, value, flags, owner))
        result = 1;
    return result;
}

namespace
{
struct CachedAnimating
{
    void* methods;
    u8 pad08[0x10b0];
    Attachment* attachments;
    u8 pad10C0[0x10];
    int count;
    u8 pad10D4[4];
    bool ready;
};
extern "C" void* CBaseAnimating_GetModelPtr(CachedAnimating*);
extern "C" void UpdateAttachments_1405EEA00(CachedAnimating*, void*);
}

// @decomp va=0x1405eee70 symbol=GetCachedAttachmentVelocity_1405EEE70 status=cleaned name=GetCachedAttachmentVelocity subsys=client_entities
extern "C" DECOMP_NOINLINE bool GetCachedAttachmentVelocity_1405EEE70(CachedAnimating* self, int index, Vector* out, Quaternion* angular)
{
    using Prepare = bool (*)(CachedAnimating*);
    if (index < 0 || index >= self->count || !(*reinterpret_cast<Prepare**>(self))[0x800 / 8](self))
        return false;
    if (!self->ready)
        UpdateAttachments_1405EEA00(self, CBaseAnimating_GetModelPtr(self));
    const Vector& velocity = self->attachments[index].velocity;
    out->x = velocity.x;
    out->y = velocity.y;
    out->z = velocity.z;
    angular->x = 0;
    angular->y = 0;
    angular->z = 0;
    angular->w = 0;
    return true;
}
