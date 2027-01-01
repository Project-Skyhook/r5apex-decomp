#include "tier0/pointer_bits.h"
#include <intrin.h>
#include "tier0/memalloc.h"
#include <string.h>

namespace
{
extern "C" volatile long g_Started_16721507C;
extern "C" bool g_Timer_1696CC5B9;
extern "C" IMemAlloc* g_Instance_16A27E000;
extern "C" byte g_Buffer_167F4D240[];
extern "C" __declspec(dllimport) unsigned timeBeginPeriod(unsigned);
extern "C" __declspec(dllimport) void Sleep(unsigned);
extern "C" IMemAlloc* InitAllocator_140461980(void*);

static FORCEINLINE IMemAlloc* CreateAllocator()
{
    if (_InterlockedCompareExchange(&g_Started_16721507C, 1, 0) != 0)
    {
        while (!g_Instance_16A27E000)
        {
            if (!g_Timer_1696CC5B9)
            {
                g_Timer_1696CC5B9 = true;
                timeBeginPeriod(1);
            }
            Sleep(0);
        }
    }
    else
        g_Instance_16A27E000 = InitAllocator_140461980(g_Buffer_167F4D240);
    return g_Instance_16A27E000;
}

struct Node
{
    byte pad[40];
    byte* data;
};

struct Settings
{
    byte pad[12];
    int release;
    int skip;
};

struct Builder
{
    byte pad[0x20];
    byte pending[0x10];
    unsigned short capacity;
    unsigned short count;
    Node** nodes;
    unsigned short size;
    unsigned short extraCount;
    Node** extra;
    byte pad2[0x30];
    Settings* settings;
    byte* output;
};

extern "C" int CopyMesh_140552F50(Builder*, byte*, byte*);
extern "C" void ResetSmallBuffer_14054D8C0(void*);
}

// Each aligned mesh has its allocation pointer immediately before the data.
static FORCEINLINE void PackMeshesImpl(Builder* b)
{
    auto out = b->output;
    if (!b->settings->skip)
    {
        for (int i = 0; i < b->extraCount; ++i)
        {
            auto node = b->extra[i];
            auto src = node->data;
            node->data = out;
            out += CopyMesh_140552F50(b, src, out);
            if (b->settings->release == 1 && src)
            {
                void* base;
                memcpy(&base, src - sizeof(base), sizeof(base));
                if (!g_pMemAlloc_14D40B538)
                    g_pMemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
                g_pMemAlloc_14D40B538->FreeImpl(base);
            }
        }
    }

    for (int i = 0; i < b->count; ++i)
    {
        auto node = b->nodes[i];
        auto src = node->data;
        node->data = out;
        out += CopyMesh_140552F50(b, src, out);
        if (src)
        {
            void* base;
            memcpy(&base, src - sizeof(base), sizeof(base));
            if (!g_pMemAlloc_14D40B538)
                g_pMemAlloc_14D40B538 = CreateAllocator();
            g_pMemAlloc_14D40B538->FreeImpl(base);
        }
    }
    ResetSmallBuffer_14054D8C0(b->pending);
}

// @decomp va=0x140553310 symbol=PackMeshes_140553310 status=cleaned name=PackMeshes subsys=physics
extern "C" DECOMP_NOINLINE void PackMeshes_140553310(Builder* builder)
{
    PackMeshesImpl(builder);
    builder = PointerOps::ThroughCarry(builder);
}
