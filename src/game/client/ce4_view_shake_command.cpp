#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: ViewEffects_ShakeCommand.
// ---------------------------------------------------------------------------

namespace
{
struct Command
{
    byte reserved0[4];
    int argc;
    byte reserved1[0x408];
    const char* argv[64];
};

struct ShakeCommand
{
    int operation;
    float amplitude;
    float frequency;
    float duration;
    float x, y, z;
};

struct ViewEffects;
extern "C" ViewEffects g_ViewEffects_1422E3280;
extern "C" const char g_EmptyString_141324120[];
extern "C" double ParseFloat_1411B2F0C(const char*);
extern "C" void ViewEffects_ExecuteShakeCommand_140770390(ViewEffects*, const ShakeCommand*);
}

// @decomp va=0x14076f9f0 symbol=ViewEffects_ShakeCommand_14076F9F0 status=cleaned name=ViewEffects_ShakeCommand subsys=client_entities
extern "C" DECOMP_NOINLINE void ViewEffects_ShakeCommand_14076F9F0(const Command* command)
{
    const float x = float(ParseFloat_1411B2F0C(command->argc <= 1 ? g_EmptyString_141324120 : command->argv[1]));
    const char* yText = g_EmptyString_141324120;
    if (command->argc > 2)
        yText = command->argv[2];
    const float y = float(ParseFloat_1411B2F0C(yText));
    const char* zText = g_EmptyString_141324120;
    if (command->argc > 3)
        zText = command->argv[3];
    const float z = float(ParseFloat_1411B2F0C(zText));
    const char* frequencyText = g_EmptyString_141324120;
    if (command->argc > 4)
        frequencyText = command->argv[4];
    const float frequency = float(ParseFloat_1411B2F0C(frequencyText));
    const char* amplitudeText = g_EmptyString_141324120;
    if (command->argc > 5)
        amplitudeText = command->argv[5];
    const float amplitude = float(ParseFloat_1411B2F0C(amplitudeText));
    const char* durationText = g_EmptyString_141324120;
    if (command->argc > 6)
        durationText = command->argv[6];
    ShakeCommand shake;
    shake.amplitude = amplitude;
    shake.frequency = frequency;
    shake.operation = 0;
    shake.duration = float(ParseFloat_1411B2F0C(durationText));
    shake.x = x;
    shake.y = y;
    shake.z = z;
    ViewEffects_ExecuteShakeCommand_140770390(&g_ViewEffects_1422E3280, &shake);
}

