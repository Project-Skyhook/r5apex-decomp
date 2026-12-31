#pragma once
#include "tier0/platform.h"

// Requires valid, terminated UTF-16 and at least one byte of output space.
// Returns the capacity on truncation or an exact fit including the terminator.
// Otherwise returns the number of UTF-8 bytes before the terminator.
extern "C" size_t UTF16ToUTF8_14053CB70(char* dst, const wchar_t* src, size_t dstSize);
