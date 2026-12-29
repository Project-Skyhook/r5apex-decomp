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
    byte pad[0x458 - 0x20];
    Collision collision;
    byte gap[0x518 - 0x498];
    const char* name;
    byte reserved;
    char targetname[260];
};
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void *Alloc(u64) = 0;
};
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Allocator *g_Allocator_14D40B538;
    extern Tree g_StringPool_1647CCF48;
    extern const char g_InfoTargetClientside_1413AC1C8[];
    extern byte g_CollisionList_14C01BAA0[];
    Allocator *GetAllocator_140462930();
    ClientTarget *Construct_1407E8970(void*);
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

static FORCEINLINE void ParseName(ClientTarget *self, const char *text)
{
    // Client target records require a targetname key.
    char token[2048], targetName[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,"targetname"))
        {
            token[0] = 0;
            if (text)
                Token_14083B530(text,token);
            Copy_1411BD6D0(targetName,token,2048);
            targetName[2047] = 0;
            break;
        }
        token[0] = 0;
        if (text)
            text = Token_14083B530(text,token);
    }
    char* target = self->targetname;
    Copy_1411BD6D0(target, targetName, sizeof(self->targetname));
    target[259] = 0;
}
}

// @decomp va=0x1407e89f0 symbol=SpawnClientTarget_1407E89F0 status=cleaned name=SpawnClientTarget subsys=animation
extern "C" DECOMP_NOINLINE const char* SpawnClientTarget_1407E89F0(Data* data)
{
    ++g_Creating_14D4138EC;
    if (!g_Allocator_14D40B538)
        g_Allocator_14D40B538 = GetAllocator_140462930();
    void *memory = g_Allocator_14D40B538->Alloc(0xa00);
    memset(memory,0,0xa00);
    ClientTarget *self = memory ? Construct_1407E8970(memory) : nullptr;
    --g_Creating_14D4138EC;
    if (self)
    {
        Parse_1407D57A0(self, data);
        if (self->vt->Init(self, nullptr, 0))
        {
            Collision& c = self->collision;
            SetFlags(c, c.flags | 0x1000);
            SetFlags(c, c.flags | 0x4000);
            if (!c.disabled++ && c.handle)
                Disable_1407F15D0(&c, 0);
            if (c.handle)
            {
                Unlink_1402EE9D0(g_CollisionList_14C01BAA0, c.handle);
                c.handle = 0;
            }
            ParseName(self, data->text);
            const char* name = g_InfoTargetClientside_1413AC1C8;
            const char* value = Lookup(g_StringPool_1647CCF48, name);
            if (value)
            {
                self->name = value;
                _ReadWriteBarrier();
            }
            else
                self->name = *name ? Intern_14047BDA0(&g_StringPool_1647CCF48, name) : nullptr;
        }
        else
            self->release.vt->Release(&self->release);
    }
    return data->next;
}
