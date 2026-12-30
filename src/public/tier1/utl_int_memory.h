#pragma once

#include "tier0/platform.h"

// Storage operations shared by vectors of four-byte elements.
extern "C" void UtlMem4_Grow(void* storage, s64 amount);
extern "C" void EnsureCapacity_140317430(void* storage, s64 count);
