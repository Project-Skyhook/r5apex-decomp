// @decomp-ltcg
#include <intrin.h>
#include <string.h>
#include "tier0/platform.h"

namespace
{
struct Allocator
{
    virtual void Reserved() = 0;
    virtual void* Allocate(size_t size) = 0;
    virtual void Slot2() = 0;
    virtual void* Reallocate(void*, size_t) = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};
extern "C" Allocator* g_MemAlloc_14D40B538;
extern "C" Allocator* CreateGlobalMemAlloc_140462930();
static FORCEINLINE Allocator* Memory()
{
    if (!g_MemAlloc_14D40B538)
        g_MemAlloc_14D40B538 = CreateGlobalMemAlloc_140462930();
    return g_MemAlloc_14D40B538;
}
struct Panel {
    struct Methods {
        void* slots[193];
        bool (*Enabled)(Panel*);
    }* methods;
};
struct Time {
    byte pad[0x10];
    float current;
};
struct Text {
    u64 data[4];
};
extern "C" Time* globals_14171F448;
extern "C" void Assign_14047FA30(Text*, const char*, size_t);
extern "C" void* methods_141491BC0[];
struct Listener {
    struct Methods {
        void (*Destroy)(Listener*, int);
    }* methods;
    bool active;
    Listener* next;
    Listener* previous;
    Panel* panel;
    int type;
    Text text;
    float start, end;
    float x, y, limit;

    static FORCEINLINE void* operator new(size_t size)
    {
        return Memory()->Allocate(size);
    }

    FORCEINLINE Listener(Panel* target, const char* name, float a, float b, float duration)
    {
        active = true;
        next = nullptr;
        previous = nullptr;
        methods = reinterpret_cast<Methods*>(methods_141491BC0);
        panel = target;
        type = 45;
        Text* storage = &text;
        storage->data[0] = 0;
        storage->data[1] = 0;
        storage->data[2] = 0;
        storage->data[3] = 0;
        Assign_14047FA30(storage, name, name ? strlen(name) + 1 : 0);
        start = end = 0;
        x = a;
        y = b;
        limit = 3.402823466e+38F;
        start = globals_14171F448->current;
        end = duration + globals_14171F448->current;
    }
};
struct Hud {
    byte pad[0x28];
    Panel* panel;
    byte pad2[0x128];
    Listener* listener;
};
extern "C" Listener* head_14D4E6D00;
extern "C" char tag_142337A70;
extern "C" Hud* Cast_141056980(void*, void*, void*);
extern "C" void Error_1408DDB70(const char*);
}

// @decomp va=0x14097e7e0 symbol=Hud_Animate_14097E7E0 status=cleaned name=HudElement::Animate subsys=hud_and_rui
extern "C" void Hud_Animate_14097E7E0(void* object, const char* name, float x, float y, float duration)
{
    Hud* hud = object ? Cast_141056980(object, object, &tag_142337A70) : nullptr;
    if (!hud)
    {
        Error_1408DDB70("First parameter is not a hud element");
        return;
    }
    if (hud->listener)
    {
        hud->listener->methods->Destroy(hud->listener, 1);
        hud->listener = nullptr;
    }
    Panel* panel = hud->panel;
    if (panel && panel->methods->Enabled(panel))
        hud->listener = new Listener(panel, name, x, y, duration);
    auto entry = hud->listener;
    if (entry && !entry->next && !entry->previous && head_14D4E6D00 != entry)
    {
        if (head_14D4E6D00)
        {
            head_14D4E6D00->previous = entry;
            _ReadWriteBarrier();
        }
        entry->next = head_14D4E6D00;
        head_14D4E6D00 = entry;
    }
}
