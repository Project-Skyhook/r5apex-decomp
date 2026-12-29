// Engine core: view data setter, vector validity check, and motion state reset.
#include "tier0/platform.h"

struct Vec3
{
    float x, y, z;

    void operator=(const Vec3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
    }
};

struct ViewData
{
    byte pad[8];
    Vec3 origin, forward, right, up;
    float nearPlane, farPlane;
    byte pad2[0x114];
    int index;
};

// @decomp va=0x140457a60 symbol=SetViewData_140457A60 status=cleaned name=SetViewData subsys=engine_core
extern "C" NOINLINE void SetViewData_140457A60(ViewData *view, int index,
    const Vec3 &origin, const Vec3 &forward, const Vec3 &right, const Vec3 &up,
    float nearPlane, float farPlane)
{
    view->origin = origin;
    view->forward = forward;
    view->right = right;
    view->up = up;
    view->nearPlane = nearPlane;
    view->farPlane = farPlane;
    view->index = index;
}

static FORCEINLINE bool IsFiniteComponent(float value)
{
    return (*reinterpret_cast<u32 *>(&value) & 0x7f800000) != 0x7f800000;
}

// @decomp va=0x1401f9060 symbol=VectorIsValid_1401F9060 status=cleaned name=VectorIsValid subsys=engine_core
extern "C" NOINLINE bool VectorIsValid_1401F9060(const Vec3 &v)
{
    return IsFiniteComponent(v.x) && IsFiniteComponent(v.y) && IsFiniteComponent(v.z);
}

struct Vec4
{
    float x, y, z, w;
};

struct MotionState
{
    byte pad[0x38];
    Vec3 position;
    Vec4 rotation;
    byte pad1[0x1c];
    int flags;
    byte pad2[0x18];
    int counter;
    byte pad3[4];
    Vec3 velocity;
    byte pad4[0xac];
    Vec3 savedPosition;
    Vec4 savedRotation;
    float deltas[7];
    byte pad5[0x1c];
    Vec3 savedVelocity;
    float time;
};

// @decomp va=0x1401ceb90 symbol=ResetMotionState_1401CEB90 status=cleaned name=ResetMotionState subsys=engine_core
extern "C" NOINLINE void ResetMotionState_1401CEB90(MotionState *state, float time)
{
    state->deltas[0] = 0;
    state->deltas[1] = 0;
    state->deltas[2] = 0;
    state->deltas[3] = 0;
    state->deltas[4] = 0;
    state->deltas[5] = 0;
    state->deltas[6] = 0;
    state->savedPosition = state->position;
    state->savedRotation = state->rotation;
    state->flags = 0;
    state->time = time;
    state->counter = 0;
    state->savedVelocity = state->velocity;
}
