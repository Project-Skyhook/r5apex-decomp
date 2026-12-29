#include <string.h>
#include <intrin.h>

#include "tier0/platform.h"
namespace StringPoolTree
{
struct Node
{
    u16 left, right, parent, color;
    const char* item;
};
struct Tree
{
    bool (*less)(const char* const&, const char* const&);
    Node* nodes;
    ptrdiff_t capacity, grow;
    u16 root, count, free, last;
    Node* elements;
    u16 invalid, reserved;
};
extern "C" Node* At_140481D30(Tree*, u16);
}
using namespace StringPoolTree;

extern "C" u16 Find_140480FF0(Tree*, const char* const&);

namespace
{
struct Collision
{
    byte pad[0x28];
    unsigned flags;
    byte gap[0x38 - 0x2c];
    byte disabled;
    byte gap2[5];
    u16 handle;
};
struct ReleaseInterface
{
    struct Table { void* pad[2]; void (*Release)(ReleaseInterface*); }* vt;
};
struct Renderable { void* vt; };
struct Data { const char *text,*current,*next; };
struct ClientTarget
{
    struct Table
    {
        void *pad[93];
        bool (*Init)(ClientTarget*,const char*,int);
    } *vt;
    void *handle;
    Renderable render;
    ReleaseInterface release;
    void *network, *think;
    byte pad[0x458 - 0x30];
    Collision collision;
    byte gap[0x518 - 0x498];
    const char* name;
    byte gap2[0x870-0x520];
    byte position[0xa80-0x870];
    void* scene;
    byte gap3[0xac0-0xa88];
    int environment;
    int brush;
    void* parent;
};
struct IMemAlloc
{
    virtual void* Unused0() = 0;
    virtual void* Alloc(u64 nSize) = 0;
    virtual void* Unused2() = 0;
    virtual void* Realloc(void* pMem, u64 nSize) = 0;
    virtual void* Unused4() = 0;
    virtual void  Free(void* pMem) = 0;
};

extern "C" IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct VolumeList
{
    ClientTarget** entries;
    s64 capacity, grow;
    int count;
};
extern "C" VolumeList g_Volumes_16447CA10;
extern "C" VolumeList g_ByIndex_16447AE00;
extern "C" void Grow_1401EE690(VolumeList*, int);
extern "C" void UpdatePosition_14061F810(ClientTarget*);
extern "C" void SetPosition_1402EC5A0(void*, void*, float);
extern "C" ClientTarget::Table g_Table_1413F2D10;
extern "C" void* g_Render_1413FA198;
extern "C" ReleaseInterface::Table g_Release_1413F6180;
extern "C" void* g_Net_1413F6FB8;
extern "C" void* g_Think_1413FB608;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Spawn_1406DA5F0(ClientTarget*, Data*);
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Tree g_StringPool_1647CCF48;
    extern const char g_EnvironmentName_1413AC5E0[];
    extern byte g_CollisionList_14C01BAA0[];
    void Construct_1406D9020(ClientTarget*);
    void Parse_1407D57A0(ClientTarget*,Data*);
    const char *Token_14083B530(const char*,char*);
    void Copy_1411BD6D0(char*,const char*,size_t);
    void SolidChanged_1407F12F0(Collision*);
    void Disable_1407F15D0(Collision*, int);
    void Unlink_1402EE9D0(void*, u16);
    const char* Intern_14047BDA0(Tree*, const char*);
}
static FORCEINLINE void SetFlags(Collision& c, unsigned flags)
{
    if (flags != c.flags)
    {
        unsigned changed = c.flags ^ flags;
        c.flags = flags;
        if (changed & 0x80)
            SolidChanged_1407F12F0(&c);
    }
}

static FORCEINLINE const char* Lookup(Tree& pool, const char* name)
{
    u16 index = Find_140480FF0(&pool, name);
    if (index < u16(pool.capacity) && index <= pool.last && At_140481D30(&pool, index)->left != index)
    {
        return pool.nodes[index].item;
    }
    return nullptr;
}

static FORCEINLINE bool GetKey(const char* text, const char* key, char* value)
{
    char token[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,key))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(value,token,2048);
            value[2047] = 0;
            return true;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
    return false;
}
}

// @decomp va=0x1406dad50 symbol=SpawnEnvironmentVolume_1406DAD50 status=cleaned name=SpawnEnvironmentVolume subsys=client_entities
extern "C" DECOMP_NOINLINE const char* SpawnEnvironmentVolume_1406DAD50(Data* data)
{
    ++g_Creating_14D4138EC;
    auto* self = static_cast<ClientTarget*>(GetMemAlloc()->Alloc(0xb00));
    memset(self,0,0xb00);
    if (self)
    {
        Construct_1406D9020(self);
        self->vt = &g_Table_1413F2D10;
        self->render.vt = &g_Render_1413FA198;
        self->release.vt = &g_Release_1413F6180;
        self->network = &g_Net_1413F6FB8;
        self->think = &g_Think_1413FB608;
    }
    else
        self = nullptr;
    --g_Creating_14D4138EC;
    int index = g_Volumes_16447CA10.count;
    Grow_1401EE690(&g_Volumes_16447CA10, 1);
    g_Volumes_16447CA10.entries[index] = self;
    Parse_1407D57A0(self, data);
    Collision& c = self->collision;
    SetFlags(c, c.flags | 0x4000);
    if (!c.disabled++ && c.handle)
        Disable_1407F15D0(&c, 0);
    if (c.handle)
    {
        Unlink_1402EE9D0(g_CollisionList_14C01BAA0, c.handle);
        c.handle = 0;
    }
    self->environment = -1;
    self->parent = nullptr;
    char text[2048];
    GetKey(data->text, "lightEnvironmentIndex", text);
    Scan_1401DBD60(text, "*%d", &self->environment);
    VolumeList& map = g_ByIndex_16447AE00;
    int old = map.count;
    int id = self->environment;
    if (id >= old)
    {
        int target = id + 1;
        int extra = target - old;
        if (extra)
        {
            Grow_1401EE690(&map, extra);
            s64 tail = _mm_cvtsi128_si32(_mm_cvtsi32_si128(map.count - old)) - extra;
            if (tail > 0 && extra > 0)
                memmove(map.entries + target, map.entries + old, tail * sizeof(ClientTarget*));
        }
        if (u32(old) < u32(id))
            __stosq(reinterpret_cast<u64*>(map.entries + old), 0, u32(id-old));
    }
    map.entries[self->environment] = self;
    if (GetKey(data->text, "parentBrushModel", text))
        Scan_1401DBD60(text, "*%d", &self->brush);
    else
        self->brush = 0;

    const char* name = g_EnvironmentName_1413AC5E0;
    const char* value = Lookup(g_StringPool_1647CCF48, name);
    if (value)
        self->name = value;
    else
        self->name = *name ? Intern_14047BDA0(&g_StringPool_1647CCF48, name) : nullptr;
    Spawn_1406DA5F0(self, data);
    UpdatePosition_14061F810(self);
    SetPosition_1402EC5A0(self->scene, self->position, 1.f);
    return data->next;
}

