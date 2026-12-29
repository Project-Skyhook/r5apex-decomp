// VGUI: constructs and initializes the global VGUI system state.
#include "tier0/platform.h"
#include <string.h>
#include <emmintrin.h>

namespace VGuiState
{
struct Vector
{
    void* data;
    u64 capacity;
    u64 growth;
    int count;
    FORCEINLINE void Init()
    {
        data = nullptr;
        capacity = 0;
        growth = 0;
        count = 0;
    }
};
struct Tree
{
    void (*compare)();
    void* data;
    u64 capacity, growth;
    int root, count, freeHead, last;
    void* nodes;
    FORCEINLINE void Init(void (*fn)())
    {
        compare = fn;
        data = nullptr;
        capacity = 0;
        growth = 0;
        root = -1;
        count = 0;
        freeHead = -1;
        last = -1;
        nodes = nullptr;
    }
};
struct SmallTree
{
    void (*compare)();
    u64 buffer[3];
    u16 root, count, freeHead, last;
    FORCEINLINE void Init(void (*fn)())
    {
        compare = fn;
        buffer[0] = 0;
        buffer[1] = 0;
        buffer[2] = 0;
        root = 0xffff;
        count = 0;
        freeHead = 0xffff;
        last = 0xffff;
    }
};
struct __declspec(align(16)) System
{
    const void* tables[3];
    byte gap[12];
    float time;
    byte gap2[36];
    bool active;
    u64 handle;
    byte gap3[8];
    void* buffer;
    u64 size;
    byte gap4[8];
    void* owner;
    byte gap5[8];
    u64 token;
    int flags[8];
    bool valid;
    int mode;
    bool enabled;
    void* panel;
    byte gap6[8];
    int eventData[4];
    u64 eventGrowth;
    int eventCount;
    Vector pendingEvents;
    int state;
    void* client;
    int reserved, index;
    byte storage[0x10000];
    int count;
    byte gap7[16];
    int offset;
    bool dirty;
    byte gap8[87];
    void* current;
    int values[4];
    Vector queues[3];
    Tree registry;
    byte gap9[8];
    SmallTree panels;
    void* nodes;
    bool visible;
    int pos[2];
    bool pending;
    void* next;
    SmallTree controls;
    int slots[8];
    int status;
};
static_assert(offsetof(System, status) == 0x102e0, "VGUI state");
extern "C" System System_1641EE770;
extern "C" char* Name_141F0BFA8;
extern "C" const char Table_14139AA18[], Table_14139A188[], Table_14139A288[];
extern "C" void Compare_1401B3420();
extern "C" void Compare_140206820();
extern "C" void AssignText_14047FA30(char**, const char*, size_t);
}
using namespace VGuiState;

// @decomp va=0x14053cda0 symbol=ConstructVGuiSystem status=cleaned name=ConstructVGuiSystem subsys=vgui_and_input
extern "C" DECOMP_NOINLINE System* ConstructVGuiSystem()
{
    auto& s = System_1641EE770;
    s.active = false;
    s.handle = 0;
    s.buffer = nullptr;
    s.size = 0;
    s.owner = nullptr;
    s.tables[0] = Table_14139AA18;
    s.tables[1] = Table_14139A188;
    s.tables[2] = Table_14139A288;
    _mm_store_si128(reinterpret_cast<__m128i*>(s.flags), _mm_setzero_si128());
    s.flags[4] = 0;
    s.flags[5] = 0;
    s.flags[6] = 0;
    s.flags[7] = 0;
    s.panel = nullptr;
    _mm_store_si128(reinterpret_cast<__m128i*>(s.eventData), _mm_setzero_si128());
    s.eventGrowth = 0;
    s.eventCount = 0;
    s.pendingEvents.Init();
    s.queues[0].Init();
    s.queues[1].Init();
    s.queues[2].Init();
    s.registry.Init(Compare_1401B3420);
    s.panels.Init(Compare_1401B3420);
    s.nodes = nullptr;
    s.visible = false;
    s.pos[0] = s.pos[1] = 0;
    s.pending = false;
    s.next = nullptr;
    s.controls.Init(Compare_140206820);
    s.slots[0] = 0;
    s.slots[1] = 0;
    s.slots[2] = 0;
    s.slots[3] = 0;
    s.slots[4] = 0;
    s.slots[5] = 0;
    s.slots[6] = 0;
    s.slots[7] = 0;
    s.status = 0;
    s.offset = 0;
    s.current = nullptr;
    s.state = 0;
    s.dirty = false;
    s.valid = false;
    s.client = nullptr;
    s.mode = 0;
    s.count = 0;
    memset(s.values, 0, sizeof(s.values));
    s.time = 0.f;
    s.index = -1;
    s.token = ~0ull;
    s.enabled = true;
    AssignText_14047FA30(&Name_141F0BFA8, "vgui", 5);
    return &s;
}
