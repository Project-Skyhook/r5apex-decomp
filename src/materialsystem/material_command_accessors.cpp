// @decomp-remove-flags /GT
// @decomp-flags /GA
#include "tier0/platform.h"
#include <intrin.h>

namespace MaterialCommands
{
struct Key
{
    byte base[8];
    u16 index;
    u8 slot;
    bool group;
};

struct Layout
{
    byte params[0x1e];
    u8 first;
};

struct Binding
{
    byte base[0x10];
    byte data[0x58 - 0x10];
    Layout* layout;
    void** textures;
    byte params[0x88 - 0x68];
    int count;
    byte state[0x110 - 0x8c];
    int* offsets;
};

struct Descriptor
{
    void* resource;
    u16* entry;
    Layout* layout;
    void* data;
    int count;
};

extern "C" const void* g_Methods_141359088[];
extern "C" __declspec(thread) byte* g_ThreadContext; // TLS +0x18
extern "C" int g_Mode_14171A9B4;
extern "C" bool g_Updating_14C1DB062;
extern "C" bool UpdateMaterials_1403BD8A0(void*, void*);

// @decomp va=0x1403b20b0 symbol=LessMaterialKey_1403B20B0 status=cleaned name=LessMaterialKey subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool LessMaterialKey_1403B20B0(const Key* a, const Key* b)
{
    if (a->group != b->group)
        return a->group;
    if (a->index != b->index)
        return a->index < b->index;
    return a->slot < b->slot;
}

// @decomp va=0x1403b4090 symbol=SetBindingOffset_1403B4090 status=cleaned name=SetBindingOffset subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetBindingOffset_1403B4090(Binding* self, u32 index, int offset)
{
    self->offsets[index - self->layout->first] = offset;
}

// @decomp va=0x1403b40b0 symbol=SetBindingTexture_1403B40B0 status=cleaned name=SetBindingTexture subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetBindingTexture_1403B40B0(Binding* self, u32 index, void* value)
{
    self->textures[index] = value;
}

// @decomp va=0x1403b4880 symbol=GetBindingDescriptor_1403B4880 status=cleaned name=GetBindingDescriptor subsys=files_and_rpak
extern "C" DECOMP_NOINLINE int GetBindingDescriptor_1403B4880(Binding* self, u32 index, void*, Descriptor* out)
{
    out->resource = nullptr;
    out->entry = reinterpret_cast<u16*>(self) + (static_cast<size_t>(index) + 0x42);
    out->layout = self->layout;
    out->data = self->data;
    out->count = self->count;
    return 1;
}

// @decomp va=0x1403b48c0 symbol=RestoreBindingMethods_1403B48C0 status=cleaned name=RestoreBindingMethods subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void RestoreBindingMethods_1403B48C0(const void*** self)
{
    *self = g_Methods_141359088;
}

// @decomp va=0x1403bb850 symbol=SetMaterialMode_1403BB850 status=cleaned name=SetMaterialMode subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetMaterialMode_1403BB850(void*, int mode)
{
    g_Mode_14171A9B4 = mode;
}

// @decomp va=0x1403bb860 symbol=SetThreadContext_1403BB860 status=cleaned name=SetThreadContext subsys=files_and_rpak
extern "C" DECOMP_NOINLINE void SetThreadContext_1403BB860(byte* self)
{
    g_ThreadContext = self + 0x668;
}

// @decomp va=0x1403bd750 symbol=IsUpdatingMaterials_1403BD750 status=cleaned name=IsUpdatingMaterials subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool IsUpdatingMaterials_1403BD750()
{
    return g_Updating_14C1DB062;
}

// @decomp va=0x1403bd760 symbol=UpdateMaterialState_1403BD760 status=cleaned name=UpdateMaterialState subsys=files_and_rpak
extern "C" DECOMP_NOINLINE bool UpdateMaterialState_1403BD760(void* self, void* state)
{
    return UpdateMaterials_1403BD8A0(self, state);
}
} // namespace MaterialCommands
