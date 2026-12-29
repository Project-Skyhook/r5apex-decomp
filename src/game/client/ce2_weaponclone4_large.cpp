#include <intrin.h>
#include <string.h>
#include <new>
// @decomp-flags /GA
// @decomp-remove-flags /GT
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: CreateWeaponClone.
// ---------------------------------------------------------------------------

namespace WeaponClones
{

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


struct Weapon
{
    byte pad[0x1314];
    int model;
    byte pad2[0x16b8-0x1318];
    const char *data;
    byte pad3[0x2806-0x16c0];
    u16 nameOffset;
};
struct ModelInfo
{
    struct Table
    {
        void *pad[4];
        const char *(*GetName)(ModelInfo*,int);
    } *vt;
};
struct Collision
{
    byte pad[0x28];
    unsigned flags;
    byte pad2[12];
    byte disabled;
    byte pad3[5];
    u16 handle;
};
struct Clone
{
    void *vt,*handle,*render,*network,*think,*animate;
    byte pad[0x458-48];
    Collision collision;
    byte pad2[0xff0-0x498];
    bool active;
    byte pad3[0x1300-0xff1];
    bool initialized, pending;
    byte pad4[0x1338-0x1302];
    Weapon *weapon;
    int reserved;
    float transform[12];
    int state;
    int poses[6];
};
extern "C"
{
    extern byte vt_1413DFB70[], vt_1413CB608[], vt_1413CBFF0[], vt_1413CB798[], vt_1413D84C8[];
    extern ModelInfo *g_ModelInfo_14D413E20;
    extern CUtlVector<Clone*> g_Clones_16434DB88;
    extern byte g_Partition_14C01BAA0[];
    void InitAnimating_1405EB5A0(Clone*);
    void InitModel_140617330(Clone*,const char*,int);
    void Dirty_1407F12F0(Collision*);
    void Unlink_1407F15D0(Collision*,int);
    void Remove_1402EE9D0(void*,u16);
    void Think_1407D7290(Clone*,float,int);
}

// @decomp va=0x14062c860 symbol=CreateWeaponClone_14062C860 status=cleaned name=CreateWeaponClone subsys=client_entities
extern "C" Clone *CreateWeaponClone_14062C860(Clone *self, Weapon *weapon)
{
    InitAnimating_1405EB5A0(self);
    self->vt = vt_1413DFB70;
    unsigned invalid = 0x7fc00000;
    float value = *reinterpret_cast<volatile float*>(&invalid);
    self->render = vt_1413CB608;
    self->network = vt_1413CBFF0;
    self->think = vt_1413CB798;
    self->animate = vt_1413D84C8;
    self->pending = false;
    self->weapon = weapon;
    self->poses[0] = -1;
    self->poses[1] = -1;
    self->poses[2] = -1;
    self->poses[3] = -1;
    self->poses[4] = -1;
    self->poses[5] = -1;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            self->transform[i*4+j] = value;

    Weapon *source = self->weapon;
    const char *data = source->data;
    const char *name = source->model > 0 ? g_ModelInfo_14D413E20->vt->GetName(g_ModelInfo_14D413E20,source->model)
                                        : data + 0x6e4 + source->nameOffset;
    InitModel_140617330(self,name,0);
    Collision &collision = self->collision;
    unsigned flags = collision.flags | 0x4000;
    if (flags != collision.flags)
    {
        unsigned changed = collision.flags ^ flags;
        collision.flags = flags;
        if (changed & 0x80)
            Dirty_1407F12F0(&collision);
    }
    if (!collision.disabled++ && collision.handle)
        Unlink_1407F15D0(&collision,0);
    if (collision.handle)
    {
        Remove_1402EE9D0(g_Partition_14C01BAA0,collision.handle);
        collision.handle = 0;
    }
    Think_1407D7290(self,-1.0f,0);
    int index = g_Clones_16434DB88.m_nSize;
    g_Clones_16434DB88.GrowVector<false>();
    g_Clones_16434DB88.m_pMemory[index] = self;
    self->initialized = true;
    self->active = true;
    return self;
}
}
