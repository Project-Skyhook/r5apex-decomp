#include <intrin.h>
// @decomp-flags /d2SSAOptimizer-
// @decomp-remove-flags /fp:fast
// @decomp-flags /fp:precise
#include "tier0/platform.h"

namespace ServerKeyFields
{
struct Value { u32 type; };
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 pad[8];
    int hasError;
};
struct Argument
{
    u32 type;
    u32 component;
    union
    {
        char* string;
        float number;
        int integer;
    };

    float Float() const
    {
        return type == 0x05000004 ? number : static_cast<float>(integer);
    }
    const char* Text() const { return string + 0x40; }
};

struct VM
{
    u8 reserved[0x58];
    Argument* args;
    SharedState* shared;
};

extern "C" void HandleError_141055B50(void*, VM*);
struct Variant { Value* object; u32 count; u16 flags; u16 type; };
extern "C" void PushObject_141059A60(VM*, Variant*);
extern "C" void ReleaseObject_140B34440(void*, Value*);
extern "C" void FreeValue_14117FCF0(Value*, u64);

static FORCEINLINE int PushResult(VM* vm, const Variant* result)
{
    alignas(16) Variant arg = *result;
    PushObject_141059A60(vm, &arg);
    if (arg.type == 0x23)
    {
        Value* old = arg.object;
        if (old && (arg.flags & 2))
        {
            if (old->type & 0x08000000)
                ReleaseObject_140B34440(reinterpret_cast<u8*>(vm->shared) + 0x4050, old);
            _ReadWriteBarrier();
            if (arg.flags & 1)
                FreeValue_14117FCF0(old, 8);
        }
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 1;
    HandleError_141055B50(shared->errorHandler, vm);
    return -1;
}
}

using namespace ServerKeyFields;

extern "C" Variant* ReadWeaponKey_140C47E90(Variant*, const char*, const void*, const char*);

// @decomp va=0x140c82f50 symbol=ScriptWeaponKeyWithMods_140C82F50 size=210 status=cleaned name=ScriptWeaponKeyWithMods subsys=server_and_world
extern "C" DECOMP_NOINLINE int ScriptWeaponKeyWithMods_140C82F50(VM* vm)
{
    Variant result;
    Variant* value;
    {
        Argument modsPresent;
        Argument* args = vm->args;
        u64 address;
        _subborrow_u64(0, u64(args), 0, &address);
        args = reinterpret_cast<Argument*>(address);
        const char* key = args[3].Text();
        // The reader only checks whether a mod list was supplied.
        Argument* selectedInput = args[2].type == 0x01000001 ? nullptr : &modsPresent;
        const u64 selectedBits = _mm_cvtsi128_si64(_mm_cvtsi64_si128(reinterpret_cast<unsigned __int64>(selectedInput)));
        Argument* selected = reinterpret_cast<Argument*>(selectedBits);
        const char* weapon = reinterpret_cast<const char*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(args[1].string)))) + 0x40;
        value = ReadWeaponKey_140C47E90(&result, weapon, selected, key);
    }
    return PushResult(vm, value);
}
