// Source Engine: Script binding resetting networked server weapon state.
#include "tier0/platform.h"
#include <intrin.h>

namespace ScriptWeaponReset
{
struct Globals
{
    u8 pad[0x10];
    float time;
    u8 pad2[0x14];
    float curtime;
    u8 pad3[0x78 - 0x2c];
    short* flags;
};
extern Globals* g_Globals_14D4EC368;
static FORCEINLINE void NetworkStateChanged(u8* self)
{
    short index = *reinterpret_cast<short*>(self + 0x58);
    if (index != -1)
        _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
}
template<class T>
static FORCEINLINE T& Field(u8* self, size_t offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
template<class T>
static FORCEINLINE void Set(u8* self, size_t offset, const T& value)
{
    T& field = Field<T>(self, offset);
    if (field != value)
    {
        NetworkStateChanged(self);
        field = value;
    }
}
}
using namespace ScriptWeaponReset;

#include "vscript/script_numeric.h"
using namespace ScriptNumeric;
extern "C" void Reset_140C2F740(u8*);

// @decomp va=0x140fe3d10 symbol=Script_WeaponReset_140FE3D10 status=cleaned name=Script_WeaponReset subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE int Script_WeaponReset_140FE3D10(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* __restrict field = static_cast<u8*>(receiver) + 0x4c4;
    int& value = *reinterpret_cast<int*>(field);
    if (value != 0)
    {
        short index = *reinterpret_cast<short*>(field - 0x46c);
        if (index != -1)
            _InterlockedOr16(g_Globals_14D4EC368->flags + index + 32, 0x200);
        value = 0;
    }
    Reset_140C2F740(static_cast<u8*>(receiver) + 0xb60);

    int count = 0;
    if (vm->shared->hasError)
    {
        SQ_HandleError_141055B50(vm->shared->errorHandler, vm);
        count = -1;
    }
    return count;
}
