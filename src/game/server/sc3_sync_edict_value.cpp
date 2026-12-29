// Server script binding: syncs replicated entity int from edict query.
#include "tier0/platform.h"
#include <intrin.h>

namespace Sc3SyncEdict
{
struct SharedState
{
    u8 reserved[0x4428];
    void* errorHandler;
    u8 gap[8];
    int hasError;
};

struct VM
{
    u8 reserved[0x60];
    SharedState* shared;
};

struct EntityList
{
    u8 reserved[0x78];
    short* flags;
};

extern "C" EntityList* g_entityList_14D4EC368;
extern "C" bool GetEntity_1410586E0(VM* vm, u8** entity);
extern "C" int QueryValue_140C61570(int edictMinus1);
extern "C" bool PopPendingError_141055B50(void* handler, VM* vm);

static FORCEINLINE bool NetworkStateChanged(u8* entity)
{
    int index = *reinterpret_cast<u16*>(entity + 0x58);
    if ((short)index != -1)
    {
        _InterlockedOr16(g_entityList_14D4EC368->flags + (short)index + 32, 0x200);
        return true;
    }
    return false;
}
}
using namespace Sc3SyncEdict;

// @decomp va=0x140e6ec10 symbol=SQ_SyncEdictValue_140E6EC10 status=cleaned name=sub_140e6ec10 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_SyncEdictValue_140E6EC10(VM* vm)
{
    u8* receiver;
    if (!GetEntity_1410586E0(vm, &receiver))
        return -1;
    u8* entity = receiver;
    int val = QueryValue_140C61570(*reinterpret_cast<short*>(entity + 0x58) - 1);
    int* field = reinterpret_cast<int*>(entity + 0x6350);
    if (*field != val)
    {
        NetworkStateChanged(reinterpret_cast<u8*>(field) - 0x6350);
        *field = val;
    }
    SharedState* shared = vm->shared;
    if (!shared->hasError)
        return 0;
    PopPendingError_141055B50(shared->errorHandler, vm);
    return -1;
}
