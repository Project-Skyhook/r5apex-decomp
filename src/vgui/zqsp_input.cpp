#include "tier0/platform.h"
#include <intrin.h>

namespace VGuiStartup
{
struct Buffer
{
    __m128i storage;
    u64 size;
    int count;
};
struct Map
{
    __m128i storage;
    u64 capacity;
    s16 invalid[2], index[2], head[2];
    void* tree;
};
struct CVGui
{
    void* table;
    int state;
    Buffer events, pending;
    byte gap[12];
    byte flags;
    int mode;
    void* owner;
    __m128i handles;
    int count;
    void* data;
    __m128i slots;
    s16 invalid[2], index[2], head[2];
    void* tree;
    s16 last[4];
    Map maps[2];
    __m128i buffer;
    u64 used;
    int cursor;
    void (*callback)();
    void* context;
    __m128i entries;
    s16 free[2], first[2], root[2];
    void* link;
    void* next;
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
};
extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" CVGui System_1641E5740;
extern "C" byte Methods_141398CF8[];
extern "C" void Callback_140527830();
static_assert(offsetof(CVGui, flags) == 0x5c && offsetof(CVGui, buffer) == 0x120, "CVGui layout");

static FORCEINLINE void InitMap(Map& m, __m128i zero)
{
    m.storage = zero;
    m.capacity = 0;
    m.head[0] = 0;
    m.head[1] = -1;
    m.invalid[0] = -1;
    m.invalid[1] = -1;
    m.index[0] = -1;
    m.index[1] = 0;
    m.tree = nullptr;
}
}
using namespace VGuiStartup;

// @decomp va=0x1405278d0 symbol=ConstructVGui_1405278D0 status=cleaned name=ConstructVGui subsys=vgui_and_input
extern "C" DECOMP_NOINLINE CVGui* ConstructVGui_1405278D0()
{
    CVGui& s = System_1641E5740;
    s.state = 0;
    s.table = Methods_141398CF8;
    __m128i zero = _mm_xor_si128(s.events.storage, s.events.storage);
    s.events.storage = zero;
    s.events.size = 0;
    s.events.count = 0;
    s.pending.storage = zero;
    s.pending.size = 0;
    s.pending.count = 0;
    s.owner = nullptr;
    s.handles = zero;
    s.count = 0;
    s.data = nullptr;

    s.slots = zero;
    s.head[0] = 0;
    s.head[1] = -1;
    s.invalid[0] = -1;
    s.invalid[1] = -1;
    s.index[0] = -1;
    s.index[1] = 0;
    s.tree = nullptr;
    InitMap(s.maps[0], zero);
    InitMap(s.maps[1], zero);

    s.buffer = _mm_set_epi32(0, 4, 0, 0);
    s.used = 0;
    if (!Memory_14D40B538)
        Memory_14D40B538 = CreateAllocator_140462930();
    s.buffer.m128i_u64[0] = reinterpret_cast<u64>(Memory_14D40B538->Alloc(128));

    s.cursor = 0;
    s.callback = Callback_140527830;
    s.context = nullptr;
    s.link = nullptr;
    s.mode = 0;
    s.next = nullptr;
    s.entries = _mm_xor_si128(s.entries, s.entries);
    s.root[0] = 0;
    s.root[1] = -1;
    s.free[0] = -1;
    s.free[1] = -1;
    s.first[0] = -1;
    s.first[1] = 0;
    s.flags = (s.flags & 0xf2) | 2;
    s.last[0] = -1;
    s.last[1] = -1;
    s.last[2] = -1;
    s.last[3] = -1;
    return &s;
}
