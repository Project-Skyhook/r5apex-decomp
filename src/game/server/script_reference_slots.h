#pragma once

#include "tier0/platform.h"

namespace ScriptRefs
{
struct Entry { int type; int padding; void* payload; };
struct VM { byte pad[8]; byte* impl; };
extern "C" VM* vm_14D4EA680;
extern "C" void Release_140B34440(byte*, Entry*);
extern "C" byte* Lookup_140B34650(byte*, Entry*, void**, void**, bool);
extern "C" void Free_14117FCF0(void*, size_t);
struct Slot { byte pad[0x18]; Entry* ref; };

static FORCEINLINE byte* RefTable(VM* vm)
{
    return *reinterpret_cast<byte**>(vm->impl + 0x60) + 0x4050;
}

static FORCEINLINE void ClearSlots(Slot* slots, int count)
{
    VM* vm = vm_14D4EA680;
    if (!vm)
        return;
    for (int i = 0; i < count; ++i)
    {
        Entry* ref = slots[i].ref;
        if (ref)
        {
            if (ref->type & 0x8000000)
                Release_140B34440(RefTable(vm), ref);
            Free_14117FCF0(ref, sizeof(Entry));
        }
        slots[i].ref = nullptr;
    }
}
}
