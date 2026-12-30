// @decomp-ltcg
#include "render_query_list.h"

namespace
{
struct ID3DQuery_3d1a50
{
    struct Vtbl
    {
        void* pad[2];
        void (*Release)(ID3DQuery_3d1a50*); // +0x10
    }* vtbl;
};

struct IDeviceQuery_3d1a50
{
    struct Vtbl
    {
        void* pad[29];
        s32 (*GetData)(IDeviceQuery_3d1a50*, ID3DQuery_3d1a50*, void*, s32, s32); // +0xe8
    }* vtbl;
};

struct QueryBlock_3d1a50
{
    ID3DQuery_3d1a50* queries[4]; // 0x00
    u8 pad20[0x0c];
    u8 pending[4];                // 0x2c
    QueryBlock_3d1a50* next;      // 0x30
    QueryBlock_3d1a50* prev;      // 0x38
};

extern "C" IDeviceQuery_3d1a50* g_pRenderDevice_14D3F7F10; // 0x14d3f7f10
struct QueryList_3d1a50
{
    void* lock;
};
extern "C" QueryList_3d1a50 g_queryList; // 0x1635a7108
extern "C" QueryBlock_3d1a50* g_freeQueryHead; // 0x1635a70d8
extern "C" {
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
}
}

// @decomp va=0x1403d1a50 symbol=CMatRenderContext_vfunc_115 status=cleaned name=CMatRenderContext::vfunc_115 subsys=rendering
extern "C" DECOMP_NOINLINE void CMatRenderContext_vfunc_115(void* self, QueryBlock_3d1a50* block)
{
    if (!block)
        return;
    if (block->next == block && block->prev != block)
        return;

    for (s32 i = 0; i < 4; ++i)
    {
        ID3DQuery_3d1a50* q = block->queries[i];
        if (q)
        {
            if (block->pending[i])
            {
                s32 res;
                do
                {
                    u64 data;
                    s32 hr = g_pRenderDevice_14D3F7F10->vtbl->GetData(g_pRenderDevice_14D3F7F10, q, &data, 8, 0);
                    if (hr == 0)
                        res = static_cast<s32>(data);
                    else
                        res = (hr == 1) ? -1 : -2;
                } while (res == -1);
                q = block->queries[i];
            }
            q->vtbl->Release(q);
        }
    }
    void* lock = &g_queryList;
    EnterCriticalSection(lock);
    RenderQueryList::RendList_Unlink_3ddeb0_w3e(lock, reinterpret_cast<RenderQueryList::RendNode_w3e_rl*>(block));
    block->prev = g_freeQueryHead;
    g_freeQueryHead = block;
    LeaveCriticalSection(lock);
}
