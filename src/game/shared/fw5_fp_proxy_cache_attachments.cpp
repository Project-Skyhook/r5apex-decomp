// @decomp-ltcg
// C_PredictedFirstPersonProxy post-model-change hook: caches key attachments and traversal pose parameters.
#include "tier0/platform.h"

namespace
{
struct IClientRenderable
{
    struct VTable
    {
        void* pad0[0x58 / 8];
        void* (*GetModel)(IClientRenderable*);
        void* pad1[(0xD0 - 0x60) / 8];
        int (*LookupAttachment)(IClientRenderable*, const char* pAttachmentName);
    }* vtable;
};

struct C_PredictedFirstPersonProxy
{
    u8 pad_00[0x10];
    IClientRenderable m_renderable; // +0x10
    u8 pad_18[0x10C8];
    void* m_pStudioHdr;             // +0x10E0
    u8 pad_10E8[0x258];
    int m_iAttachRef;               // +0x1340
    int m_iAttachCamera;            // +0x1344
    int m_iAttachCameraBase;        // +0x1348
    int m_iAttachGrappleRope;       // +0x134C
    int m_iPoseTraversalPitch;      // +0x1350
    int m_iPoseTraversalYaw;        // +0x1354
};
} // namespace

extern "C" void sub_1405FC7D0(C_PredictedFirstPersonProxy* self);
extern "C" void sub_1407CA870(C_PredictedFirstPersonProxy* self);
extern "C" int sub_1405FA2B0_Real(void* pStudioHdr, const char* name);

static DECOMP_NOINLINE int sub_1405FA2B0(C_PredictedFirstPersonProxy*, void* pStudioHdr, const char* name)
{
    return sub_1405FA2B0_Real(pStudioHdr, name);
}

static FORCEINLINE void* EnsureStudioHdr(C_PredictedFirstPersonProxy* self)
{
    if (!self->m_pStudioHdr && self->m_renderable.vtable->GetModel(&self->m_renderable))
        sub_1407CA870(self);
    return self->m_pStudioHdr;
}

// @decomp va=0x1409c9560 symbol=Func_1409C9560 status=cleaned name=C_PredictedFirstPersonProxy::vfunc_75 subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void Func_1409C9560(C_PredictedFirstPersonProxy* self)
{
    sub_1405FC7D0(self);

    if (EnsureStudioHdr(self))
    {
        self->m_iAttachRef = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "ref");
        self->m_iAttachCamera = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "camera");
        self->m_iAttachCameraBase = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "camera_base");
        int rope = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "grapple_rope");
        self->m_iAttachGrappleRope = rope;
        if (rope <= 0)
        {
            self->m_iAttachGrappleRope = self->m_renderable.vtable->LookupAttachment(&self->m_renderable, "l_hand");
        }

        void* hdr1 = EnsureStudioHdr(self);
        self->m_iPoseTraversalPitch = sub_1405FA2B0(self, hdr1, "traversalPitch");
        void* hdr2 = EnsureStudioHdr(self);
        self->m_iPoseTraversalYaw = sub_1405FA2B0(self, hdr2, "traversalYaw");
    }
    else
    {
        self->m_iPoseTraversalPitch = -1;
        self->m_iPoseTraversalYaw = -1;
        self->m_iAttachRef = 0;
        self->m_iAttachCamera = 0;
        self->m_iAttachCameraBase = 0;
        self->m_iAttachGrappleRope = 0;
    }
}
