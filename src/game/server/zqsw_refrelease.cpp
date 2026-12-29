// Server world: releases a single script reference entry in the VM.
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
}
using namespace ScriptRefs;

// @decomp va=0x140ccf4c0 symbol=ReleaseScriptRef_140CCF4C0 status=cleaned name=ReleaseScriptRef subsys=server_and_world
extern "C" void ReleaseScriptRef_140CCF4C0(byte* self)
{
    int& type = *reinterpret_cast<int*>(self);
    if (type == 1)
    {
        Entry& ref = *reinterpret_cast<Entry*>(self + 0x28);
        if (ref.type & 0x8000000)
            Release_140B34440(RefTable(vm_14D4EA680), &ref);
        type = -1;
        ref.payload = nullptr;
        ref.type = 0x1000001;
    }
}
