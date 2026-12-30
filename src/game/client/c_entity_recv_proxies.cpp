// @decomp-flags /fp:precise
#include "tier1/utlvector.h"
#include <cstring>

namespace
{
struct ProxyData
{
    byte pad[0x20];
    union { u32 bits; int integer; float number; byte low; };
};

struct RenderEntity
{
    byte pad[0x18a];
    byte renderMode;
    byte pad2[0x19c - 0x18b];
    float cloakEndTime;
    float reserved;
    float cloakFadeStart;
    byte pad3[0x1b4 - 0x1a8];
    float cloakFadeDuration;
    byte pad4[0x451 - 0x1b8];
    byte mode;
    byte effect;
    byte effectFlags;
};

extern "C" u32 g_ChangeCounter_14D4DCFC8;

struct CapturePoint
{
    byte pad[0x195];
    bool changed;
};

struct ClientGlobals
{
    byte pad[0x2c];
    float time;
    byte reserved[0x10];
    int tick;
};

struct ClientUpdate
{
    void* owner;
    int tick;
    int flags;
};

extern "C" ClientGlobals* g_ClientGlobals_14171F448;
extern "C" CUtlVector<ClientUpdate> g_Updates_1647B57B8;
extern "C" int g_LastUpdateTick_1647B57D8;
}

extern "C" DECOMP_NOINLINE void RemoveStaleClientUpdates();

// @decomp va=0x1407447f0 symbol=RemoveStaleClientUpdates status=cleaned name=RemoveStaleClientUpdates subsys=client_entities
extern "C" void RemoveStaleClientUpdates()
{
    auto& updates = g_Updates_1647B57B8;
    auto* globals = g_ClientGlobals_14171F448;
    if (g_LastUpdateTick_1647B57D8 > globals->tick)
    {
        updates.RemoveAll();
        return;
    }
    for (int i = updates.Count() - 1; i >= 0; --i)
    {
        if (updates[i].tick != globals->tick && updates.Count() > 0)
        {
            if (i != updates.Count() - 1)
                updates[i] = updates.Base()[s64(updates.Count()) - 1];
            --updates.m_Size;
        }
    }
}

// @decomp va=0x140744880 symbol=Proxy_140744880 status=cleaned name=RecvProxy_AttachmentIndex subsys=client_entities
extern "C" void Proxy_140744880(const ProxyData& data, void*, int* out)
{
    *out = data.integer - 1;
}

// @decomp va=0x140744890 symbol=Proxy_140744890 status=cleaned name=RecvProxy_EntityHandle subsys=client_entities
extern "C" void Proxy_140744890(const ProxyData& data, void*, u32* out)
{
    // The wire format uses 14 index bits. Local handles reserve 16.
    const u32 handle = data.bits;
    if (handle == 0xffffff)
        *out = ~0u;
    else
        *out = (handle & 0x3fff) | ((handle * 4) & 0xffff0000u);
}

// @decomp va=0x1407448c0 symbol=Proxy_1407448C0 status=cleaned name=RecvProxy_CapturePointInt subsys=client_entities
extern "C" void Proxy_1407448C0(const ProxyData& data, CapturePoint* point, int* out)
{
    if (*out != data.integer)
    {
        *out = data.integer;
        point->changed = true;
    }
}

// @decomp va=0x1407448e0 symbol=Proxy_1407448E0 status=cleaned name=RecvProxy_CapturePointFloat subsys=client_entities
extern "C" void Proxy_1407448E0(const ProxyData& data, CapturePoint* point, float* out)
{
    if (*out != data.number)
    {
        std::memcpy(out, &data.number, sizeof(float));
        point->changed = true;
    }
}

// @decomp va=0x140744900 symbol=Proxy_140744900 status=cleaned name=RecvProxy_EstimatedCaptureTime subsys=client_entities
extern "C" void Proxy_140744900(const ProxyData& data, CapturePoint* point, float* out)
{
    const float old = *out;
    std::memcpy(out, &data.number, sizeof(float));
    if (*out > 0.0f)
        *out += g_ClientGlobals_14171F448->time;
    if (*out != old)
        point->changed = true;
}

// @decomp va=0x14060a150 symbol=Proxy_14060A150 status=cleaned name=RecvProxy_RenderEffect subsys=client_entities
extern "C" void Proxy_14060A150(const ProxyData& data, RenderEntity* entity, void*)
{
    entity->effect = data.low;
    entity->effectFlags = 0;
}

// @decomp va=0x14060a170 symbol=Proxy_14060A170 status=cleaned name=RecvProxy_RenderEffectFlags subsys=client_entities
extern "C" void Proxy_14060A170(const ProxyData& data, RenderEntity* entity, void*)
{
    entity->effectFlags = data.low;
}

// @decomp va=0x14060a350 symbol=Proxy_14060A350 status=cleaned name=RecvProxy_RenderMode subsys=client_entities
extern "C" void Proxy_14060A350(const ProxyData& data, RenderEntity* entity, void*)
{
    const byte mode = data.low;
    entity->mode = mode;
    entity->renderMode = mode;
}

