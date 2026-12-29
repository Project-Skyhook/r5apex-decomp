// Source Engine materialsystem: PrepareTextureCopy implementation.
#include "tier0/platform.h"

namespace
{
struct Texture
{
    void* reserved;
    const char* name;
};
struct TextureDesc
{
    unsigned width, height, levels, slices, format;
    unsigned options[6];
};
struct Job
{
    void* data;
    byte viewDesc[24];
    TextureDesc desc;
    Texture* texture;
    void* allocation;
    unsigned source, destination, count;
    void* resource;
    void* view;
    unsigned frame;
};
struct Device
{
    struct Methods
    {
        void* slots[5];
        int (*CreateTexture2D)(Device*, TextureDesc*, void*, void**);
        void* slot6;
        int (*CreateShaderResourceView)(Device*, void*, void*, void**);
    }* methods;
};
struct Pool
{
    void* state;
    void (*Free)(Pool*, void*);
};
extern "C" Device* g_Device_14D3F7F08;
extern "C" Pool g_Storage_14171C180;
extern "C" unsigned g_Completed_14C1E13D8;
extern "C" unsigned g_Frame_14C1E13D0;
extern "C" void Error_1401EAF50(int, const char*, ...);

static FORCEINLINE const char* Name(Job* job)
{
    return job->texture->name ? job->texture->name : "(no debug name)";
}

static FORCEINLINE void CreateTexture(Job* job, void* data)
{
    int result = g_Device_14D3F7F08->methods->CreateTexture2D(g_Device_14D3F7F08,
        &job->desc, data, &job->resource);
    if (result < 0)
        Error_1401EAF50(5, "CreateTexture2D failed for Gfx_TextureAsset_ResizeAndCopy on '%s' with HRESULT 0x%x width: %d  height: %d  mips: %d  imgFormat: 0x%08x\n",
            Name(job), result, job->desc.width, job->desc.height, job->desc.levels, job->desc.format);
}
}

// @decomp va=0x1403eff70 symbol=PrepareTextureCopy_1403EFF70 status=cleaned name=PrepareTextureCopy subsys=rendering
extern "C" DECOMP_NOINLINE void PrepareTextureCopy_1403EFF70(Job* job)
{
    if (job->allocation)
    {
        CreateTexture(job, job->data);
        if (job->data)
        {
            job->data = nullptr;
            ++g_Completed_14C1E13D8;
        }
        g_Storage_14171C180.Free(&g_Storage_14171C180, job->allocation);
        job->allocation = nullptr;
    }
    else
        CreateTexture(job, nullptr);

    int result = g_Device_14D3F7F08->methods->CreateShaderResourceView(g_Device_14D3F7F08,
        job->resource, job->viewDesc, &job->view);
    if (result < 0)
        Error_1401EAF50(5, "CreateShaderResourceView failed in Gfx_TextureAsset_ResizeAndCopy on '%s' with HRESULT 0x%x\n",
            Name(job), result);
    job->frame = g_Frame_14C1E13D0;
}
