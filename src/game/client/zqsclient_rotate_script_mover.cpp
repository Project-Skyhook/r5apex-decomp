// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Vec { float x,y,z; };
struct Mover
{
    struct Table
    {
        void* reserved[9];
        const Vec* (*GetAngles)(Mover*);
    }* table;
    byte pad0[0x164-8];
    Vec angles;
    byte pad1[0x1440-0x170];
    bool local;
    byte pad2[0x14f4-0x1441];
    int mode;
    bool directAngles;
    byte pad3[3];
    Vec startAngles, endAngles;
    float startTime,endTime,lead,tail;
    byte pad4[0x1534-0x1524];
    bool physicsMovement;
};
struct Globals { byte pad[0x10]; float time; };
extern "C"
{
    extern Globals* g_Globals_14171F448;
    bool ValidTimes_14088FDD0(float,float,float);
    void Warning_1408DDB70(const char*,...);
    void RefreshEntityMode_14088E9C0(Mover*);
}
static FORCEINLINE bool Finite(float value)
{
    volatile float check = value;
    return (reinterpret_cast<const volatile unsigned&>(check)&0x7f800000u) != 0x7f800000u;
}
}

// @decomp va=0x1408904c0 symbol=RotateScriptMover_1408904C0 status=matched name=RotateScriptMover subsys=client_entities
extern "C" void RotateScriptMover_1408904C0(Mover* self,const Vec* angles,float duration,float lead,float tail)
{
    if (self->physicsMovement)
    {
        Warning_1408DDB70("This function is not valid with physics-movement scriptmovers.\n");
        return;
    }
    if (!self->local)
    {
        Warning_1408DDB70("Client script can only call this on client-created script movers.\n");
        return;
    }
    if (!ValidTimes_14088FDD0(duration,lead,tail))
        return;
    const auto* values = reinterpret_cast<const float*>(angles);
    for (int axis=0;axis<3;++axis)
    {
        const float angle = values[axis];
        if (-360.0f > angle || angle > 360.0f)
        {
            const char* component = axis == 0 ? "pitch" : axis == 1 ? "yaw" : "roll";
            Warning_1408DDB70("Angle values must be between -360.0 and 360.0. (%s is %f)\n",component,static_cast<double>(angle));
            return;
        }
    }
    const float y = angles->y;
    const float z = angles->z;
    const float x = angles->x;
    if (!Finite(x) || !Finite(y) || !Finite(z))
    {
        Warning_1408DDB70("Invalid QAngle created from input! QAngle: < %f, %f, %f >. Input: < %f, %f, %f >\n",
                         static_cast<double>(x),static_cast<double>(y),static_cast<double>(z),
                         static_cast<double>(x),static_cast<double>(y),static_cast<double>(z));
        return;
    }
    const bool direct = self->directAngles;
    self->mode = 1;
    float initialZ;
    if (direct)
    {
        reinterpret_cast<u32&>(self->startAngles.x) = reinterpret_cast<const u32&>(self->angles.x);
        reinterpret_cast<u32&>(self->startAngles.y) = reinterpret_cast<const u32&>(self->angles.y);
        _ReadWriteBarrier();
        initialZ = self->angles.z;
    }
    else
    {
        const auto* current = self->table->GetAngles(self);
        reinterpret_cast<u32&>(self->startAngles.x) = reinterpret_cast<const u32&>(current->x);
        reinterpret_cast<u32&>(self->startAngles.y) = reinterpret_cast<const u32&>(current->y);
        initialZ = current->z;
    }
    static_cast<volatile Vec&>(self->startAngles).z = initialZ;
    Globals* globals = g_Globals_14171F448;
    self->endAngles.x = x;
    self->endAngles.y = y;
    self->endAngles.z = z;
    reinterpret_cast<u32&>(self->startTime) = reinterpret_cast<const u32&>(globals->time);
    self->endTime = duration + globals->time;
    self->lead = lead;
    self->tail = tail;
    RefreshEntityMode_14088E9C0(self);
}
