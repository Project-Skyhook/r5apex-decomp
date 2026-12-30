#include "vscript/script_instance.h"

using namespace ScriptBinding;

extern "C" void SetCollisionFlags_140B72A90(u8*, u32);
extern "C" void EndDeferredCollision_140B75120(u8*);

static FORCEINLINE u8* GetCollision(u8* p)
{
    u64 result;
    _addcarry_u64(0, reinterpret_cast<u64>(p), 0, &result);
    return reinterpret_cast<u8*>(result) + 0x328;
}

// @decomp va=0x140d195f0 size=132 symbol=SQ_EndDeferredCollision_140D195F0 status=cleaned name=SQ_EndDeferredCollision_140D195F0 subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_EndDeferredCollision_140D195F0(VM* vm)
{
    void* receiver;
    if (!SQ_GetReceiver_1410586E0(vm, &receiver))
        return -1;
    u8* entity = static_cast<u8*>(receiver);
    _ReadWriteBarrier();
    if (static_cast<u8>(*reinterpret_cast<volatile u32*>(entity + 0x350) >> 14) & 1)
    {
        SetCollisionFlags_140B72A90(GetCollision(entity), *reinterpret_cast<u32*>(entity + 0x350) & ~(1u << 14));
        EndDeferredCollision_140B75120(GetCollision(entity));
    }
    return Finish(vm, 0);
}
