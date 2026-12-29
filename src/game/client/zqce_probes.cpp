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
    byte gap2[0xac0-0x520];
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

template<typename T>
struct CUtlVector
{
    T*  m_pMemory;
    s64 m_nAllocCount;
    s64 m_nGrowSize;
    s32 m_nSize;
    u32 pad_1c;

    template<bool growFirst>
    static FORCEINLINE s64 CalcNewAllocCount(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            u64 result;
            if (growFirst)
                _addcarry_u64(0, nGrowSize - (nNewSize - 1) % nGrowSize, nNewSize - 1, &result);
            else
            {
                s64 base = nNewSize - 1;
                _addcarry_u64(0, base - _mm_cvtsi128_si64(_mm_cvtsi64_si128(base)) % nGrowSize, nGrowSize, &result);
            }
            nAllocationCount = result;
        }
        else
        {
            if (!nAllocationCount)
                nAllocationCount = (31 + nBytesItem) / nBytesItem;
            while (nAllocationCount < nNewSize)
                nAllocationCount *= 2;
        }
        return nAllocationCount;
    }

    template<bool growFirst>
    FORCEINLINE void EnsureCapacity(s64 nAllocationRequested)
    {
        
        s64 nNew = CalcNewAllocCount<growFirst>(m_nAllocCount, m_nGrowSize, nAllocationRequested, (s64)sizeof(T));
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
        }
        m_nAllocCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (T*)GetMemAlloc()->Realloc(m_pMemory, (u64)m_nAllocCount * sizeof(T));
        }
        else
        {
            u64 nBytes = (u64)m_nAllocCount * sizeof(T);
            m_pMemory = (T*)GetMemAlloc()->Alloc(nBytes);
        }
    }

    template<bool growFirst>
    FORCEINLINE void GrowVector(s32 num = 1)
    {
        s64 nAllocationRequested = (s64)(m_nSize + num);
        s64 delta = nAllocationRequested - m_nAllocCount;
        if (delta > 0 && m_nGrowSize >= 0)
            EnsureCapacity<growFirst>(m_nAllocCount + delta);
        m_nSize += num;
    }

};



extern "C" CUtlVector<ClientTarget*> g_Probes_16447CA40;
extern "C" ClientTarget::Table g_Table_1413EE5E0;
extern "C" void* g_Render_1413FEBD8;
extern "C" ReleaseInterface::Table g_Release_1413EE318;
extern "C" void* g_Net_1413FA160;
extern "C" void* g_Think_1413FA690;
extern "C" int Scan_1401DBD60(const char*, const char*, ...);
extern "C" void Spawn_1406DA5F0(ClientTarget*, Data*);
extern "C"
{
    extern int g_Creating_14D4138EC;
    extern Tree g_StringPool_1647CCF48;
    extern const char g_ProbeName_1413AC5C8[];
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

static FORCEINLINE void ParseName(ClientTarget *self, const char *text)
{
    char token[2048], targetName[2048];
    while (text)
    {
        token[0] = 0;
        text = Token_14083B530(text,token);
        if (token[0] == '}')
            break;
        if (!strcmp(token,"parentBrushModel"))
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
    Scan_1401DBD60(targetName, "*%d", &self->brush);
}

}

// @decomp va=0x1406da7b0 symbol=SpawnLightProbe_1406DA7B0 status=cleaned name=SpawnLightProbe subsys=client_entities
extern "C" DECOMP_NOINLINE const char* SpawnLightProbe_1406DA7B0(Data* data)
{
    ++g_Creating_14D4138EC;
    auto* self = static_cast<ClientTarget*>(GetMemAlloc()->Alloc(0xb00));
    memset(self,0,0xb00);
    if (self)
    {
        Construct_1406D9020(self);
        self->vt = &g_Table_1413EE5E0;
        self->render.vt = &g_Render_1413FEBD8;
        self->release.vt = &g_Release_1413EE318;
        self->network = &g_Net_1413FA160;
        self->think = &g_Think_1413FA690;
    }
    else
        self = nullptr;
    --g_Creating_14D4138EC;
    int index = g_Probes_16447CA40.m_nSize;
    g_Probes_16447CA40.GrowVector<false>();
    g_Probes_16447CA40.m_pMemory[index] = self;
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
    self->brush = 0;
    ParseName(self, data->text);
    const char* name = g_ProbeName_1413AC5C8;
    const char* value = Lookup(g_StringPool_1647CCF48, name);
    if (value)
        self->name = value;
    else
        self->name = *name ? Intern_14047BDA0(&g_StringPool_1647CCF48, name) : nullptr;
    self->parent = nullptr;
    Spawn_1406DA5F0(self, data);
    return data->next;
}

