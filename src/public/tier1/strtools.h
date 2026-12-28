#pragma once

#include "tier0/platform.h"

// Source Engine tier1 string utility declarations
extern "C" {
int Q_stricmp(const char* s1, const char* s2);
int Q_strnicmp(const char* s1, const char* s2, int n);
}
