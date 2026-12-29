#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct HealthEffect
{
    float fraction;
    int system;
    char name[32], secondary[32], tertiary[32];
    bool loop;
};
struct HealthEffects
{
    HealthEffect* items;
    s64 capacity, grow;
    int count;
};
struct Tag
{
    byte pad[0x28];
    HealthEffects health;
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
    int UtlVec6C_AddToTail_70A130(HealthEffects*, const HealthEffect*);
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

template<typename T>
static FORCEINLINE T* EffectList(T& list)
{
    return reinterpret_cast<T*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(u64(&list))));
}

}

// @decomp va=0x1406eb7e0 symbol=AddTagHealthEffect_1406EB7E0 status=cleaned name=ModelFX_AddTagHealthFXAndSound subsys=client_entities
extern "C" DECOMP_NOINLINE void AddTagHealthEffect_1406EB7E0(float fraction, const char* tag, const char* name, bool loop, const char* start, const char* stop)
{
    Group* group = g_Group_14D415130;
    if (!group)
    {
        Error_1408DDB70("Model fx group not set");
        return;
    }
    int index = FindTag(group, tag);
    g_Systems_14D414768->methods->Precache(g_Systems_14D414768, 0, name, -1, nullptr);
    alignas(16) HealthEffect effect;
    CopyName_1411BD6D0(effect.name, name, sizeof(effect.name));
    effect.name[31] = 0;
    CopyName_1411BD6D0(effect.secondary, start, sizeof(effect.secondary));
    effect.secondary[31] = 0;
    CopyName_1411BD6D0(effect.tertiary, stop, sizeof(effect.tertiary));
    effect.tertiary[31] = 0;
    effect.system = FindSystem(name);
    effect.fraction = fraction;
    effect.loop = loop;
    Tag* owner = g_Group_14D415130->tree.nodes[index].tag;
    HealthEffects& effects = owner->health;
    if (effects.count > 0 && fraction >= effects.items[effects.count - 1].fraction)
        Error_1408DDB70("ModelFX_AddTagHealthFXAndSound: adding an effect '%s' to tag '%s' with healthFrac %0.3f <= previous", name, tag, fraction);

    UtlVec6C_AddToTail_70A130(EffectList(effects), &effect);
    *g_Dirty_14D415058 = true;
    g_Group_14D415130->dirty = true;
}
