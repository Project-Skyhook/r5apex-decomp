#include "tier0/platform.h"

namespace
{
struct Variable
{
    struct Methods
    {
        const char* (*GetName)(Variable*);
    }* methods;
};
struct Owner
{
    struct Methods
    {
        void* pad00[106];
        Variable* (*GetVariable)(Owner*, u16);
    }* methods;
};
struct Proxy
{
    byte pad00[0x8];
    Owner* owner;
    u16 index;
    byte pad12[0xe];
    char* name;
    byte pad28[0x10];
    u64 length;
};
extern "C" int Compare_140466D30(const char*, const char*);
extern "C" void CAnimatedEntityTextureProxy_OnBind(Proxy*, void*);
}

// @decomp va=0x1405b4670 symbol=AnimateSpecificTexture_Bind status=cleaned name=AnimateSpecificTexture::Bind subsys=physics
extern "C" DECOMP_NOINLINE void AnimateSpecificTexture_Bind(Proxy* self, void* entity)
{
    auto owner = self->owner;
    auto var = owner->methods->GetVariable(owner, self->index);
    const char* name = !self->length ? "" : self->name;

    if (!Compare_140466D30(var->methods->GetName(var), name))
        CAnimatedEntityTextureProxy_OnBind(self, entity);
}
