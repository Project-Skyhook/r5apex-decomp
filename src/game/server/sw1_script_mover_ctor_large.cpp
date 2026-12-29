// Server construct script mover.
// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptMoverCtor
{
struct Globals
{
    u8 pad[0x78];
    struct Flags { u8 pad[0x40]; short bits[1]; }* flags;
};
extern "C" Globals* g_globals_14D4EC368;
struct Vector { float x, y, z; void Init() { x = y = z = 0; } };
struct Angles { float x, y, z; void Init() { x = 0; y = 0; z = 0; } };
struct CScriptMover
{
    void* methods;
    u8 pad[0x50];
    short index;
    u8 gap[0x1d6];
    u32 flags;
    u8 gap2[0x21c];
    Vector absoluteOrigin;
    u8 gap3[0xd94];
    void* moverMethods;
    u8 gap4[0x1b8];
    void* doorMethods;
    u8 gap5[8];
    int mode;
    volatile int target;
    Vector origin;
    u8 gap6[4];
    Vector offset;
    float duration, easeIn, easeOut, startTime, speed;
    bool other, enabled, running, reserved, active, initialized;
    u8 gap7[0xa];
    void* callback;
    u8 gap8[0xc];
    Angles start, end;
    u8 gap9[0x70];
    int state;
    bool visible;
    u8 gap10[7];
    void* controllerMethods;
    volatile int count;
    u8 gap11[0xc];
    volatile int parent, parentIndex;
    u8 gap12[0xc];
    int moveMode;
    bool moveLocal;
    Vector moveFrom, moveTo;
    float moveStartTime, moveEndTime, moveEaseIn, moveEaseOut;
    Vector trainFrom, trainTo;
    float trainStartTime, trainStopTime, trainStartDistance;
    int trainCurrentNode, trainStopNode;
    float trainInitialSpeed, trainGoalSpeed, trainAcceleration;
    int trainLastNode;
    float trainLastDistance, trainLastSpeed;
    int trainFollowMover;
    float trainFollowDistance;
    int trainBreadcrumb[8];
    int trainBreadcrumbBegin, trainBreadcrumbCount;
    float rollStrength, rollLookAhead, rollMax;
    int rotateMode;
    bool rotateLocal;
    Angles rotateFrom, rotateTo;
    float rotateStartTime, rotateEndTime, rotateEaseIn, rotateEaseOut;
    Vector rotateAxis;
    float rotateSpeed;
    bool useRotation;
    int rotateTarget;

    template<class T>
    FORCEINLINE void Set(T& field, T value)
    {
        if (field != value)
        {
            if (index != -1)
                _InterlockedOr16(&g_globals_14D4EC368->flags->bits[index], 0x200);
            field = value;
        }
    }
};
static_assert(offsetof(CScriptMover, rotateTarget) == 0x15d0, "rotation layout");
extern "C" void ConstructBase_140DFB330(CScriptMover*);
extern "C" void CalcAbsolutePosition_140D00790(CScriptMover*);
extern "C" void* g_methods_1414EB690[];
extern "C" void* g_moverMethods_1414F5968[];
extern "C" void* g_doorMethods_1414EB478[];
extern "C" void* g_controllerMethods_1414DA970[];
}
using namespace ScriptMoverCtor;

// @decomp va=0x140c21900 symbol=ConstructScriptMover_140C21900 status=cleaned name=ConstructScriptMover subsys=server_and_world
extern "C" DECOMP_NOINLINE CScriptMover* ConstructScriptMover_140C21900(CScriptMover* self)
{
    ConstructBase_140DFB330(self);
    self->methods = g_methods_1414EB690;
    self->moverMethods = g_moverMethods_1414F5968;
    self->doorMethods = g_doorMethods_1414EB478;
    self->target = -1;
    self->count = 0;
    self->parent = -1;
    self->parentIndex = 0;
    self->moveFrom.Init();
    self->moveTo.Init();
    self->moveStartTime = 0;
    self->moveEndTime = 0;
    self->moveEaseIn = 0;
    self->moveEaseOut = 0;
    self->trainFrom.Init();
    self->trainTo.Init();
    self->trainStartTime = 0;
    self->trainStopTime = 0;
    self->trainStartDistance = 0;
    self->controllerMethods = g_controllerMethods_1414DA970;
    self->trainCurrentNode = -1;
    self->trainStopNode = -1;
    self->trainInitialSpeed = 0;
    self->trainGoalSpeed = 0;
    self->trainAcceleration = 0;
    self->trainLastNode = -1;
    self->trainLastDistance = 0;
    self->trainLastSpeed = 0;
    self->trainFollowMover = -1;
    self->trainFollowDistance = 0;
    self->trainBreadcrumb[0] = -1;
    self->trainBreadcrumb[1] = -1;
    self->trainBreadcrumb[2] = -1;
    self->trainBreadcrumb[3] = -1;
    self->trainBreadcrumb[4] = -1;
    self->trainBreadcrumb[5] = -1;
    self->trainBreadcrumb[6] = -1;
    self->trainBreadcrumb[7] = -1;
    self->rollStrength = 0;
    self->rollLookAhead = 0;
    self->rollMax = 0;
    self->rotateFrom.Init();
    self->rotateTo.Init();
    self->rotateStartTime = 0;
    self->rotateEndTime = 0;
    self->rotateEaseIn = 0;
    self->rotateEaseOut = 0;
    self->rotateAxis.Init();
    self->rotateSpeed = 0;
    self->rotateTarget = -1;
    _ReadWriteBarrier();
    bool dirty = (self->flags & 0x800) != 0;
    self->useRotation = true;

    if (dirty)
        CalcAbsolutePosition_140D00790(self);
    self->origin.x = self->absoluteOrigin.x;
    self->origin.y = self->absoluteOrigin.y;
    self->origin.z = self->absoluteOrigin.z;
    self->mode = 3;
    self->Set(self->moveMode, 0);
    self->Set(self->moveLocal, false);
    self->Set(self->rotateMode, 0);
    self->Set(self->rotateLocal, false);
    self->enabled = false;
    self->running = false;
    self->active = false;
    self->initialized = true;
    self->offset.x = 0;
    self->offset.y = 0;
    self->offset.z = 0;
    self->startTime = 0;
    self->speed = 350;
    self->duration = 3;
    self->easeIn = 2;
    self->easeOut = 2;
    self->callback = nullptr;
    self->start.Init();
    self->end.Init();
    self->state = 0;
    self->visible = true;
    self->Set(self->rollMax, 90.0f);
    return self;
}
