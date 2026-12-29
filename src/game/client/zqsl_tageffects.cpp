// @decomp-ltcg
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct Effect
{
    int system, type;
    char name[32], secondary[32];
};
struct TimedEffect
{
    int system, type;
    float start, end;
    char name[32], secondary[32];
};
struct Sound
{
    int channel, type;
    float start, end;
    char name[64];
};
template<class T>
struct List
{
    T* memory;
    s64 capacity, growSize;
    int count;
};
struct Tag
{
    byte pad[0x68];
    List<TimedEffect> timed;
    List<Effect> effects;
    List<Sound> sounds;
};
struct Node
{
    int left, right, parent, color;
    const char* name;
    Tag* tag;
};
struct Tree
{
    bool (*less)(const char* const*, const char* const*);
    Node* nodes;
    s64 capacity, grow;
    int root;
};
struct Group { byte reserved; bool dirty; byte pad[6]; Tree tree; };
struct Systems
{
    struct Methods
    {
        void* pad[8];
        void (*Precache)(Systems*, int, const char*, int, void*);
        int (*Find)(Systems*, const char*);
    }* methods;
};

extern "C"
{
    extern Group* g_Group_14D415130;
    extern Systems* g_Systems_14D414768;
    extern bool* g_Dirty_14D415058;
    void Error_1408DDB70(const char*, ...);
    Node* TreeLinks_140711EC0_W8(Tree*, int);
    int AddTag_1406EB2B0(const char*);
    char* CopyName_1411BD6D0(char*, const char*, size_t);
    void ModelFxGroup_Bind_1406EBA20();
}

static FORCEINLINE int FindTag(Group* group, const char* name)
{
    if (name)
    {
        Tree& tree = group->tree;
        int i = tree.root;
        const char* key = name;
        while (i != -1)
        {
            if (tree.less(&key, &tree.nodes[i].name))
                i = TreeLinks_140711EC0_W8(&tree, i)->left;
            else if (tree.less(&tree.nodes[i].name, &key))
                i = TreeLinks_140711EC0_W8(&tree, i)->right;
            else
                break;
        }
        i = _mm_cvtsi128_si32(_mm_cvtsi32_si128(i));
        if (i != -1)
            return i;
    }
    return AddTag_1406EB2B0(name);
}

static FORCEINLINE int FindSystem(const char* name)
{
    if (name && *name)
    {
        int system = g_Systems_14D414768->methods->Find(g_Systems_14D414768, name);
        if (system != 0xffff)
            return system;
        Error_1408DDB70("Client: Missing precache for particle system \"%s\"!\n", name);
    }
    return 0;
}

struct Allocator
{
    virtual void Reserved0() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Reserved2() = 0;
    virtual void* Reallocate(void* memory, size_t size) = 0;
};
extern "C" Allocator* g_Allocator_14D40B538;
extern "C" Allocator* GetAllocator_140462930();

static FORCEINLINE Allocator* GetMemory()
{
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    return g_Allocator_14D40B538;
}

template<class T>
static FORCEINLINE void Grow(List<T>& list, s64 amount)
{
    if (list.growSize < 0)
        return;

    s64 requested = amount + list.capacity;
    s64 capacity = list.capacity;

    if (list.growSize)
    {
        capacity = requested - 1;
        u64 result;
        _addcarry_u64(0, list.growSize - capacity % list.growSize, capacity, &result);
        capacity = result;
    }
    else
    {
        if (!capacity)
            capacity = 1;
        if (capacity < requested)
        {
            do { capacity *= 2; } while (capacity < requested);
            _ReadWriteBarrier();
        }
    }
    if (capacity < requested)
    {
        if (!capacity && requested < 0)
            capacity = -1;
        else
            while (capacity < requested)
                capacity = (capacity + requested) / 2;
    }
    list.capacity = capacity;

    T*& storage = list.memory;
    if (storage)
    {
        list.memory = (T*)GetMemory()->Reallocate(storage, list.capacity * sizeof(T));
    }
    else
    {
        size_t size = capacity * sizeof(T);
        list.memory = (T*)GetMemory()->Allocate(size);
    }
}

template<class T>
static FORCEINLINE void Append(List<T>& list, const T& effect)
{
    int index = list.count;
    s64 amount = index + 1 - list.capacity;
    if (amount > 0)
        Grow(list, amount);
    ++list.count;
    list.memory[index] = effect;
}
}

// @decomp va=0x1406eba80 symbol=AddTagEffect_1406EBA80 status=cleaned name=AddTagEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagEffect_1406EBA80(int type, const char* tag, const char* name, const char* sound)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) Effect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    CopyName_1411BD6D0(effect.secondary, sound, sizeof(effect.secondary));
    effect.secondary[31] = 0;
    effect.system = FindSystem(name);
    effect.type = type;
    bool* dirty = g_Dirty_14D415058;
    if (type == -1)
        dirty[1] = true;
    *dirty = true;
    Append(g_Group_14D415130->tree.nodes[index].tag->effects, effect);
    ModelFxGroup_Bind_1406EBA20();
}

// @decomp va=0x1406ec070 symbol=AddTagTimedEffect_1406EC070 status=cleaned name=AddTagTimedEffect subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagTimedEffect_1406EC070(int type, const char* tag, const char* name, float start, float end, const char* sound)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) TimedEffect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    CopyName_1411BD6D0(effect.secondary, sound, sizeof(effect.secondary));
    effect.secondary[31] = 0;
    effect.start = start;
    effect.end = end;
    effect.system = FindSystem(name);
    effect.type = type;
    Append(g_Group_14D415130->tree.nodes[index].tag->timed, effect);
    *g_Dirty_14D415058 = true;
    ModelFxGroup_Bind_1406EBA20();
}

// @decomp va=0x1406ebda0 symbol=AddTagSound_1406EBDA0 status=cleaned name=AddTagSound subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagSound_1406EBDA0(int type, const char* tag, const char* name, int channel, float start, float end)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    alignas(16) Sound effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[63] = 0;
    effect.start = start;
    effect.end = end;
    effect.type = type;
    effect.channel = channel;
    bool* dirty = g_Dirty_14D415058;
    if (type == -1)
        dirty[1] = true;
    *dirty = true;
    Append(g_Group_14D415130->tree.nodes[index].tag->sounds, effect);
    ModelFxGroup_Bind_1406EBA20();
}
