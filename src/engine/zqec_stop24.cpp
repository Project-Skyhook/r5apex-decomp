// Engine core: stops a worker thread and releases its associated resources.
#include "tier0/platform.h"

struct IMemAlloc
{
    virtual void  v0() = 0;
    virtual void* Alloc(size_t sz) = 0;            // +0x08
    virtual void  v2() = 0;
    virtual void* Realloc(void* p, size_t sz) = 0; // +0x18
    virtual void  v4() = 0;
    virtual void  Free(void* p) = 0;               // +0x28
};

static IMemAlloc* g_pMemAlloc_14D40B538;
extern "C" IMemAlloc* CreateGlobalMemAlloc_140462930();

static FORCEINLINE IMemAlloc* GetMemAlloc()
{
    if (!g_pMemAlloc_14D40B538)
        g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_pMemAlloc_14D40B538;
}

struct CUtlMemoryRaw
{
    void* m_pMemory;          // +0x00
    s64   m_nAllocationCount; // +0x08
    s64   m_nGrowSize;        // +0x10

    FORCEINLINE void Purge()
    {
        if (m_nGrowSize >= 0)
        {
            if (m_pMemory)
            {
                GetMemAlloc()->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

struct CUtlVectorRaw
{
    CUtlMemoryRaw m_Memory; // +0x00
    s32           m_Size;   // +0x18
    u32           m_pad1C;  // +0x1C

    FORCEINLINE void ClearAndPurge()
    {
        m_Size = 0;
        m_Memory.Purge();
        m_Memory.Purge();
    }
};

struct Request
{
    byte pad[48];
    CUtlVectorRaw data;
};

struct Worker
{
    byte pad[0x48];
    void* thread;
    byte reserved[0x48];
    CUtlVectorRaw queue;
    byte other[0x38];
    void* wake;
    byte tail[8];
    bool stopping;
};

extern "C" __declspec(dllimport) int GetExitCodeThread(void*, unsigned*);
extern "C" __declspec(dllimport) int SetEvent(void*);
extern "C" __declspec(dllimport) unsigned WaitForSingleObject(void*, unsigned);
extern "C" __declspec(dllimport) unsigned GetLastError();
extern "C" void Delete_14117FCF0(void*, size_t);
extern "C" void Pop_14026A220(CUtlVectorRaw*);

// @decomp va=0x140268650 symbol=StopWorker_140268650 status=cleaned name=StopWorker subsys=engine_core
extern "C" void StopWorker_140268650(Worker* worker)
{
    unsigned status;
    if (!worker->thread || !GetExitCodeThread(worker->thread, &status) || status != 259)
        return;
    worker->stopping = true;
    SetEvent(worker->wake);
    if (worker->thread)
    {
        unsigned result = WaitForSingleObject(worker->thread, ~0u);
        if (result != 258 && result != 0 && result != ~0u)
            GetLastError();
    }
    while (worker->queue.m_Size > 0)
    {
        Request* request = *static_cast<Request**>(worker->queue.m_Memory.m_pMemory);
        if (request)
        {
            request->data.ClearAndPurge();
            Delete_14117FCF0(request, sizeof(Request));
        }
        Pop_14026A220(&worker->queue);
    }
    worker->queue.m_Size = 0;
    worker->queue.m_Memory.Purge();
}
