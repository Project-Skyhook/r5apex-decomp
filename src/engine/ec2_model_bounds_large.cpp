// @decomp-flags /fp:precise
// @decomp-remove-flag /fp:fast
// Source Engine engine: CModelInfoClient::GetModelBounds implementation.
#include "tier0/platform.h"
#include <string.h>

namespace
{
struct Vec
{
    float x, y, z;
};
struct Model
{
    byte reserved[0x110];
    int type;
    unsigned flags;
    Vec mins;
    Vec maxs;
};
struct StudioHeader
{
    byte reserved[0x6c];
    Vec hullMin, hullMax;
    Vec viewMin, viewMax;
};
struct ModelInfo
{
    struct Methods
    {
        void* reserved[6];
        const StudioHeader* (*GetStudioHeader)(ModelInfo*, const Model*);
    }* methods;
};
extern "C" ModelInfo g_ModelInfo_14173B210;
extern "C" Vec g_ZeroVector_167215060;
}

// @decomp va=0x140257f20 symbol=GetModelBounds_140257F20 status=cleaned name=CModelInfoClient::GetModelBounds subsys=engine_core
extern "C" DECOMP_NOINLINE void GetModelBounds_140257F20(ModelInfo*, const Model* model, Vec* mins, Vec* maxs)
{
    if (!model)
    {
        memset(mins, 0, sizeof(*mins));
        memset(maxs, 0, sizeof(*maxs));
        return;
    }
    switch (model->type)
    {
    case 1:
        mins->x = model->mins.x;
        mins->y = model->mins.y;
        mins->z = model->mins.z;
        maxs->x = model->maxs.x;
        maxs->y = model->maxs.y;
        maxs->z = model->maxs.z;
        return;
    case 3:
    {
        const StudioHeader* header = g_ModelInfo_14173B210.methods->GetStudioHeader(&g_ModelInfo_14173B210, model);
        if (header->viewMin.x == g_ZeroVector_167215060.x && header->viewMin.y == g_ZeroVector_167215060.y &&
            header->viewMin.z == g_ZeroVector_167215060.z && header->viewMax.x == g_ZeroVector_167215060.x &&
            header->viewMax.y == g_ZeroVector_167215060.y && header->viewMax.z == g_ZeroVector_167215060.z)
        {
            *mins = header->hullMin;
            *maxs = header->hullMax;
        }
        else
        {
            *mins = header->viewMin;
            *maxs = header->viewMax;
        }
        return;
    }
    }
    memset(mins, 0, sizeof(*mins));
    memset(maxs, 0, sizeof(*maxs));
}
