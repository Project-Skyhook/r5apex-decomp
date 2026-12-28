#pragma once
#include "tier0/platform.h"

namespace PanelMaps
{
extern "C" void* MessageMapManager_1404D4770();
extern "C" void* FindMessageMap_1404D4190(void*, const char*);
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" void* FindKeyBindingMap_1404D4540(void*, const char*);

static FORCEINLINE void* Message(const char* name)
{
    return FindMessageMap_1404D4190(MessageMapManager_1404D4770(), name);
}

static FORCEINLINE void* KeyBinding(const char* name)
{
    return FindKeyBindingMap_1404D4540(KeyBindingMapManager_1404D4800(), name);
}
}
