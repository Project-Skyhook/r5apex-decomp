// Squirrel VM: constructs shared script VM state and initializes memory tracking.
#include "tier0/platform.h"

namespace ScriptState
{
struct Allocator
{
    virtual void Unused() = 0;
    virtual byte* Alloc(size_t size) = 0;
};

extern "C" Allocator* Memory_14D40B538;
extern "C" Allocator* GetAllocator_140462930();
extern "C" u64 BytesByContext_14D4F3900[];
extern "C" u64 TotalBytes_14D4F38F8;
extern "C" void* Clear_14119FFD0(void*, int, size_t);

struct Value
{
    u64 type;
    u64 data;
    FORCEINLINE void Reset()
    {
        type = 0x1000001;
        data = 0;
    }
};
template <int N>
struct ResetValues
{
    static FORCEINLINE void Run(Value* values)
    {
        ResetValues<N - 1>::Run(values);
        values[N - 1].Reset();
    }
};
template <>
struct ResetValues<0>
{
    static FORCEINLINE void Run(Value*) {}
};
template <int N>
FORCEINLINE void Reset(Value (&values)[N])
{
    ResetValues<N>::Run(values);
}
struct Storage
{
    int context;
    void* data;
    u64 size;
    FORCEINLINE void Init(int id)
    {
        context = id;
        data = nullptr;
        size = 0;
    }
};
struct Type
{
    int kind, reserved, tag;
};
extern "C" void InitMap_140B348F0(void*, int);
struct Map
{
    byte data[32];
    int context;
    FORCEINLINE void Init(int id)
    {
        context = id;
        InitMap_140B348F0(this, 4);
    }
};
struct Shared
{
    byte prefix[0x4008];
    byte* base;
    void* root;
    void* next;
    byte gap[8];
    Value initial;
    byte gap2[24];
    Map map;
    int pad;
    Value slots[2];
    bool flag;
    Value objects[2];
    Storage table;
    Value defaults[9];
    Storage entries;
    byte gap3[64];
    Value delegates[3];
    Storage list;
    byte* pool;
    u64 used;
    byte* arena;
    byte* cursor;
    byte* end;
    int count;
    void* owner;
    Value registry;
    void *head, *tail, *current;
    byte gap4[16];
    Value reference;
    byte gap5[16];
    Value cache[14];
    bool active;
    void *first, *last;
    void* links[4];
    bool busy;
    volatile bool enabled;
    byte gap6[38];
    Value handlers[5];
    void* parent;
    volatile int context;
    int reserved;
    int status;

    FORCEINLINE byte* Allocate(size_t bytes)
    {
        BytesByContext_14D4F3900[context] += bytes;
        if (!Memory_14D40B538)
            Memory_14D40B538 = GetAllocator_140462930();
        byte* data = Memory_14D40B538->Alloc(bytes);
        TotalBytes_14D4F38F8 += bytes;
        return data;
    }
};
static_assert(offsetof(Shared, context) == 0x4430, "Shared state layout");
extern "C" Type* Resolve_140B351F0(Shared*, Type*);
extern "C" void* InitRoot_140B354A0(Shared*, byte*, int, int, int, bool);
}
using namespace ScriptState;

// @decomp va=0x140b2eed0 symbol=ConstructSharedState status=cleaned name=ConstructSharedState subsys=particles
extern "C" DECOMP_NOINLINE Shared* ConstructSharedState(Shared* self, int context)
{
    self->initial.Reset();
    self->map.Init(context);
    Reset(self->slots);
    Reset(self->objects);
    self->table.Init(context);
    Reset(self->defaults);
    self->entries.Init(context);
    Reset(self->delegates);
    self->list.Init(context);
    self->registry.Reset();
    self->reference.Reset();
    Reset(self->cache);
    Reset(self->handlers);
    self->context = context;
    self->first = nullptr;
    self->last = nullptr;
    self->parent = nullptr;
    self->status = 0;
    self->flag = false;
    self->owner = nullptr;
    self->links[0] = nullptr;
    self->links[1] = nullptr;
    self->links[2] = nullptr;
    self->links[3] = nullptr;
    self->tail = nullptr;
    self->active = false;
    self->count = 0;
    self->head = nullptr;
    self->current = nullptr;
    self->enabled = false;

    self->pool = self->Allocate(0x40010);
    Clear_14119FFD0(self->pool, 0, 0x40010);
    self->used = 0;
    self->arena = self->Allocate(0x10000);
    self->cursor = self->arena;
    self->end = self->arena + 0x10000;

    Type type;
    auto registerType = [self, &type](int tag) {
        type.tag = tag;
        Resolve_140B351F0(self, &type);
    };
    type.kind = 0;
    registerType(0);
    registerType(0x4000000);
    registerType(0x1000001);
    registerType(0x5000002);
    registerType(0x5000004);
    registerType(0x1000008);
    registerType(0x40000);
    registerType(0x8000010);
    registerType(0x8000400);
    registerType(0xa000020);
    registerType(0x8000040);
    registerType(0xa000080);
    registerType(0x8000100);
    registerType(0x8000200);
    registerType(0x800);
    registerType(0x8001000);
    registerType(0x8002000);
    registerType(0x8080000);
    registerType(0x8004000);
    registerType(0xa008000);
    registerType(0xa400000);
    registerType(0x8010000);
    registerType(0x8100000);
    registerType(0x8200000);

    self->base = self->pool + 0x25970;
    self->root = InitRoot_140B354A0(self, self->base, 0, 0, 0, true);
    self->next = nullptr;
    return self;
}
