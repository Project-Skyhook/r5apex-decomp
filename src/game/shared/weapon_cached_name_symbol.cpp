// Source Engine: Thread-safe cached weapon name symbol lookup (client and server).
#include "tier0/platform.h"
#include <intrin.h>

namespace
{
union SymbolLock
{
    struct
    {
        volatile long state;
        uint32_t owner;
    };
    volatile uint64_t word;
};

struct ClientWeaponName
{
    uint8_t pad_0000[0x16c0];
    char m_name[0x131a];  // 0x16c0
    uint16_t m_symbol;    // 0x29da
    uint8_t m_bCached;    // 0x29dc
};

struct ServerWeaponName
{
    uint8_t pad_0000[0x15b0];
    char m_name[0x139a];  // 0x15b0
    uint16_t m_symbol;    // 0x294a
    uint8_t m_bCached;    // 0x294c
};
} // namespace

extern "C" SymbolLock g_SymbolLock_1634F4388;
extern "C" uint8_t g_SymbolTable_1634F4328[];
extern "C" uint32_t (*CurrentThreadId_141296978)();
extern "C" void LockSlow_1404630A0(SymbolLock* lock);
extern "C" void FindSymbol_140480280(void* table, uint16_t* outSym, const char* name);

static FORCEINLINE void LockSymbolTable(SymbolLock& lock)
{
    if (!(lock.state & 0x10000) && _InterlockedCompareExchange(&lock.state, 0x10000, 0) == 0)
        lock.owner = CurrentThreadId_141296978();
    else
        LockSlow_1404630A0(&lock);
}

// @decomp va=0x140a58f10 size=145 symbol=Weapon_GetCachedNameSymbol_Client_140A58F10 status=cleaned name=Weapon_GetCachedNameSymbol_Client subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE uint16_t* Weapon_GetCachedNameSymbol_Client_140A58F10(
    ClientWeaponName* self)
{
    if (!self->m_bCached)
    {
        uint16_t sym;
        LockSymbolTable(g_SymbolLock_1634F4388);
        FindSymbol_140480280(g_SymbolTable_1634F4328, &sym, self->m_name);
        uint16_t tmp = sym;
        volatile uint64_t& lockWord = g_SymbolLock_1634F4388.word;
        lockWord = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
        uint16_t* out = &self->m_symbol;
        *out = tmp;
        self->m_bCached = 1;
        return out;
    }
    return &self->m_symbol;
}

// @decomp va=0x14101bdb0 size=145 symbol=Weapon_GetCachedNameSymbol_Server_14101BDB0 status=cleaned name=Weapon_GetCachedNameSymbol_Server subsys=weapons_and_combat
extern "C" DECOMP_NOINLINE uint16_t* Weapon_GetCachedNameSymbol_Server_14101BDB0(
    ServerWeaponName* self)
{
    if (!self->m_bCached)
    {
        uint16_t sym;
        LockSymbolTable(g_SymbolLock_1634F4388);
        FindSymbol_140480280(g_SymbolTable_1634F4328, &sym, self->m_name);
        uint16_t tmp = sym;
        volatile uint64_t& lockWord = g_SymbolLock_1634F4388.word;
        lockWord = _mm_cvtsi128_si64(_mm_cvtsi64_si128(0));
        uint16_t* out = &self->m_symbol;
        *out = tmp;
        self->m_bCached = 1;
        return out;
    }
    return &self->m_symbol;
}
