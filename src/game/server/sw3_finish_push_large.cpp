// Server finish push.
namespace PhysicsPush
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Reserved2() = 0;
    virtual void* Realloc(void*, size_t) = 0;
};
extern Allocator* g_Allocator_14D40B538;
extern Allocator* GetAllocator_140462930();
extern void Error_140464C60(const char*, ...);
struct Vector { float x, y, z; };
struct Entity
{
    struct Methods
    {
        void* pad[0x230/8];
        bool (*IsNPC)(Entity*);
        void* gap[(0x5b0-0x238)/8];
        void (*Simulate)(Entity*, float);
    };
    Methods* methods;
    char gap[0x234-8];
    unsigned flags;
    char gap2[0x5c68-0x238];
    float time;
};
inline Entity* ToNPC(Entity* entity)
{
    return entity->methods->IsNPC(entity) ? entity : nullptr;
}
struct Pusher { Entity* entity; void* object; __int64 state; };
struct Pushed
{
    Entity* entity;
    Vector origin;
    char gap[12];
    char trace[0x60];
    Entity* hit;
    char gap2[0x1a1-0x88];
    bool blocked;
    char gap3[14];
};
template<typename T>
struct List
{
    T* data;
    __int64 capacity, growth;
    int size;
    void EnsureCapacity(__int64 requested)
    {
        if (capacity < requested)
        {
            if (growth < 0)
                Error_140464C60("EnsureCapacity( %zd ) called for external buffer of size %zd.\n", requested, capacity);
            capacity = requested;
            if (data)
            {
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                data = static_cast<T*>(g_Allocator_14D40B538->Realloc(data, capacity * sizeof(T)));
            }
            else
            {
                size_t bytes = capacity * sizeof(T);
                if (!g_Allocator_14D40B538)
                    g_Allocator_14D40B538 = GetAllocator_140462930();
                data = static_cast<T*>(g_Allocator_14D40B538->Alloc(bytes));
            }
        }
    }
};
struct Manager
{
    struct Methods { void* pad[2]; void (*Rotate)(Manager*, Entity*, const Vector&); };
    Methods* methods;
    List<Pusher> pushers;
    List<Pushed> pushed;
};
struct Globals { char pad[16]; float time; char gap[28]; float interval; };
extern Globals* gpGlobals_14D4EC368;
extern Manager g_Manager_1423CADC0;
extern List<Pusher> g_History_1423CAE30;
extern void Move_140B5E900(Entity*, const Vector&);
extern void Impact_140BCCF40(Entity*, Entity*, void*);
}
using namespace PhysicsPush;

// @decomp va=0x140d7ee50 symbol=FinishPush status=cleaned name=FinishPush subsys=server_and_world
extern "C" void FinishPush(Manager*, bool rotate, const Vector& angles)
{
    Manager& manager = g_Manager_1423CADC0;
    int old = g_History_1423CAE30.size;
    int count = manager.pushers.size;
    g_History_1423CAE30.EnsureCapacity(old + count);
    g_History_1423CAE30.size += count;
    for (int i = 0; i < count; ++i)
        g_History_1423CAE30.data[__int64(old) + i] = manager.pushers.data[i];
    for (int i = manager.pushed.size - 1; i >= 0; --i)
    {
        Pushed& item = manager.pushed.data[i];
        Entity* entity = item.entity;
        Move_140B5E900(entity, item.origin);
        item.entity->methods->Simulate(item.entity, gpGlobals_14D4EC368->interval);
        Entity* npc = ToNPC(item.entity);
        if (item.blocked && npc)
            npc->time = gpGlobals_14D4EC368->time + 0.5f;
        if (item.hit && !((item.hit->flags | entity->flags) & 0x800000))
            Impact_140BCCF40(entity, item.hit, item.trace);
        if (rotate)
            manager.methods->Rotate(&manager, entity, angles);
    }
}
