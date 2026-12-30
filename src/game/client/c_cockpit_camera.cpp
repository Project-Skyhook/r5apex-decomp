#include "mathlib/vector.h"
#include "game/shared/attachment_transform.h"

namespace
{
using namespace AttachmentTransform;
struct Model
{
    struct Methods
    {
        void* reserved[26];
        int (*FindAttachment)(Model*, const char*);
        bool (*GetAttachment)(Model*, int, Vector*, Vector*);
    }* methods;
};
struct Cockpit
{
    byte reserved[0x10];
    Model model;
    byte reserved2[0x1328];
    Matrix cameraOffset;
};
static_assert(offsetof(Cockpit, cameraOffset) == 0x1340, "camera offset");

extern "C" void AngleMatrix_14042CFC0(const Vector*, Matrix*);
}

// @decomp va=0x14096b950 symbol=TitanCockpit_UpdateCameraOffset_14096B950 status=cleaned name=TitanCockpit_UpdateCameraOffset subsys=hud_and_rui
extern "C" DECOMP_NOINLINE void TitanCockpit_UpdateCameraOffset_14096B950(Cockpit* cockpit)
{
    auto model = &cockpit->model;
    Vector origin, angles;
    int attachment = model->methods->FindAttachment(model, "CAMERA");
    if (!model->methods->GetAttachment(model, attachment, &origin, &angles))
        return;
    Matrix camera;
    AngleMatrix_14042CFC0(&angles, &camera);
    camera.m[0][3] = origin.x;
    camera.m[1][3] = origin.y;
    camera.m[2][3] = origin.z;

    attachment = model->methods->FindAttachment(model, "CAMERA_BASE");
    if (!model->methods->GetAttachment(model, attachment, &origin, &angles))
        return;
    Matrix base, inverse;
    AngleMatrix_14042CFC0(&angles, &base);
    base.m[0][3] = origin.x;
    base.m[1][3] = origin.y;
    base.m[2][3] = origin.z;
    Inverse_14042B730(base, inverse);

    cockpit->cameraOffset.Concat(inverse, camera);
}
