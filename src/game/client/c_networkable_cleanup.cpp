#include "tier0/platform.h"

namespace
{
struct Entity
{
    struct Methods
    {
        void* slot0;
        void (*Destroy)(Entity*, s32);
        void* reserved[120];
        void (*Cleanup)(Entity*);
    }* methods;
};

struct Networkable
{
    u8 m_pad00[0x16C];
    u8 m_b16C;
    u8 m_b16D;
    u8 m_pad16E[0x719 - 0x16E];
    u8 m_b719;
    u8 m_pad71A[0x888 - 0x71A];
    u8 m_b888;
};

extern "C"
{
    extern u8     g_bEntLock_16432aac5;
    extern u8     g_bEntInCleanup_14d413925;
    extern u8     g_EntCritSec_16432bfc8[0x28];
    __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
    __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
    void Networkable_CleanupA_14061B0F0(void* ent);
    void Networkable_CleanupB_140622000(void* ent);
    void Networkable_CleanupC_140617950(void* ent);
}
}

// @decomp va=0x1406179b0 symbol=Networkable_Cleanup_1406179B0 status=cleaned name=CleanupNetworkable subsys=client_entities
extern "C" DECOMP_NOINLINE void Networkable_Cleanup_1406179B0(Networkable* self)
{
    u8 locked = g_bEntLock_16432aac5;
    u8 saved = g_bEntInCleanup_14d413925;
    g_bEntInCleanup_14d413925 = 1;
    if (locked)
        EnterCriticalSection(&g_EntCritSec_16432bfc8);
    const auto base = reinterpret_cast<uintptr_t>(self) - 0x18;
    Entity* ent = reinterpret_cast<Entity*>(reinterpret_cast<uintptr_t>(self) - 0x18);
    self->m_b16D = 1;
    Networkable_CleanupA_14061B0F0(ent);
    if (self->m_b888)
        Networkable_CleanupB_140622000(ent);
    ent->methods->Cleanup(ent);
    if (!self->m_b719)
        Networkable_CleanupC_140617950(ent);
    if (self->m_b16C && base)
        ent->methods->Destroy(ent, 1);
    if (locked)
        LeaveCriticalSection(&g_EntCritSec_16432bfc8);
    g_bEntInCleanup_14d413925 = saved;
}
