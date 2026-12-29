// Server scalar deleting destructors for game and collision systems.
#include "tier0/platform.h"
#include <intrin.h>

extern void SizedDelete(void*, size_t); // 0x14117fcf0

namespace
{
// Keep the vtable address, deletion flags and return pointer in separate
// registers as the destructor starts. MSVC folds the zero add into a move.
static FORCEINLINE u64 Capture(u64 value)
{
    u64 result;
    _addcarry_u64(0, value, 0, &result);
    return result;
}

static FORCEINLINE void* DestroyInstance(void* self, u32 flags, const char* vtable,
                                         void (*destroy)(void*), size_t size)
{
    u64 table = Capture(reinterpret_cast<u64>(vtable));
    u64 mode = Capture(flags);
    *static_cast<const char**>(self) = reinterpret_cast<const char*>(table);
    void* storage = reinterpret_cast<void*>(Capture(reinterpret_cast<u64>(self)));
    destroy(self);
    if (mode & 1)
        SizedDelete(storage, size);
    return storage;
}
}

extern "C" const char VTable_1414D92F8[];
extern "C" void DestroyObject_140BBF470(void*);
extern "C" const char VTable_1414D6280[];
extern "C" void DestroyObject_140B74D70(void*);

// @decomp va=0x140b38970 symbol=IGameSystem_Server_ScalarDelete_140B38970 status=cleaned name=IGameSystem_Server::ScalarDelete subsys=particles
extern "C" DECOMP_NOINLINE void* IGameSystem_Server_ScalarDelete_140B38970(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414D92F8, DestroyObject_140BBF470, 8);
}

// @decomp va=0x140b718e0 symbol=shared_vfunc_b718e0_ScalarDelete_140B718E0 status=cleaned name=ServerObject_ScalarDelete subsys=particles
extern "C" DECOMP_NOINLINE void* shared_vfunc_b718e0_ScalarDelete_140B718E0(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414D92F8, DestroyObject_140BBF470, 0x18);
}

// @decomp va=0x140b72460 symbol=CCollisionProperty_ScalarDelete_140B72460 status=cleaned name=CCollisionProperty::ScalarDelete subsys=particles
extern "C" DECOMP_NOINLINE void* CCollisionProperty_ScalarDelete_140B72460(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414D6280, DestroyObject_140B74D70, 0x78);
}

// @decomp va=0x140bcc190 symbol=CDataObjectAccessSystem_ScalarDelete_140BCC190 status=cleaned name=CDataObjectAccessSystem::ScalarDelete subsys=particles
extern "C" DECOMP_NOINLINE void* CDataObjectAccessSystem_ScalarDelete_140BCC190(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414D92F8, DestroyObject_140BBF470, 0x118);
}

// @decomp va=0x140e39350 symbol=CCheckClient_ScalarDelete_140E39350 status=cleaned name=CCheckClient::ScalarDelete subsys=server_and_world
extern "C" DECOMP_NOINLINE void* CCheckClient_ScalarDelete_140E39350(void* self, u32 flags)
{
    return DestroyInstance(self, flags, VTable_1414D92F8, DestroyObject_140BBF470, 0x20);
}
