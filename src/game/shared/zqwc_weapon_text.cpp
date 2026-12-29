// Shared weapons: RecvProxy for networked weapon text fields.
#include "tier0/platform.h"

namespace
{
struct TextProp
{
    byte pad[24];
    int size;
};

struct TextProxyData
{
    byte pad[0x20];
    const char* text;
    byte pad1[16];
    TextProp* property;
    int element;
    int object;
};

struct TextEntity
{
    struct Functions
    {
        void* pad[170];
        TextEntity* (*asPlayer)(TextEntity*);
    } *vtable;
};

struct EntityList
{
    struct Functions
    {
        TextEntity* (*get)(EntityList*, int);
    } *vtable;
};

struct TextEngine
{
    struct Functions
    {
        void* pad[323];
        void (*process)(TextEngine*, const char*, int, int, char*, int, void*);
    } *vtable;
};

extern "C" EntityList g_EntityList_1421B3FA8;
extern "C" TextEngine* g_Engine_14D415040;

FORCEINLINE void CopyText(const TextProxyData* data, char* out)
{
    if (data->property->size > 0)
    {
        for (int i = 0; i < data->property->size - 1; ++i)
            if (!(out[i] = data->text[i]))
                break;
        out[data->property->size - 1] = 0;
    }
}

FORCEINLINE void ProcessText(const char* text, char* output)
{
    output[0] = 0;
    if (text[0])
        g_Engine_14D415040->vtable->process(g_Engine_14D415040, text, 0, 0, output, 32, nullptr);
}
}

// @decomp va=0x1409f9160 symbol=RecvProxy_WeaponText status=cleaned name=RecvProxy_WeaponText subsys=weapons_and_combat
extern "C" void RecvProxy_WeaponText(const TextProxyData* data, void*, char* output)
{
    auto entity = g_EntityList_1421B3FA8.vtable->get(&g_EntityList_1421B3FA8, data->object);
    if (entity)
        ProcessText(data->text, reinterpret_cast<char*>(entity) + 0x18d4);
    CopyText(data, output);
}
