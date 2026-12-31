#include "tier0/platform.h"
#include <intrin.h>
#include <string.h>

namespace GpuTexStream
{
struct MaterialSystem
{
    void** vtable;
};

struct D3DDevice
{
    void** vtable;
};

struct BufferDesc
{
    u32 byteWidth;
    u32 usage;
    u32 bindFlags;
    u32 cpuAccessFlags;
    u32 miscFlags;
    u32 structureByteStride;
};

struct SubresData
{
    const void* pSysMem;
    u32 sysMemPitch;
    u32 sysMemSlicePitch;
};

struct SRVDesc
{
    u32 format;
    u32 viewDimension;
    u32 firstElement;
    u32 numElements;
    u32 pad10;
};

struct StreamPair
{
    void* vb;          // +0x00
    void* ib;          // +0x08
    void* buf;         // +0x10
    u8 pad18[0x18];
};
static_assert(sizeof(StreamPair) == 0x30, "StreamPair size");

struct StreamBlock
{
    StreamPair pairs[2]; // +0x00 .. +0x5f
    u8 pad60[0x08];
};
static_assert(sizeof(StreamBlock) == 0x68, "StreamBlock size");

struct StreamViewPair
{
    void* vbView;      // +0x00
    void* ibView;      // +0x08
    void* srv;         // +0x10
    u8 pad18[0x18];
};
static_assert(sizeof(StreamViewPair) == 0x30, "StreamViewPair size");

struct StreamViewBlock
{
    StreamViewPair pairs[2];
    u8 pad60[0x08];
};
static_assert(sizeof(StreamViewBlock) == 0x68, "StreamViewBlock size");

struct PakHashEntry
{
    u64 hash;
    u64 pad08;
    void* value;
    u64 pad18;
};

struct GpuStreamObj
{
    u8 pad00[0x198];
    u64 f198;
    u64 f1a0;
    u64 f1a8;
    u8 pad1b0[0x1a9230];
    u64 f1a93e0;
    u8 pad1a93e8[0x2c];
    u8 flag1a9414;
    u8 pad1a9415[0x8b];
    void* mat1a94a0;
};

extern "C" MaterialSystem* g_Render_14D40B320;
extern "C" void (*g_Cb1_14D415240)();
extern "C" void (*g_Cb2_14D415200)();
extern "C" void* g_SlotA_14D475398;
extern "C" void* g_SlotB_14D4752B8;
extern "C" void* g_DecalClipCs_1671A8980;
extern "C" void* g_Res96_1671A8988;
extern "C" StreamBlock g_StreamBlocks_14D3F1478[256];
extern "C" StreamViewBlock g_StreamViews_14D3F1490[256];
extern "C" D3DDevice* g_D3DDevice_14D3F7F08;
extern "C" u8 g_HashTableBase_16723FB30[];
extern "C" void* g_ShaderHashHit_14D3F7D78;
extern "C" void* g_ParticleCompositePs_14D3F7D40;
extern "C" void* g_DownResDepthPs_14D3F7D48;
extern "C" void* g_FullscreenPosUvVs_14D3F7D50;
extern "C" void* g_ParticleDepthWeightPs_14D3F7D58;
extern "C" void* g_ParticleClearPs_14D3F7D60;
extern "C" void* g_HalfResTileComposeVs_14D3F7C80;
extern "C" void* g_VolumetricLightCompPs_14D3F7EC0;
extern "C" void* g_VolumetricLightingPs_14D3F7EC8;
extern "C" void* g_VolumetricVs_14D3F7ED0;
extern "C" void* g_TexStreamMetricCs_1671CAA68;
extern "C" void* g_TexStreamClearCs_1671CAA70;
extern "C" MaterialSystem g_BeamRenderMgr_1422DE290;
extern "C" MaterialSystem g_SecondService_1422C67B0;
extern "C" MaterialSystem* g_MaterialSystem_14D40B378;
extern "C" __m128 g_VecSrc0_1415BC9F0;
extern "C" __m128 g_VecSrc1_1415BCA40;
extern "C" __m128 g_VecSrc2_1415BCC20;
extern "C" __m128 g_VecSrc3_1415BD720;
extern "C" __m128 g_VecDst0_16434D8E0;
extern "C" __m128 g_VecDst1_16434D8F0;
extern "C" __m128 g_VecDst2_16434D900;
extern "C" __m128 g_VecDst3_16434D910;
struct Vec3
{
    float x;
    float y;
    float z;
};
extern "C" Vec3 g_ZeroA_164323548;
extern "C" Vec3 g_ZeroB_16434FEF8;
extern "C" Vec3 g_ZeroC_16434DC60;
extern "C" Vec3 g_ZeroD_16434D860;
extern "C" Vec3 g_ZeroE_164326398;
extern "C" Vec3 g_ZeroF_16434DC90;
extern "C" Vec3 g_ZeroG_16434FEE8;

extern "C" void StreamBaseInit_14075FAB0(GpuStreamObj*);
extern "C" u64 HashAlignedResourceName_14046CD60(const char*);
extern "C" u64 HashUnalignedResourceName_14046CD70(const char*);
extern "C" void* Pak_HashTableLookup_140442170(u64);
extern "C" void* GetResource_1403EF6E0(int, int, int);
extern "C" void* CreateVertexBuffer_1403EFD20(int);
extern "C" void* CreateIndexBuffer_1403EFDD0(int);
extern "C" void InitView_140407F00(void*, void*);
extern "C" void SetMat_14032C440(void**, void*);

static FORCEINLINE void* LoadShaderPak(const char* name)
{
    using HashFn = u64 (*)(const char*);
    HashFn fn = (reinterpret_cast<uintptr_t>(name) & 3)
        ? HashUnalignedResourceName_14046CD70
        : HashAlignedResourceName_14046CD60;
    u64 hash = fn(name);
    if (!hash)
        return reinterpret_cast<void*>(hash);
    return Pak_HashTableLookup_140442170(hash);
}

static FORCEINLINE void* LookupPakHash(u64 targetHash)
{
    PakHashEntry* entries = reinterpret_cast<PakHashEntry*>(g_HashTableBase_16723FB30 + 0x1000);
    u32 idx = static_cast<u32>(targetHash) & 0x3ffffu;
    u64 cur = entries[idx].hash;
    while (cur != targetHash)
    {
        if (!cur)
            return nullptr;
        idx = (idx + 1u) & 0x3ffffu;
        cur = entries[idx].hash;
    }
    return entries[idx].value;
}

// @decomp va=0x1405d3830 symbol=GPUTextureStream_LoadShaders_1405D3830 status=cleaned name=GPUTextureStream_LoadShaders_1405D3830 subsys=client_entities
extern "C" DECOMP_NOINLINE void GPUTextureStream_LoadShaders_1405D3830(GpuStreamObj* self)
{
    StreamBaseInit_14075FAB0(self);

    using FnReg = void (*)(MaterialSystem*, void*);
    using FnVoid = void (*)(MaterialSystem*);
    using FnFindMat = void* (*)(MaterialSystem*, const char*, u32, u32, bool, void*);
    using FnCreateBuf = void (*)(D3DDevice*, const BufferDesc*, const SubresData*, void**);
    using FnCreateSrv = void (*)(D3DDevice*, void*, const SRVDesc*, void**);

    MaterialSystem* render = g_Render_14D40B320;
    void* slotA = &g_SlotA_14D475398;
    memset(&self->f198, 0, 24);
    self->flag1a9414 = 1;
    reinterpret_cast<FnReg>(render->vtable[0x518 / 8])(render, slotA);
    reinterpret_cast<FnReg>(g_Render_14D40B320->vtable[0x520 / 8])(g_Render_14D40B320, &g_SlotB_14D4752B8);
    reinterpret_cast<FnReg>(g_Render_14D40B320->vtable[0x528 / 8])(g_Render_14D40B320, &g_Cb1_14D415240);
    g_Cb1_14D415240();
    reinterpret_cast<FnReg>(g_Render_14D40B320->vtable[0x530 / 8])(g_Render_14D40B320, &g_Cb2_14D415200);
    g_Cb2_14D415200();

    g_DecalClipCs_1671A8980 = LoadShaderPak("shader/decal_clipping_cs.rpak");
    g_Res96_1671A8988 = GetResource_1403EF6E0(0x60, 0, 2);

    u32 initData[5] = {};
    initData[1] = 1;
    initData[2] = 1;
    for (int b = 0; b < 256; ++b)
    {
        for (u32 j = 0; j < 2; ++j)
        {
            StreamPair* p = &g_StreamBlocks_14D3F1478[b].pairs[j];
            StreamViewPair* v = &g_StreamViews_14D3F1490[b].pairs[j];
            p->vb = CreateVertexBuffer_1403EFD20(j == 1 ? 0x4732 : 0x8e64);
            p->ib = CreateIndexBuffer_1403EFDD0(j == 1 ? 0xfa2 : 0x1f44);

            void* outBuf = nullptr;
            {
                BufferDesc bd = { 0x14, 0, 0x80, 0, 0x10, 0 };
                SubresData srd = { initData, 0, 0 };
                reinterpret_cast<FnCreateBuf>(g_D3DDevice_14D3F7F08->vtable[0x18 / 8])(
                    g_D3DDevice_14D3F7F08, &bd, &srd, &outBuf);
                p->buf = outBuf;
            }
            {
                SRVDesc sd;
                sd.format = 0x2a;
                sd.viewDimension = 1;
                sd.firstElement = 0;
                sd.numElements = 5;
                sd.pad10 = 0;
                reinterpret_cast<FnCreateSrv>(g_D3DDevice_14D3F7F08->vtable[0x40 / 8])(
                    g_D3DDevice_14D3F7F08, outBuf, &sd, &v->srv);
            }

            InitView_140407F00(g_StreamBlocks_14D3F1478[b].pairs[j].vb, &g_StreamViews_14D3F1490[b].pairs[j].vbView);
            InitView_140407F00(g_StreamBlocks_14D3F1478[b].pairs[j].ib, &g_StreamViews_14D3F1490[b].pairs[j].ibView);
        }
    }

    g_ShaderHashHit_14D3F7D78 = LookupPakHash(0x801ddf5308c66bc6ULL);

    const char* fsPosUv = "shader/fullscreen_posuv_vs.rpak";
    g_ParticleCompositePs_14D3F7D40 = LoadShaderPak("shader/particle_composite_ps.rpak");
    g_DownResDepthPs_14D3F7D48 = LoadShaderPak("shader/down_res_depth_ps.rpak");
    g_FullscreenPosUvVs_14D3F7D50 = LoadShaderPak(fsPosUv);
    g_ParticleDepthWeightPs_14D3F7D58 = LoadShaderPak("shader/particle_depth_weight_ps.rpak");
    g_ParticleClearPs_14D3F7D60 = LoadShaderPak("shader/particle_clear_ps.rpak");
    g_HalfResTileComposeVs_14D3F7C80 = LoadShaderPak("shader/half_res_tile_buffer_compose_vs.rpak");
    g_VolumetricLightCompPs_14D3F7EC0 = LoadShaderPak("shader/volumetric_light_composte_ps.rpak");
    g_VolumetricLightingPs_14D3F7EC8 = LoadShaderPak("shader/volumetric_lighting_ps.rpak");
    g_VolumetricVs_14D3F7ED0 = LoadShaderPak(fsPosUv);
    g_TexStreamMetricCs_1671CAA68 = LoadShaderPak("shader/texture_streaming_metric_cs.rpak");
    g_TexStreamClearCs_1671CAA70 = LoadShaderPak("shader/texture_streaming_clear_cs.rpak");

    reinterpret_cast<FnVoid>(g_BeamRenderMgr_1422DE290.vtable[0])(&g_BeamRenderMgr_1422DE290);
    reinterpret_cast<FnVoid>(g_SecondService_1422C67B0.vtable[0x08 / 8])(&g_SecondService_1422C67B0);

    void* mat = reinterpret_cast<FnFindMat>(g_MaterialSystem_14D40B378->vtable[0x338 / 8])(
        g_MaterialSystem_14D40B378, "opaque_ignorez_front", 0, 0xa, true, nullptr);
    SetMat_14032C440(&self->mat1a94a0, mat);

    g_VecDst0_16434D8E0 = g_VecSrc0_1415BC9F0;
    g_VecDst1_16434D8F0 = g_VecSrc1_1415BCA40;
    g_VecDst2_16434D900 = g_VecSrc2_1415BCC20;
    g_VecDst3_16434D910 = g_VecSrc3_1415BD720;

    g_ZeroA_164323548.x = 0.0f; g_ZeroA_164323548.y = 0.0f; g_ZeroA_164323548.z = 0.0f;
    g_ZeroB_16434FEF8.x = 0.0f; g_ZeroB_16434FEF8.y = 0.0f; g_ZeroB_16434FEF8.z = 0.0f;
    g_ZeroC_16434DC60.x = 0.0f; g_ZeroC_16434DC60.y = 0.0f; g_ZeroC_16434DC60.z = 0.0f;
    g_ZeroD_16434D860.x = 0.0f; g_ZeroD_16434D860.y = 0.0f; g_ZeroD_16434D860.z = 0.0f;
    g_ZeroE_164326398.x = 0.0f; g_ZeroE_164326398.y = 0.0f; g_ZeroE_164326398.z = 0.0f;
    g_ZeroF_16434DC90.x = 0.0f; g_ZeroF_16434DC90.y = 0.0f; g_ZeroF_16434DC90.z = 0.0f;
    g_ZeroG_16434FEE8.x = 0.0f; g_ZeroG_16434FEE8.y = 0.0f; g_ZeroG_16434FEE8.z = 0.0f;

    self->f1a93e0 = 0;
}
}
