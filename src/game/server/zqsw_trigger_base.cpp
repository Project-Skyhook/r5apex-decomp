// Server world: destroys a CBaseTrigger instance, its outputs, and base entity state.
#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Trigger cleanup
// ---------------------------------------------------------------------------

struct IMemAllocTrigger
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

extern "C" IMemAllocTrigger* g_pMemAlloc_14D40B538;
extern "C" IMemAllocTrigger* CreateGlobalMemAlloc_140462930();

static __forceinline IMemAllocTrigger* GetMemAllocTrigger()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

template <typename T>
struct UtlMemTrigger
{
    T*  m_pMemory;          // +0x00
    s64 m_nAllocationCount; // +0x08
    s64 m_nGrowSize;        // +0x10

    __forceinline void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                auto* alloc = g_pMemAlloc_14D40B538;
                T* memory = m_pMemory;
                if (!alloc)
                {
                    alloc = CreateGlobalMemAlloc_140462930();
                    memory = m_pMemory;
                    g_pMemAlloc_14D40B538 = alloc;
                }
                alloc->Free(memory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <typename T>
struct UtlVecTrigger
{
    UtlMemTrigger<T> m_Memory; // +0x00
    s32           m_Size;   // +0x18
    s32           m_pad1c;

    __forceinline void Destroy()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};


struct BaseTrigger
{
    void* vtable;
    byte base[0xc88 - 8];
    UtlVecTrigger<u8> handles;
    byte pad[16];
    int first[4];
    int second[4];
};
extern "C" void DestroyOutput_140D0D0C0(void*);
extern "C" void DestroyEntity_140CE49C0(void*);
extern "C" byte methods_141537FF0[];
extern "C" byte* vm_14D4EA680;
extern "C" void Release_140B34440(byte*, void*);

// @decomp va=0x140e26bd0 symbol=DestroyBase_140E26BD0 status=cleaned name=CBaseTrigger::Destructor subsys=server_and_world
extern "C" void DestroyBase_140E26BD0(BaseTrigger* self)
{
    self->vtable = methods_141537FF0;
    byte* vm = *reinterpret_cast<byte**>(vm_14D4EA680 + 8);
    if (*self->first & 0x8000000)
        Release_140B34440(*reinterpret_cast<byte**>(vm + 0x60) + 0x4050, self->first);
    if (*self->second & 0x8000000)
        Release_140B34440(*reinterpret_cast<byte**>(vm + 0x60) + 0x4050, self->second);
    self->handles.Destroy();
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xc60);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xc38);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xc10);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xbe8);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xbc0);
    DestroyOutput_140D0D0C0(reinterpret_cast<byte*>(self) + 0xb98);
    DestroyEntity_140CE49C0(self);
}
