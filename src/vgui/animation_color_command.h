#pragma once

#include "mathlib/vector.h"

extern "C" void AnimController_StartColorCommand(
    void* controller, void* panel, const char* command, Color32 color,
    float delay, float duration, int mode, float parameter);
