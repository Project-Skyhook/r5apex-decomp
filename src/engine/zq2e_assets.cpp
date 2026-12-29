#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Allocator
{
    void* (*Allocate)(Allocator*, size_t, size_t);
};
struct Pool
{
    void (*create)();
    void (*destroy)();
    unsigned capacity;
    unsigned stride;
    unsigned shift;
    unsigned count;
    size_t alignment;
    void* data;
    Allocator* allocator;
};
struct alignas(16) AssetType
{
    unsigned tag;
    unsigned version;
    const char* name;
    void* callbacks[2];
    void (*load)();
    Pool* pool;
    unsigned size;
    unsigned header;
    unsigned alignment;
    unsigned flags;
};
extern "C" Allocator g_Allocator_14171C180;
extern "C" void Create_14043BF30();
extern "C" void Destroy_14043C0F0();
extern "C" void InitRecording_1402A0390(float, void*);
extern "C" byte g_RecordingStorage_166EF1FF0[];

static FORCEINLINE void InitPool(Pool& p, unsigned capacity, unsigned stride)
{
    auto allocator = reinterpret_cast<Allocator*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&g_Allocator_14171C180))));
    unsigned long bit;
    p.create = Create_14043BF30;
    p.destroy = Destroy_14043C0F0;
    p.capacity = capacity;
    p.stride = stride;
    p.shift = _BitScanReverse(&bit, 8) ? bit : ~0u;
    p.count = 0;
    p.alignment = 8;
    p.data = g_Allocator_14171C180.Allocate(allocator, 64, 8);
    p.allocator = allocator;
}

static FORCEINLINE void Register(AssetType& t, unsigned tag, unsigned version, const char* name,
    void (*load)(), Pool& pool, unsigned size, bool& pending)
{
    t.tag = tag;
    t.version = version;
    t.name = name;
    t.callbacks[0] = 0;
    t.callbacks[1] = 0;
    t.load = load;
    t.pool = &pool;
    t.size = size;
    t.header = size;
    t.alignment = 8;
    t.flags = 2;
    pending = false;
}

extern "C" Pool g_Pool_16705BB28;
extern "C" AssetType g_Type_167240A30;
extern "C" bool g_Pending_167ED84AC;
extern "C" void Load_14029F0B0();
extern "C" Pool g_Pool_16705B9F8;
extern "C" AssetType g_Type_1672401F0;
extern "C" bool g_Pending_167ED848B;
extern "C" void Load_14029F0E0();
extern "C" Pool g_Pool_166EF1FC0;
extern "C" AssetType g_Type_167240530;
extern "C" bool g_Pending_167ED8498;
extern "C" void Load_14029F110();
extern "C" Pool g_Pool_16705B938;
extern "C" AssetType g_Type_1672409B0;
extern "C" bool g_Pending_167ED84AA;
extern "C" void Load_14029F140();
}

// @decomp va=0x140297d30 symbol=Assets_Startup status=cleaned name=Assets_Startup subsys=engine_core
extern "C" DECOMP_NOINLINE void Assets_Startup()
{
    InitPool(g_Pool_16705BB28, 40, 72);
    Register(g_Type_167240A30, 0x73677473, 1, "settings", Load_14029F0B0, g_Pool_16705BB28, 72, g_Pending_167ED84AC);

    InitPool(g_Pool_16705B9F8, 40, 72);
    Register(g_Type_1672401F0, 0x746c7473, 0, "settings_layout", Load_14029F0E0, g_Pool_16705B9F8, 72, g_Pending_167ED848B);

    InitRecording_1402A0390(0.0f, g_RecordingStorage_166EF1FF0);
    Register(g_Type_167240530, 0x72696e61, 1, "anim recording", Load_14029F110, g_Pool_166EF1FC0, 816, g_Pending_167ED8498);

    InitPool(g_Pool_16705B938, 100, 16);
    Register(g_Type_1672409B0, 0x74636665, 2, "particle effect", Load_14029F140, g_Pool_16705B938, 16, g_Pending_167ED84AA);
}
