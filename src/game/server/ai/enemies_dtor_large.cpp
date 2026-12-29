// Server CAI_Enemies destructor helper.
namespace AIEnemiesDestroy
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
using namespace AIEnemiesDestroy;

namespace AIEnemiesDestroy
{
struct Tree
{
    char pad[8];
    void* nodes;
    __int64 capacity;
    __int64 growth;
};
struct Enemies
{
    void* table;
    char pad[0x10];
    Tree tree;
    char tail[0x30];
};
extern void* enemies_1415979A0[];
extern void* base_141510548[];
extern void Clear_140F02F10(Enemies*);
extern void ClearTree_140F35C40(Tree*);
}

// @decomp va=0x140f02170 symbol=AI_DestroyEnemies_140F02170 status=cleaned name=CAI_Enemies::DestroyEnemies subsys=ai_and_nav
extern "C" __declspec(noinline) Enemies* AI_DestroyEnemies_140F02170(Enemies* __restrict self, unsigned flags)
{
    self->table = enemies_1415979A0;
    Clear_140F02F10(self);
    Tree& tree = self->tree;
    ClearTree_140F35C40(&tree);
    if (tree.growth >= 0)
    {
        if (tree.nodes)
        {
            GetAllocator()->Free(tree.nodes);
            tree.nodes = nullptr;
        }
        tree.capacity = 0;
    }
    self->table = base_141510548;
    return DeleteObject(self, flags);
}
