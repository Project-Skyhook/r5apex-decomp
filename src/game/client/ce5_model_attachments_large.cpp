#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: InitModelAttachments.
// ---------------------------------------------------------------------------

namespace ClientAttachments
{
struct Renderable;
struct Methods
{
    void* data[11];
    void* (*model)(Renderable*);
    void* pad[14];
    int (*lookup)(Renderable*, const char*);
};
struct Renderable { Methods* methods; };
struct Entity
{
    byte data[16];
    Renderable renderable;
    byte pad[0x10e0 - 0x18];
    void* studioHdr;
    byte more[0x1a34 - 0x10e8];
    int modelIndex;
};

struct ModelAttachments
{
    byte data[0x4c0];
    char names[5][80];
    int indices[5];
    byte pad[0xf9c - 0x664];
    char extraNames[14][80];
    byte more[0x177c - 0x13fc];
    bool initialized;
    int reference, head, chest;
    int count;
    int extra[14];
    int muzzleCount;
    int muzzle[4];
    byte tail[0x1ac8 - 0x17dc];
};
static_assert(sizeof(ModelAttachments) == 0x1ac8, "Model attachment layout");

extern "C" ModelAttachments* g_Attachments_16570C5C0;
extern "C" void LockStudioHdr_1407CA870(Entity*);

// @decomp va=0x1407beb30 symbol=InitModelAttachments_1407BEB30 status=cleaned name=InitModelAttachments subsys=client_entities
extern "C" DECOMP_NOINLINE void InitModelAttachments_1407BEB30(Entity* self)
{
    if (!self->studioHdr && self->renderable.methods->model(&self->renderable))
        LockStudioHdr_1407CA870(self);
    if (!self->studioHdr)
        return;
    ModelAttachments& model = g_Attachments_16570C5C0[self->modelIndex];
    if (model.initialized)
        return;
    model.initialized = true;
    Renderable* view = &self->renderable;
    model.reference = view->methods->lookup(view, "REF");
    model.head = view->methods->lookup(view, "HEADFOCUS");
    model.chest = view->methods->lookup(view, "CHESTFOCUS");
    model.count = 0;
    for (s64 i = 0; i < 14; ++i)
    {
        const char* name = model.extraNames[i];
        if (*name)
        {
            int id = view->methods->lookup(view, name);
            model.extra[model.count] = id;
            if (model.extra[model.count] > 0)
                ++model.count;
        }
    }
    model.muzzleCount = 1;
    model.muzzle[0] = view->methods->lookup(view, "PROPGUN");
    model.muzzle[1] = model.muzzle[2] = model.muzzle[3] = 0;
    if (!model.muzzle[0])
    {
        model.muzzle[0] = view->methods->lookup(view, "muzzle_flash");
        if (model.muzzle[0])
        {
            model.muzzle[1] = view->methods->lookup(view, "muzzle_flash2");
            model.muzzle[2] = view->methods->lookup(view, "muzzle_flash3");
            model.muzzle[3] = view->methods->lookup(view, "muzzle_flash4");
            for (int i = 3; i > 0; --i)
                if (model.muzzle[i] > 0)
                {
                    model.muzzleCount = i + 1;
                    break;
                }
        }
    }
    for (int i = 0; i < 5; ++i)
    {
        if (!model.names[i][0])
            break;
        model.indices[i] = view->methods->lookup(view, model.names[i]);
    }
}
}
