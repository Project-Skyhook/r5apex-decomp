// @decomp-remove-flag /fp:fast
// @decomp-flags /fp:precise
// CUtlMemory / CUtlVector growth and insertion helpers.

#include "tier0/platform.h"
#include <string.h>
#include <intrin.h>

namespace BullseyeInit
{
struct VectorAllocator
{
    virtual void v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void v4() = 0;
    virtual void Free(void* p) = 0;                // +0x28
};

extern "C" VectorAllocator* g_pMemAlloc;
extern "C" VectorAllocator* CreateGlobalMemAlloc();

static FORCEINLINE VectorAllocator* VectorAllocatorInstance()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateGlobalMemAlloc();
    return g_pMemAlloc;
}

template <size_t ElemSize>
struct RecordStorage
{
    u8* m_pMemory;           // +0x00
    s64 m_nAllocationCount;  // +0x08
    s64 m_nGrowSize;         // +0x10

    static FORCEINLINE s64 CalcNewAlloc(s64 nAllocationCount, s64 nGrowSize, s64 nNewSize, s64 nBytesItem)
    {
        if (nGrowSize)
        {
            s64 current = nNewSize - 1;
            nAllocationCount = current - current % nGrowSize + nGrowSize;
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

    FORCEINLINE void EnsureCapacity(s64 num)
    {
        if (m_nGrowSize < 0)
            return;
        s64 nAllocationRequested = num;
        s64 nNew = CalcNewAlloc(m_nAllocationCount, m_nGrowSize, nAllocationRequested, (s64)ElemSize);
        if (nNew < nAllocationRequested)
        {
            if (nNew == 0 && nAllocationRequested < 0)
                nNew = -1;
            else
            {
                while (nNew < nAllocationRequested)
                    nNew = (nNew + nAllocationRequested) / 2;
            }
        }
        m_nAllocationCount = nNew;
        if (m_pMemory)
        {
            m_pMemory = (u8*)VectorAllocatorInstance()->Realloc(m_pMemory, m_nAllocationCount * ElemSize);
        }
        else
        {
            size_t nBytes = m_nAllocationCount * ElemSize;
            m_pMemory = (u8*)VectorAllocatorInstance()->Alloc(nBytes);
        }
    }
};

template <size_t ElemSize>
struct RecordVector
{
    RecordStorage<ElemSize> m_Memory; // +0x00
    s32 m_Size;                      // +0x18

    FORCEINLINE u8* AddToTail()
    {
        s32 elem = m_Size;
        s64 need = (s64)(elem + 1) - m_Memory.m_nAllocationCount;
        if (need > 0)
            m_Memory.EnsureCapacity((s64)(elem + 1));
        u8* data = m_Memory.m_pMemory;
        ++m_Size;
        return data + elem * ElemSize;
    }
};



struct Changes { byte pad[64]; volatile short flags[1]; };
struct Globals { byte pad[0x78]; Changes* changes; };
struct Cvar { byte pad[0x68]; float value; };
extern "C" Globals* g_Server_14D4EC368;
extern "C" byte g_Table_14159B2E8[];
extern "C" byte g_First_14159C208[];
extern "C" byte g_Second_14159B208[];
extern "C" byte g_Output_1414DA970[];
extern "C" RecordVector<8> g_Bullseyes_1423A4BC0;
extern "C" Cvar* g_Setting_1427C4F68;

struct Output
{
    void* volatile methods;
    volatile int value;
    byte pad[12];
    volatile int handle, type;
    void* actions;
    FORCEINLINE void Init()
    {
        value = 0;
        handle = -1;
        type = 0;
        methods = g_Output_1414DA970;
    }
};

struct Bullseye
{
    void* volatile methods;
    byte pad08[0x50];
    short index;
    byte pad5a[0x234 - 0x5a];
    unsigned flags;
    byte pad238[0x4a4 - 0x238];
    byte state;
    byte pad4a5[0x15f8 - 0x4a5];
    float fov;
    byte pad15fc[0x5960 - 0x15fc];
    void* volatile first;
    void* volatile second;
    byte pad5970[6];
    bool active;
    byte pad5977[0x6650 - 0x5977];
    volatile int painPartner;
    Output onTargeted, onReleased;
    float minDistance;
    bool perfectAccuracy, alwaysTransmit;
};
extern "C" void InitBase_140EB7120(Bullseye*);
extern "C" void AI_InitIndices_E86BB0(Bullseye*, int);

// @decomp va=0x140f503f0 symbol=InitBullseye_140F503F0 status=matched name=sub_140f503f0 subsys=particles
extern "C" DECOMP_NOINLINE Bullseye* InitBullseye_140F503F0(Bullseye* self)
{
    InitBase_140EB7120(self);
    self->methods = g_Table_14159B2E8;
    self->first = g_First_14159C208;
    self->second = g_Second_14159B208;
    self->painPartner = -1;
    self->onTargeted.Init();
    self->onReleased.Init();
    if (self->state != 2)
    {
        if (self->index != -1)
            _InterlockedOr16(&g_Server_14D4EC368->changes->flags[self->index], 0x200);
        self->state = 2;
    }
    unsigned mask = self->flags | 0x800;
    if (self->flags != mask)
    {
        using Notify = void(*)(Bullseye*, unsigned*);
        (*reinterpret_cast<Notify**>(self))[0x6f8 / 8](self, &self->flags);
        self->flags = mask;
    }
    AI_InitIndices_E86BB0(self, int(g_Setting_1427C4F68->value));
    self->painPartner = -1;
    *reinterpret_cast<Bullseye**>(g_Bullseyes_1423A4BC0.AddToTail()) = self;
    self->minDistance = 0.0f;
    self->alwaysTransmit = false;
    self->active = false;
    self->fov = 360.0f;
    return self;
}
}
