// Retrieves an entity attachment world-space transform matrix.
#include "tier0/platform.h"

namespace Shared5EECD0Impl
{
struct Matrix3x4
{
    float m[3][4];
};

struct IClientModelVtbl
{
    u8 m_pad00[0x800];
    bool (*SetupBones)(void* self);
};

struct IClientModel
{
    IClientModelVtbl* vtbl;
};

struct AttachmentData
{
    Matrix3x4 m_Matrix; // +0x00 (0x30 bytes)
    u8 m_pad30[0x20];   // total 0x50 bytes
};

struct C_BaseEntity
{
    u8 m_pad00[0x1088];
    AttachmentData* m_pAttachments; // +0x1088
    u8 m_pad1090[0x10];
    s32 m_nAttachmentCount;         // +0x10A0
};

} // namespace Shared5EECD0Impl

using namespace Shared5EECD0Impl;

// @decomp va=0x1405eecd0 symbol=Entity_GetAttachmentMatrix_1405EECD0 status=cleaned name=shared_vfunc_5eecd0 subsys=client_entities
extern "C" DECOMP_NOINLINE bool Entity_GetAttachmentMatrix_1405EECD0(
    C_BaseEntity* self, s32 attachment, Matrix3x4* outMatrix)
{
    if (attachment < 1 || attachment > self->m_nAttachmentCount)
        return false;

    IClientModel* mdl = reinterpret_cast<IClientModel*>(reinterpret_cast<u8*>(self) - 0x10);
    if (!mdl->vtbl->SetupBones(mdl))
        return false;

    *outMatrix = self->m_pAttachments[attachment - 1].m_Matrix;
    return true;
}
