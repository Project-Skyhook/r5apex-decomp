#include "tier0/platform.h"
#include <intrin.h>

namespace
{
struct EntityMethods
{
    u8 m_pad00[0x3C0];
    bool (*Check3C0)(void* self);
    u8 m_pad3C8[0x20];
    void* (*Get3E8)(void* self);
    void (*Call3F0)(void* self, void* a, void* b);
    u8 m_pad3F8[0x40];
    bool (*Check438)(void* self);
};

struct Entity
{
    EntityMethods* vtbl;
    u8 m_pad08[0x778];
    u8 m_b780; // +0x780
    u8 m_pad781[0x11F];
    u8 m_b8A0; // +0x8A0
};

struct Engine
{
    struct Methods
    {
        void* reserved[0x808 / 8];
        bool (*Check808)(Engine*);
    }* vtbl;
};
struct Setting { byte reserved[0x6c]; int m_nValue; };
extern "C" Setting* g_pCv61C_1418095A8;
extern "C" Engine* g_pEngineClient_14D415040;
extern "C" bool Check61C_140674A10();
}

// @decomp va=0x14061c930 symbol=DispatchEntityEvent_14061C930 status=cleaned name=DispatchEntityEvent subsys=client_entities
extern "C" DECOMP_NOINLINE void DispatchEntityEvent_14061C930(Entity* self, void* arg)
{
    if (!self->vtbl->Check438(self))
        return;
    if (!g_pCv61C_1418095A8->m_nValue)
        return;
    if (!g_pEngineClient_14D415040->vtbl->Check808(g_pEngineClient_14D415040))
        return;
    if (!Check61C_140674A10())
        return;
    if (!self->m_b780 || self->vtbl->Check3C0(self) || self->m_b8A0)
        return;
    void* value = self->vtbl->Get3E8(self);
    self->vtbl->Call3F0(self, value, arg);
}
