// Source Engine particles: C_OP_RenderModels::vfunc_43 (RenderModels_LoadModel) implementation.
#include "tier0/platform.h"

namespace
{
struct Model;
struct ModelInterface
{
    struct Methods
    {
        void* slots[34];
        int (*LookupSequence)(ModelInterface*, Model*, const char*);
        int (*LookupActivity)(ModelInterface*, Model*, const char*);
        void* unused[7];
        Model* (*LoadModel)(ModelInterface*, const char*);
    }* methods;
};
struct Manager
{
    byte reserved[0x1A0];
    ModelInterface* models;
};
struct ModelRenderer
{
    byte base[0xB0];
    char modelName[0x124];
    char sequence[256];
    char activity[256];
    Model* volatile model;
    int sequenceIndex;
};
extern "C" Manager* g_ParticleManager_14D4E6D68;
extern "C" const char g_EmptyString_141324120[];

static FORCEINLINE ModelInterface* Models()
{
    return g_ParticleManager_14D4E6D68->models;
}
}

// @decomp va=0x140af9490 symbol=RenderModels_LoadModel_140AF9490 status=cleaned name=C_OP_RenderModels::vfunc_43 subsys=particles
extern "C" DECOMP_NOINLINE void RenderModels_LoadModel_140AF9490(ModelRenderer* op)
{
    op->model = Models()->methods->LoadModel(Models(), op->modelName);
    if (*op->sequence != *g_EmptyString_141324120)
        op->sequenceIndex = Models()->methods->LookupSequence(Models(), op->model, op->sequence);
    else if (*op->activity != *g_EmptyString_141324120)
        op->sequenceIndex = Models()->methods->LookupActivity(Models(), op->model, op->activity);
    else
        op->sequenceIndex = -1;
}
