#include <new>
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace PlayerAngles
{
struct Angles { float pitch, yaw, roll; };
struct Message { u8 header[9]; char text[0x10f]; };
extern "C" Message* StudioLog_CtorFormat(Message*, const char*, ...);
extern "C" void Miles_SetScriptError_141057610(void*, const char*);
extern "C" void* g_vm_14D4EA680;
struct Layer { char pad[0x12c]; int sequence; char gap[0x1c0 - 0x130]; };
struct Layers { Layer items[12]; s64 count; };
struct Controller { char pad[0x7b60]; int mode; };
struct Animation
{
    char pad[12];
    Angles angles;
    char gap[0x70 - 0x18];
    float current;
    char gap2[8];
    float previous;
    char gap3[0x1c0 - 0x80];
    Controller* controller;
};
struct Player
{
    char pad[0x230];
    unsigned flags;
    char gap[0x45c - 0x234];
    Angles angles;
    char gap2[0xce8 - 0x468];
    Layers* layers;
    char gap3[0x7238 - 0xcf0];
    Animation* state;
};
extern __declspec(noalias) void Teleport_140CFD140(Player*, void*, Angles*, void*, bool, bool, bool, bool);
extern "C" void ResetEntityHeight(Player*);
extern void Calculate_140D00790(Player*);
extern __declspec(noalias) void EyeAngles_140BE0A20(Player*, Angles*);
extern __declspec(noalias) void SetAngles_140D018F0(Player*, const Angles&);
extern void Update_140DBF710(Player*);
inline const Angles& GetAngles(Player* self)
{
    if (u8(self->flags >> 11) & 1)
        Calculate_140D00790(self);
    return self->angles;
}
}
using namespace PlayerAngles;

// @decomp va=0x140db86e0 symbol=SetPlayerAngles status=cleaned name=sub_140db86e0 subsys=server_and_world
extern "C" void SetPlayerAngles(Player* self, const Angles* input)
{
    {
        Message messages[3];
        Angles angles = { input->pitch, input->yaw, input->roll };
        if (!(angles.pitch >= -360.0f && angles.pitch <= 360.0f))
        {
            Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[2], "Pitch (%f) must be between -360.0 and 360.0.\n", angles.pitch)->text);
            return;
        }
        if (!(angles.yaw >= -360.0f && angles.yaw <= 360.0f))
        {
            Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[1], "Yaw (%f) must be between -360.0f and 360.0f.\n", angles.yaw)->text);
            return;
        }
        if (!(angles.roll >= -360.0f && angles.roll <= 360.0f))
        {
            Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[0], "Roll (%f) must be between -360.0f and 360.0f.\n", angles.roll)->text);
            return;
        }
        Teleport_140CFD140(self, nullptr, &angles, nullptr, true, false, true, false);
    }
    Layers* layers = self->layers;
    if (layers)
        for (int i = 0; i < layers->count; ++i)
            layers->items[i].sequence = -9999;
    ResetEntityHeight(self);
    Animation* state = self->state;
    if (!state->controller->mode)
    {
        {
            Angles absolute = GetAngles(self);
            state->angles.roll = 0.0f;
            state->angles.yaw = absolute.yaw;
            new (&state->angles.pitch) float(0.0f);
        }
        {
            Angles eye;
            EyeAngles_140BE0A20(self, &eye);
            state->current = eye.yaw;
            state->previous = eye.yaw;
        }
        Angles result = GetAngles(self);
        Angles eye;
        EyeAngles_140BE0A20(self, &eye);
        result.yaw = eye.yaw;
        SetAngles_140D018F0(self, result);
    }
    Update_140DBF710(self);
}

// @decomp va=0x140db8910 symbol=SetPlayerAbsoluteAngles status=cleaned name=sub_140db8910 subsys=server_and_world
extern "C" void SetPlayerAbsoluteAngles(Player* self, const Angles* input)
{
    Message messages[3];
    Angles angles = { input->pitch, input->yaw, input->roll };
    if (!(angles.pitch >= -360.0f && angles.pitch <= 360.0f))
    {
        Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[2], "Pitch (%f) must be between -360.0 and 360.0.\n", angles.pitch)->text);
        return;
    }
    if (!(angles.yaw >= -360.0f && angles.yaw <= 360.0f))
    {
        Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[1], "Yaw (%f) must be between -360.0f and 360.0f.\n", angles.yaw)->text);
        return;
    }
    if (!(angles.roll >= -360.0f && angles.roll <= 360.0f))
    {
        Miles_SetScriptError_141057610(g_vm_14D4EA680, StudioLog_CtorFormat(&messages[0], "Roll (%f) must be between -360.0f and 360.0f.\n", angles.roll)->text);
        return;
    }
    Teleport_140CFD140(self, nullptr, &angles, nullptr, true, false, false, false);
    Layers* layers = self->layers;
    if (layers)
        for (int i = 0; i < layers->count; ++i)
            layers->items[i].sequence = -9999;
    ResetEntityHeight(self);
    Animation* state = self->state;
    if (!state->controller->mode)
    {
        {
            Angles absolute = GetAngles(self);
            state->angles.roll = 0.0f;
            state->angles.yaw = absolute.yaw;
            new (&state->angles.pitch) float(0.0f);
        }
        {
            Angles eye;
            EyeAngles_140BE0A20(self, &eye);
            state->current = eye.yaw;
            state->previous = eye.yaw;
        }
        Angles result = GetAngles(self);
        Angles eye;
        EyeAngles_140BE0A20(self, &eye);
        result.yaw = eye.yaw;
        SetAngles_140D018F0(self, result);
    }
    Update_140DBF710(self);
    SetAngles_140D018F0(self, angles);
}
