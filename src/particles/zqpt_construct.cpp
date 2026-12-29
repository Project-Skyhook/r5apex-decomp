// Particles: initializes a particle collection and tracks live byte usage.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct ParticleCollection
{
    const void* methods;
    byte fields[0x748];
};

extern "C" const byte ParticleCollectionMethods_1414D5338;
extern "C" void* FillMemory_14119FFD0(void*, int, size_t);
extern "C" volatile s64 g_ParticleCollectionBytes_14D4E6D60;
extern "C" u16 g_NextParticleCollectionId_16981CFF0;

template <typename T>
FORCEINLINE T __unaligned& Field(ParticleCollection* collection, size_t offset)
{
    return *reinterpret_cast<T __unaligned*>(reinterpret_cast<byte*>(collection) + offset);
}
}

// @decomp va=0x140b12350 symbol=ConstructParticleCollection_140B12350 status=cleaned name=ConstructParticleCollection subsys=particles
extern "C" DECOMP_NOINLINE ParticleCollection* ConstructParticleCollection_140B12350(ParticleCollection* collection, s64 bytes)
{
    static_cast<volatile ParticleCollection*>(collection)->methods = &ParticleCollectionMethods_1414D5338;
    Field<u64>(collection, 0x18) = 0;
    Field<u64>(collection, 0x10) = 0;
    Field<u64>(collection, 0x20) = 0;
    Field<u64>(collection, 0x90) = 0;
    Field<u64>(collection, 0x88) = 0;
    Field<u64>(collection, 0x98) = 0;
    Field<volatile u64>(collection, 0x1a0) = 0;

    const void* methods = static_cast<volatile ParticleCollection*>(collection)->methods;
    FillMemory_14119FFD0(collection, 0, sizeof(*collection));
    collection->methods = methods;
    Field<float>(collection, 0x714) = 1.f;
    Field<byte>(collection, 0x1cc) = 0;
    Field<float>(collection, 0x1d0) = 1000000.f;
    Field<float>(collection, 0x1d4) = 1000000.f;
    Field<float>(collection, 0x1d8) = 1000000.f;
    Field<float>(collection, 0x1dc) = -1000000.f;
    Field<float>(collection, 0x1e0) = -1000000.f;
    Field<float>(collection, 0x1e4) = -1000000.f;
    Field<float>(collection, 0x60) = .05f;
    Field<float>(collection, 0x64) = .05f;
    Field<u64>(collection, 0x68) = 0x41a00000;
    Field<s64>(collection, 0xe8) = bytes;
    _InterlockedExchangeAdd64(&g_ParticleCollectionBytes_14D4E6D60, bytes);

    const u16 id = g_NextParticleCollectionId_16981CFF0;
    Field<u32>(collection, 0x6f0) = 5;
    Field<float>(collection, 0x140) = 1.f;
    Field<float>(collection, 0x144) = 1.f;
    Field<float>(collection, 0x148) = 1.f;
    static_cast<volatile u16&>(Field<u16>(collection, 0x1c0)) = id;
    Field<u16>(collection, 0xab) = 0;
    Field<u32>(collection, 0x58) = 0;
    Field<byte>(collection, 0xad) = 0;
    Field<u64>(collection, 0x150) = 0;
    Field<byte>(collection, 0x28) = 0;
    Field<u64>(collection, 0x40) = 0;
    Field<u32>(collection, 0x48) = 0;
    Field<u16>(collection, 0xaf) = 0;
    Field<byte>(collection, 0xa9) = 0;
    Field<u64>(collection, 0x74) = 0;
    Field<u32>(collection, 0x7c) = 0;
    Field<byte>(collection, 0xb1) = 0;
    Field<u16>(collection, 0x138) = 0;
    Field<byte>(collection, 0xc0) = 0;
    Field<u64>(collection, 0xc4) = 0;
    Field<u32>(collection, 0xe4) = 0;
    Field<u64>(collection, 0xb8) = 0;
    g_NextParticleCollectionId_16981CFF0 = id + 1;

    Field<int>(collection, 0x13c) = -1;
    Field<float>(collection, 0x80) = 1.f;
    Field<float>(collection, 0x84) = 1.f;
    Field<u64>(collection, 0xcc) = 0x3f800000;
    Field<u64>(collection, 0xd4) = 0x41c80000;
    Field<float>(collection, 0xdc) = .5f;
    Field<byte>(collection, 0xe0) = 1;
    Field<int>(collection, 0x134) = -1;
    return collection;
}