// @decomp va=0x14060a370 symbol=Proxy_14060A370 status=cleaned name=RecvProxy_CloakTime subsys=client_entities
extern "C" void Proxy_14060A370(const ProxyData& data, RenderEntity* entity, float* out)
{
    const float old = *out;
    std::memcpy(out, &data.number, sizeof(float));
    if (*out > 0.0f)
        *out += g_ClientGlobals_14171F448->time;
    if (old != data.number)
        entity->cloakFadeDuration = entity->cloakEndTime - entity->cloakFadeStart;
}

// @decomp va=0x14064a6a0 symbol=Proxy_14064A6A0 status=cleaned name=RecvProxy_CountIntUpdate subsys=client_entities
extern "C" void Proxy_14064A6A0(const ProxyData& data, void*, int* out)
{
    const int value = data.integer;
    ++g_ChangeCounter_14D4DCFC8;
    *out = value;
}

// @decomp va=0x14064a6b0 symbol=Proxy_14064A6B0 status=cleaned name=RecvProxy_CountByteUpdate subsys=client_entities
extern "C" void Proxy_14064A6B0(const ProxyData& data, void*, byte* out)
{
    const byte value = data.low;
    ++g_ChangeCounter_14D4DCFC8;
    *out = value;
}

namespace
{
struct WorldState
{
    byte pad[0xa78];
    bool firstDirty;
    byte padA79[0x17];
    bool secondDirty;
};

extern "C" WorldState* g_WorldState_168160A78;
}

// @decomp va=0x1406e5850 symbol=Proxy_1406E5850 status=cleaned name=RecvProxy_MarkWorldTableA subsys=client_entities
extern "C" DECOMP_NOINLINE void Proxy_1406E5850(const void*, void** out, void* data)
{
    WorldState* world = g_WorldState_168160A78;
    *out = data;
    world->firstDirty = true;
}

// @decomp va=0x1406e5870 symbol=Proxy_1406E5870 status=cleaned name=RecvProxy_MarkWorldTableB subsys=client_entities
extern "C" DECOMP_NOINLINE void Proxy_1406E5870(const void*, void** out, void* data)
{
    WorldState* world = g_WorldState_168160A78;
    *out = data;
    world->secondDirty = true;
}

namespace
{
struct MovieDisplay
{
    byte pad[0xa02];
    bool changed;
    char filename[128];
};
struct MovieProxyData
{
    byte pad[0x20];
    const char* text;
};
struct MovieDescriptor;
extern "C" MovieDescriptor g_MovieDisplayClass_141742058;
}

// @decomp va=0x14063d4a0 symbol=Proxy_14063D4A0 status=cleaned name=RecvProxy_MovieFilename subsys=client_entities
extern "C" DECOMP_NOINLINE void Proxy_14063D4A0(const MovieProxyData& data, MovieDisplay* display, void*)
{
    const char* source = data.text;
    // The receive table limits m_szMovieFilename to the size of the destination.
    if (strcmp(display->filename, source))
    {
        strcpy(display->filename, source);
        display->changed = true;
    }
}

// @decomp va=0x14063d490 symbol=MovieDisplay_GetDescriptor status=cleaned name=MovieDisplay_GetDescriptor subsys=client_entities
extern "C" DECOMP_NOINLINE MovieDescriptor* MovieDisplay_GetDescriptor()
{
    return &g_MovieDisplayClass_141742058;
}

namespace
{
struct Entity
{
    struct Methods { void* pad[2]; void* (*Collision)(Entity*); }* methods;
    int handle;
    byte pad[0x778 - 12];
    void* model;
};
struct Handle
{
    struct Table { void* slots[6]; Entity* (*GetEntity)(Handle*); }* methods;
};
struct List
{
    struct Table { void* slots[3]; Handle* (*Find)(List*, int*); }* methods;
};
struct Filter
{
    void* methods;
    Entity* hit;
    byte trace[0x1af1 - 0x10];
    bool accepted;
};
extern "C" List g_List_1421B3FA8;
extern "C" void Trace_140220070(void*, void*);
}

// @decomp va=0x1406e7f80 symbol=TraceEntityHandle_1406E7F80 status=cleaned name=TraceEntityHandle subsys=client_entities
extern "C" DECOMP_NOINLINE int TraceEntityHandle_1406E7F80(Filter* filter, Entity* source)
{
    int id = source->handle;
    Handle* handle = g_List_1421B3FA8.methods->Find(&g_List_1421B3FA8, &id);
    Entity* entity = handle ? handle->methods->GetEntity(handle) : nullptr;
    if (!entity)
        return 0;
    RemoveStaleClientUpdates();
    for (int i = g_Updates_1647B57B8.Count() - 1; i >= 0; --i)
        if (g_Updates_1647B57B8[i].owner == entity)
            return 0;
    if (!entity->model)
        return 0;
    Trace_140220070(filter->trace, entity->methods->Collision(entity));
    if (!filter->accepted)
        return 0;
    filter->hit = entity;
    return 1;
}
