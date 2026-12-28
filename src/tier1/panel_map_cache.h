#pragma once
#include "tier0/platform.h"
#include <intrin.h>

// The executable uses the MSVC local-static protocol. The linker supplies the
// thread epoch's section-relative offset in the executable TLS template.
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int*); // 0x14117F8E4
extern "C" void _Init_thread_footer(int*); // 0x14117F884

namespace PanelMaps
{
extern "C" void* MessageMapManager_1404D4770();
extern "C" void* FindMessageMap_1404D4190(void*, const char*);
extern "C" void* KeyBindingMapManager_1404D4800();
extern "C" void* FindKeyBindingMap_1404D4540(void*, const char*);

using Manager = void* (*)();
using Lookup = void* (*)(void*, const char*);

template<Manager manager, Lookup lookup>
static FORCEINLINE void* Get(int& guard, void*& cache, const char* name)
{
    // Capture the TLS read in a separate register before comparing epochs.
    u32 epoch;
    _addcarry_u32(0, static_cast<volatile int&>(_Init_thread_epoch), 0, &epoch);
    if (guard > static_cast<int>(epoch)) [[unlikely]]
    {
        _Init_thread_header(&guard);
        if (guard == -1)
        {
            cache = lookup(manager(), name);
            _Init_thread_footer(&guard);
        }
    }
    return cache;
}

static FORCEINLINE void* Message(int& guard, void*& cache, const char* name)
{
    return Get<MessageMapManager_1404D4770, FindMessageMap_1404D4190>(guard, cache, name);
}

static FORCEINLINE void* KeyBinding(int& guard, void*& cache, const char* name)
{
    return Get<KeyBindingMapManager_1404D4800, FindKeyBindingMap_1404D4540>(guard, cache, name);
}
}
