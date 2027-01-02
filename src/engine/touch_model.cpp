#include "tier0/wide_bits.h"
// @decomp-flags /d2SSAOptimizer-
#include <intrin.h>
#include "tier0/platform.h"
namespace {
extern "C" __declspec(dllimport) void EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
extern "C" byte g_ModelLock_14172E0C8[];
extern "C" byte g_StreamingLock_15FA44BC0[];
struct ScopedCS {
    void* l;
    FORCEINLINE ScopedCS(void* p) : l(p) { EnterCriticalSection(l); }
    FORCEINLINE ~ScopedCS() { LeaveCriticalSection(l); }
};
struct Model { struct Data { void* header; u16* handle; }* data; };
struct Slot { size_t reserved[2]; Model* model; };
struct Streaming {
    struct Resource { byte reserved[6]; byte slot; byte padding[9]; };
    struct Entry { u16 handle; unsigned expiry; };
    byte pad[0x2c]; unsigned frame; byte reserved[0x10];
    Resource resources[65536]; byte storage[0x11c048];
    Entry recent[128]; size_t head, count;
};
static_assert(offsetof(Streaming, recent) == 0x21c088, "Streaming recent list");
extern "C" Slot* g_Slots_14172E0A0;
extern "C" Streaming g_Stream_1660AD140;
}
// @decomp va=0x1401e70c0 symbol=TouchModel_1401E70C0 status=cleaned name=CMDLCache::vfunc_15 subsys=engine_core
extern "C" DECOMP_NOINLINE void TouchModel_1401E70C0(void*, u16 index) {

    Model* model;
    { ScopedCS cs(g_ModelLock_14172E0C8); model = g_Slots_14172E0A0[index].model; }
    if (!model->data) return;
    u16 handle = *model->data->handle;
    AcquireSRWLockExclusive(g_StreamingLock_15FA44BC0);
    auto& stream = g_Stream_1660AD140;
    byte slot = stream.resources[handle].slot;
    if (slot != 128) {
        stream.recent[slot].expiry = stream.frame + 120;
        ReleaseSRWLockExclusive(g_StreamingLock_15FA44BC0);
        return;
    }
    if (stream.count == 128) {
        u16 old = stream.recent[stream.head].handle;
        if (old) stream.resources[old].slot = byte(stream.count);
        stream.head = (stream.head + 1) & 127;
        --stream.count;
    }
    size_t next = (stream.count++ + stream.head) & 127;
    stream.resources[handle].slot = byte(next);
    const size_t offset = next * sizeof(Streaming::Entry);
    auto& entry = *reinterpret_cast<Streaming::Entry*>(reinterpret_cast<byte*>(&stream) + WideOps::ThroughCarry(offset) + offsetof(Streaming, recent));
    entry.handle = handle;
    stream.recent[next].expiry = stream.frame + 120;
    ReleaseSRWLockExclusive(g_StreamingLock_15FA44BC0);
}
