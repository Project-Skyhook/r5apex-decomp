// Source Engine engine: GetSpriteInfo implementation.
#include <intrin.h>
#include "tier0/platform.h"

namespace
{
struct Material
{
    struct Methods
    {
        void* reserved0[5];
        int (*GetWidth)(Material*);
        int (*GetHeight)(Material*);
        int (*GetFrameCount)(Material*);
        void* reserved1[4];
        void (*AddRef)(Material*);
        void* reserved2[73];
        void (*FinishLoading)(Material*);
    }* methods;
};
struct Video
{
    struct Methods
    {
        void* reserved0[8];
        u16 (*CreateBik)(Video*, const char*, const char*, const char*, int);
        void (*DestroyBik)(Video*, u16);
        void* reserved1[3];
        u16 (*CreateAvi)(Video*, const char*, const char*, const char*);
        void (*DestroyAvi)(Video*, u16);
        void* reserved2;
        Material* (*GetAviMaterial)(Video*, u16);
        void* reserved3;
        void (*GetAviSize)(Video*, u16, int*, int*);
        void* reserved4;
        int (*GetAviFrameCount)(Video*, u16);
        void* reserved5[15];
        Material* (*GetBikMaterial)(Video*, u16);
        void* reserved6;
        void (*GetBikSize)(Video*, u16, int*, int*);
        void* reserved7[13];
        int (*GetBikFrameCount)(Video*, u16);
    }* methods;
};
struct MaterialSystem
{
    struct Methods
    {
        void* reserved[103];
        Material* (*Find)(MaterialSystem*, const char*, u8, int, bool, void*);
    }* methods;
};
struct VGui
{
    struct Methods
    {
        void* reserved[11];
        void (*Flush)(VGui*, int, int);
    }* methods;
};
extern "C" Video* g_Avi_14C119A60;
extern "C" Video* g_Bik_14C119A68;
extern "C" MaterialSystem* g_Materials_14D40B378;
extern "C" VGui g_EngineVGui_141741310;
}

// @decomp va=0x140256040 symbol=GetSpriteInfo_140256040 status=cleaned name=GetSpriteInfo subsys=engine_core
extern "C" DECOMP_NOINLINE void GetSpriteInfo_140256040(const char* name, bool avi, bool bik, int* width, int* height, int* frames, Material** output)
{
    Material* material = nullptr;
    u16 aviHandle = 0xffff;
    u16 bikHandle = 0xffff;
    *frames = 1;
    *height = 1;
    *width = 1;
    if (avi)
    {
        aviHandle = g_Avi_14C119A60->methods->CreateAvi(g_Avi_14C119A60, name, name, "GAME");
        g_Avi_14C119A60->methods->GetAviSize(g_Avi_14C119A60, aviHandle, width, height);
        *frames = g_Avi_14C119A60->methods->GetAviFrameCount(g_Avi_14C119A60, aviHandle);
        if (aviHandle != 0xffff)
            material = g_Avi_14C119A60->methods->GetAviMaterial(g_Avi_14C119A60, aviHandle);
    }
    else if (bik)
    {
        bikHandle = g_Bik_14C119A68->methods->CreateBik(g_Bik_14C119A68, name, name, "GAME", 0);
        if (bikHandle != 0xffff)
        {
            g_Bik_14C119A68->methods->GetBikSize(g_Bik_14C119A68, bikHandle, width, height);
            int frameCount = g_Bik_14C119A68->methods->GetBikFrameCount(g_Bik_14C119A68, bikHandle);
            Video* video = g_Bik_14C119A68;
            *frames = frameCount;
            material = video->methods->GetBikMaterial(video, bikHandle);
        }
    }
    else
    {
        g_EngineVGui_141741310.methods->Flush(&g_EngineVGui_141741310, -1, 0);
        material = g_Materials_14D40B378->methods->Find(g_Materials_14D40B378, name, 0, 10, true, nullptr);
        Material* found = material;
        material = reinterpret_cast<Material*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(material))));
        if (found)
            found->methods->AddRef(material);
        material = reinterpret_cast<Material*>(_mm_cvtsi128_si64(_mm_cvtsi64_si128(intptr_t(material))));
        if (material)
        {
            *width = material->methods->GetWidth(material);
            *height = material->methods->GetHeight(material);
            *frames = material->methods->GetFrameCount(material);
            *output = material;
        }
    }
    material->methods->FinishLoading(material);
    if (aviHandle != 0xffff)
        g_Avi_14C119A60->methods->DestroyAvi(g_Avi_14C119A60, aviHandle);
    if (bikHandle != 0xffff)
        g_Bik_14C119A68->methods->DestroyBik(g_Bik_14C119A68, bikHandle);
}
