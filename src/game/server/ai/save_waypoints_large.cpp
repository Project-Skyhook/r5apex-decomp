// Server AI waypoint save serialization helper.
// @decomp-remove-flags /GT
// @decomp-flags /GA
#include <intrin.h>
namespace AIPathSave
{
struct Allocator
{
    virtual void Reserved0();
    virtual void* Allocate(unsigned __int64);
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Free(void*);
};
extern Allocator* allocator_14D40B538;
extern Allocator* GetAllocator_140462930();


static __forceinline Allocator* GetAllocator()
{
    Allocator* mem = allocator_14D40B538;
    if (!mem)
    {
        mem = GetAllocator_140462930();
        allocator_14D40B538 = mem;
    }
    return mem;
}

struct Waypoint
{
    char data[0x1c];
    int id;
    char pad[8];
    Waypoint* next;
    Waypoint* previous;
};
struct Path { char pad[16]; Waypoint* first; };
struct Navigator { char pad[0x40]; Path* path; };
struct Save { void** methods; };
struct List
{
    Waypoint* data;
    __int64 capacity, grow;
    int count;
    ~List();
};
struct Info { List* list; void* owner; void* field; };
extern void* opsTable_141593168[];
struct Ops
{
    void** methods;
    Ops() { _ReadWriteBarrier(); methods = opsTable_141593168; }
};
extern short version_14131BA4C;
extern void Grow_140F3ECB0(List*, int);

static __forceinline void Purge(List& list)
{
    if (list.grow >= 0)
    {
        if (list.data)
        {
            GetAllocator()->Free(list.data);
            list.data = nullptr;
        }
        list.capacity = 0;
    }
}

inline List::~List()
{
    Purge(*this);
}
}
using namespace AIPathSave;

// @decomp va=0x140f0d8e0 symbol=AI_SaveWaypoints_140F0D8E0 status=cleaned name=AI_SaveWaypoints subsys=ai_and_nav
extern "C" __declspec(noinline) void AI_SaveWaypoints_140F0D8E0(Navigator* self, Save* save)
{
    using WriteShort = void (*)(Save*, short*, int);
    reinterpret_cast<WriteShort>(save->methods[10])(save, &version_14131BA4C, 1);

    List list;
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&list), _mm_setzero_si128());
    list.grow = 0;
    list.count = 0;
    for (Waypoint* node = self->path->first; node; node = node->next)
    {
        int slot = list.count;
        Grow_140F3ECB0(&list, 1);
        Waypoint& dest = list.data[slot];
        dest.id = -1;
        dest = *node;
        dest.previous = nullptr;
        dest.next = nullptr;
    }
    static Ops ops;
    Info info = {&list, nullptr, nullptr};
    using Write = void (*)(Ops*, Info*, Save*);
    reinterpret_cast<Write>(ops.methods[0])(&ops, &info, save);

    for (__int64 i = list.count - 1; i >= 0; --i)
    {
        Waypoint& node = list.data[i];
        if (node.next)
            node.next->previous = node.previous;
        if (node.previous)
            node.previous->next = node.next;
    }
    list.count = 0;
    Purge(list);
}
