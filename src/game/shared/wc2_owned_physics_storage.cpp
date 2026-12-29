// Source Engine game/shared: ReleaseOwnedPhysicsStorage implementation.
#include "tier0/platform.h"

namespace
{
struct AuxiliaryStorage
{
    u8 state[16];
    void* primaryBlock;
    void* secondaryBlock;
};

struct OwnedPhysicsStorage
{
    void* firstBuffer;
    void* firstInterface;
    void* secondBuffer;
    void* secondInterface;
    AuxiliaryStorage* auxiliary;
};
}

extern "C" void ResetAuxiliaryStorage_140F6E870(AuxiliaryStorage* storage);
extern "C" void FreePhysicsBlock_140F6E800(void* block);
extern "C" void ReleaseSizedAllocation_14117FCF0(void* block, u64 size);
extern "C" void ReleasePhysicsBuffer_140AA69D0(void* buffer);

// @decomp va=0x140a844a0 symbol=ReleaseOwnedPhysicsStorage_140A844A0 status=cleaned name=ReleaseOwnedPhysicsStorage subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE void ReleaseOwnedPhysicsStorage_140A844A0(OwnedPhysicsStorage* storage)
{
    auto* auxiliary = storage->auxiliary;
    if (auxiliary)
    {
        ResetAuxiliaryStorage_140F6E870(auxiliary);
        if (auxiliary->primaryBlock)
            FreePhysicsBlock_140F6E800(auxiliary->primaryBlock);
        if (auxiliary->secondaryBlock)
            FreePhysicsBlock_140F6E800(auxiliary->secondaryBlock);
        ReleaseSizedAllocation_14117FCF0(auxiliary, sizeof(AuxiliaryStorage));
        storage->auxiliary = nullptr;
    }

    using DeletingDestructor = void (*)(void*, unsigned int);
    if (void* object = storage->firstInterface)
    {
        (*static_cast<DeletingDestructor**>(object))[0](object, 1);
        storage->firstInterface = nullptr;
    }
    if (storage->firstBuffer)
    {
        ReleasePhysicsBuffer_140AA69D0(storage->firstBuffer);
        storage->firstBuffer = nullptr;
    }
    if (void* object = storage->secondInterface)
    {
        (*static_cast<DeletingDestructor**>(object))[0](object, 1);
        storage->secondInterface = nullptr;
    }
    if (storage->secondBuffer)
    {
        ReleasePhysicsBuffer_140AA69D0(storage->secondBuffer);
        storage->secondBuffer = nullptr;
    }
}
