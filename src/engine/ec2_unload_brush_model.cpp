// Source Engine engine: UnloadBrushModel implementation.
#include "tier0/platform.h"

namespace
{
struct Model
{
    byte reserved[0x108];
    unsigned flags;
};
struct Sprite
{
    struct Methods
    {
        void* reserved[13];
        void (*Unload)(Sprite*);
    }* methods;
};
struct BrushResource
{
    Sprite* sprite;
    byte reserved[24];
};
struct ModelLoader
{
    byte reserved[0x1b8];
    BrushResource* resources;
    unsigned count;
};
}

// @decomp va=0x140255fc0 symbol=UnloadBrushModel_140255FC0 status=cleaned name=UnloadBrushModel subsys=engine_core
extern "C" DECOMP_NOINLINE void UnloadBrushModel_140255FC0(ModelLoader* loader, Model* model)
{
    if (model->flags & 4)
    {
        for (unsigned i = 0; i < loader->count; ++i)
        {
            auto* sprite = loader->resources[i].sprite;
            if (sprite)
                sprite->methods->Unload(sprite);
        }
        model->flags &= ~4u;
    }
}
