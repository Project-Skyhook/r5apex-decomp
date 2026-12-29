#include "tier0/platform.h"

// ---------------------------------------------------------------------------
// Source Engine client entities: FlushPendingEffects.
// ---------------------------------------------------------------------------

namespace PendingEffects
{
struct Entry
{
    void *entity;
    unsigned serial;
    byte pad[20];
};
struct Request
{
    byte data[0xa8];
};
struct Vector
{
    float x, y, z;
};
struct Event
{
    unsigned handle;
    Vector start, end, normal;
    int type, flags;
    float scale;
    bool local, predicted;
};

extern "C"
{
    extern Entry g_Entities_141F33F58[];
    extern int g_RequestCount_16432AAC0;
    extern Request g_Requests_16432AAC8[];
    extern int g_UpdateCount_141F20910;
    extern unsigned g_Updates_141F20914[];
    extern int g_EventCount_1422CC570;
    extern Event g_Events_1422CC574[];
    extern int g_RefreshCount_14233FE70;
    extern unsigned g_Refresh_14233FE74[];
    void *Create_140646800(Request*, int);
    void Update_140643460(void*);
    void Flush_1407FB960();
    void Flush_1405F3700();
    void Flush_1409FFE80();
    void Dispatch_1406E8840(void*, Vector&, Vector&, Vector&, int, int, float, bool, bool);
    void Refresh_1409E66E0(void*, bool);
}

static FORCEINLINE void *Resolve(unsigned handle)
{
    if (handle == ~0u)
        return nullptr;
    int index = handle == ~0u ? 0xffff : (u16)handle;
    Entry& slot = g_Entities_141F33F58[index];
    return slot.serial == (handle >> 16) ? slot.entity : nullptr;
}

// @decomp va=0x140644f10 symbol=FlushPendingEffects_140644F10 status=cleaned name=FlushPendingEffects subsys=client_entities
extern "C" void FlushPendingEffects_140644F10()
{
    for (int i = 0; i < g_RequestCount_16432AAC0; ++i)
        Create_140646800(&g_Requests_16432AAC8[i], 0);

    for (int i = 0; i < g_UpdateCount_141F20910; ++i)
        if (auto entity = Resolve(g_Updates_141F20914[i]))
            Update_140643460(entity);
    g_UpdateCount_141F20910 = 0;
    Flush_1407FB960();
    Flush_1405F3700();
    Flush_1409FFE80();

    for (int i = 0; i < g_EventCount_1422CC570; ++i)
    {
        Event& event = g_Events_1422CC574[i];
        Dispatch_1406E8840(Resolve(event.handle), event.start, event.end, event.normal,
                           event.type, event.flags, event.scale, event.local, event.predicted);
    }
    g_EventCount_1422CC570 = 0;
    for (int i = 0; i < g_RefreshCount_14233FE70; ++i)
        if (auto entity = Resolve(g_Refresh_14233FE74[i]))
            Refresh_1409E66E0(entity, true);
    g_RefreshCount_14233FE70 = 0;
    g_RequestCount_16432AAC0 = 0;
}
}
