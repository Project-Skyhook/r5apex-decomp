#include "tier0/platform.h"

namespace
{
struct KeyValues;
struct HudTexture;
struct HudTextureList;
struct PropertyMap
{
    const char* name;
    void* reserved[4];
    HudTexture** (*access)(void*);
};

struct CenterPrint
{
    struct Methods
    {
        void* reserved;
        void (*Destroy)(CenterPrint*);
    }* methods;
    void* panel;
};

struct Allocator
{
    struct Methods
    {
        void* reserved;
        void* (*Alloc)(Allocator*, size_t);
    }* methods;
};

extern "C" HudTextureList g_HudTextureList_1422CD610;
extern "C" HudTexture* HudTextureList_Find_1406F1B50(HudTextureList*, const char*);
extern "C" const char* KeyValues_GetString_140474AE0(KeyValues*, const char*, const char*);
extern "C" const char g_EmptyString_141324120[];
static Allocator* g_Allocator_14D40B538;
extern "C" Allocator* CreateAllocator_140462930();
extern "C" void* CenterStringLabel_Construct_140748D30(void*, uintptr_t);
}

// @decomp va=0x14074c140 symbol=HudTextureHandleProperty_SetData_14074C140 status=matched name=CHudTextureHandleProperty::SetData subsys=client_entities
extern "C" DECOMP_NOINLINE void HudTextureHandleProperty_SetData_14074C140(void*, void* panel, KeyValues* settings, PropertyMap* map)
{
    HudTexture** texture = map->access(panel);
    const char* name = KeyValues_GetString_140474AE0(settings, map->name, g_EmptyString_141324120);
    if (name && *name)
        *texture = HudTextureList_Find_1406F1B50(&g_HudTextureList_1422CD610, name);
    else
        *texture = nullptr;
}

// @decomp va=0x140749500 symbol=CenterPrint_Create_140749500 status=matched name=CCenterPrint::Create subsys=client_entities
extern "C" DECOMP_NOINLINE void CenterPrint_Create_140749500(CenterPrint* center, uintptr_t parent)
{
    if (center->panel)
        center->methods->Destroy(center);

    Allocator* allocator = g_Allocator_14D40B538;
    if (!allocator)
        g_Allocator_14D40B538 = allocator = CreateAllocator_140462930();

    void* storage = allocator->methods->Alloc(allocator, 0x328);
    if (storage)
        center->panel = CenterStringLabel_Construct_140748D30(storage, parent);
    else
        center->panel = nullptr;
}

