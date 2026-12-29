// Server CAI_TestHull destructor helper.
namespace AIComponentDestroy
{
struct Allocator
{
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Free(void*);
};
extern Allocator* allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
extern void Delete_1401B3280(void*, int);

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

template<class T>
static __forceinline T* DeleteObject(T* self, unsigned flags)
{
    if (flags & 1)
    {
        if (!(flags & 4))
            GetAllocator()->Free(self);
        else
            Delete_1401B3280(self, sizeof(T));
    }
    return self;
}
}
using namespace AIComponentDestroy;

namespace AIComponentDestroy
{
struct TestHull
{
    void* table;
    char pad[0x5960 - 8];
    void* think;
    void* movement;
    char tail[0x6660 - 0x5970];
};
extern TestHull* testHull_14D4ECF88;
extern void* table_141593B08[];
extern void* think_141596E20[];
extern void* movement_1415963A8[];
extern void DestroyBase_140EB8230(TestHull*);
}

// @decomp va=0x140eff030 symbol=AI_DestroyTestHull_140EFF030 status=cleaned name=CAI_TestHull::DestroyTestHull subsys=ai_and_nav
extern "C" __declspec(noinline) TestHull* AI_DestroyTestHull_140EFF030(TestHull* __restrict self, unsigned flags)
{
    self->table = table_141593B08;
    self->think = think_141596E20;
    self->movement = movement_1415963A8;
    testHull_14D4ECF88 = nullptr;
    DestroyBase_140EB8230(self);
    return DeleteObject(self, flags);
}
