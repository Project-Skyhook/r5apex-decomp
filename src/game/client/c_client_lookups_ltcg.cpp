// @decomp-ltcg
#include "tier0/platform.h"

namespace
{
struct Renderable
{
    struct Methods
    {
        void* reserved[11];
        void* (*GetModel)(Renderable*);
    }* vtbl;
};
struct Studio;
struct Player
{
    byte reserved[16];
    Renderable render;
    byte gap[0x10e0 - 24];
    Studio* studio;
};
extern "C" void UpdateStudio_1407CA870(Player*);
extern "C" void SetPose_1405FA340(Player*, Studio*, int, float);
extern "C" int StudioPoseIndex(Studio*, const char*);

static DECOMP_NOINLINE int LookupPose_1405FA2B0(Player*, Studio* studio, const char* name)
{
    return StudioPoseIndex(studio, name);
}
}

// @decomp va=0x1405eccb0 symbol=SetPoseParameter_1405ECCB0 status=cleaned name=SetPoseParameter subsys=client_entities
extern "C" DECOMP_NOINLINE void SetPoseParameter_1405ECCB0(Player* self, const char* name, float weight)
{
    if (!self->studio && self->render.vtbl->GetModel(&self->render))
        UpdateStudio_1407CA870(self);
    Studio* studio = self->studio;
    if (studio)
    {
        const int index = LookupPose_1405FA2B0(self, studio, name);
        SetPose_1405FA340(self, studio, index, weight);
    }
}

namespace
{
struct NamedPlayer
{
    struct Methods
    {
        void* reserved[0x4b8 / 8];
        bool (*HasName)(NamedPlayer*);
    }* vtbl;
    byte reserved[0x30];
    int index;
};
extern "C" void* g_PlayerNames_14D414740;
extern "C" const char* LookupPlayerName(void*, int);

static DECOMP_NOINLINE const char* PlayerName_14068DB80(void*, int index)
{
    return LookupPlayerName(g_PlayerNames_14D414740, index);
}
}

// @decomp va=0x14071bd60 symbol=GetPlayerName_14071BD60 status=cleaned name=GetPlayerName subsys=client_entities
extern "C" DECOMP_NOINLINE void GetPlayerName_14071BD60(NamedPlayer* self, void*, const char** outName)
{
    if (self && self->vtbl->HasName(self))
    {
        if (g_PlayerNames_14D414740)
            *outName = PlayerName_14068DB80(self, self->index);
        else
            *outName = "";
    }
}

namespace
{
extern "C" void Sq_Error_1408DDB70(const char*, ...);
extern "C" int Snprintf_14047CBE0(char*, size_t, const char*, ...);
extern "C" char* ToLower_1411C1878(char*);
extern "C" bool CacheImage(const char*);

static DECOMP_NOINLINE bool PrecacheImage_1405BDC20(void*, const char* path)
{
    return CacheImage(path);
}
}

// @decomp va=0x1408b2800 symbol=PrecacheImage_1408B2800 status=cleaned name=PrecacheImage subsys=client_entities
extern "C" DECOMP_NOINLINE void PrecacheImage_1408B2800(const char* path)
{
    if (!path || !path[0])
    {
        Sq_Error_1408DDB70("Empty image name.\n");
        return;
    }
    if (path[0] == '.')
    {
        Sq_Error_1408DDB70("Path started with .\n");
        return;
    }
    char buf[0x100];
    Snprintf_14047CBE0(buf, sizeof(buf), "%s", path);
    if (!PrecacheImage_1405BDC20(buf, ToLower_1411C1878(buf)))
        Sq_Error_1408DDB70("Couldn't precache '%s'.\n", path);
}
