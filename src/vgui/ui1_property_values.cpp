// Source Engine vgui: CStringProperty::SetData and CTextureIdProperty::SetData helpers.
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct PropertyDescriptor
{
    const char* name;
    byte reserved[0x20];
    void* (*GetTarget)(void*);
};
extern "C" const char* GetString_140474AE0(void*, const char*, const char*);
struct Surface
{
    struct Methods
    {
        void* slots0[38];
        int (*GetTextureId)(Surface*, const char*);
        void* slot;
        void (*SetTextureFile)(Surface*, int, const char*, int, bool);
        void* slots1[11];
        int (*CreateTextureId)(Surface*, bool);
    }* methods;
};
extern "C" Surface* g_Surface_14D40B3B0;
}

// @decomp va=0x1404cee10 symbol=StringProperty_SetData_1404CEE10 status=cleaned name=CStringProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void StringProperty_SetData_1404CEE10(void*, void* object, void* data, PropertyDescriptor* property)
{
    auto target = static_cast<char*>(property->GetTarget(object));
    const char* text = GetString_140474AE0(data, property->name, "");
    strcpy(target, text);
}


// @decomp va=0x1404cf120 symbol=TextureIdProperty_SetData_1404CF120 status=cleaned name=CTextureIdProperty::SetData subsys=vgui_and_input
extern "C" DECOMP_NOINLINE void TextureIdProperty_SetData_1404CF120(void*, void* object, void* data, PropertyDescriptor* property)
{
    auto textureId = static_cast<volatile int*>(property->GetTarget(object));
    auto path = GetString_140474AE0(data, property->name, "");
    if (path && *path)
    {
        auto surface = g_Surface_14D40B3B0;
        int id = surface->methods->GetTextureId(surface, path);
        if (id == -1)
        {
            surface = g_Surface_14D40B3B0;
            id = surface->methods->CreateTextureId(surface, false);
        }
        surface = g_Surface_14D40B3B0;
        surface->methods->SetTextureFile(surface, id, path, 0, false);
        *textureId = id;
        return;
    }
    *textureId = -1;
}
