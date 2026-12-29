// Server world: replaces a script reference slot while releasing the prior entry.
// @decomp-flags /Os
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

// @decomp va=0x140e0cd20 symbol=SetScriptRef_140E0CD20 status=cleaned name=SetScriptRef subsys=server_and_world
extern "C" void SetScriptRef_140E0CD20(byte* self, Entry* ref)
{
    Entry*& slot = *reinterpret_cast<Entry**>(self + 0xb18);
    if (slot && slot->type & 0x8000000)
        Release_140B34440(RefTable(vm_14D4EA680), slot);
    slot = ref;
    if (ref && ref->type & 0x8000000)
    {
        void* a;
        void* b;
        byte* node = Lookup_140B34650(RefTable(vm_14D4EA680), ref, &a, &b, true);
        ++*reinterpret_cast<int*>(node + 0x10);
    }
}
