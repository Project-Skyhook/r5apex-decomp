// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

// --- Merged from engine_ops_25.cpp ---
namespace ag_u0 {
// Engine core exact sscanf wrapper and wide-char copy twins.

extern "C" {
    void* __cdecl memmove_14119e100(void* dst, const void* src, size_t bytes); // 0x14119e100
}

extern "C" {

// @decomp va=0x1401dbd60 size=81 status=cleaned symbol=V_sscanf_1401DBD60
DECOMP_NOINLINE s32 V_sscanf_1401DBD60(const char* text, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    s32 ret = vsscanf(text, fmt, args);
    va_end(args);
    return ret;
}

} // extern "C"
} // namespace ag_u0

// --- Merged from engine_ops_26.cpp ---
namespace ag_u1 {
// Engine core exact playlist mode counter and HTTP session reset helpers.

namespace AgW2jEngTwins
{
struct KeyValues
{
    u8 name[3];
    u8 nameLow;
    u8 reserved[0x24];
    u8 type, flags;
    u16 nameHigh;
    u32 pad;
    KeyValues* next;
    KeyValues* child;
    KeyValues* chain;

    static FORCEINLINE KeyValues* first(KeyValues* key)
    {
        KeyValues* p = key ? key->child : nullptr;
        while (p && p->type) p = p->next;
        return p;
    }
    static FORCEINLINE KeyValues* after(KeyValues* key)
    {
        KeyValues* p = key ? key->next : nullptr;
        while (p && p->type) p = p->next;
        return p;
    }
};

struct HttpSlot
{
    u8 flag00;
    u8 pad01[0x47];
    char date[0x40];      // +0x48
    u8 empty88;           // +0x88
    u8 pad89[0x1F];
    s32 handleA8;         // +0xA8
};
static_assert(sizeof(HttpSlot) == 0xAC, "HttpSlot size");

extern "C"
{
    KeyValues* FindKey_1404744E0(KeyValues*, const char*, bool);
    extern HttpSlot g_HttpSlots_141846CC8[2];
    void CloseHandle_14032A670(s32 h);
    void CopyStr_14047CBE0(char* dst, size_t maxLen, const char* src);
}
} // namespace AgW2jEngTwins

using namespace AgW2jEngTwins;

// @decomp va=0x1402793a0 size=141 status=cleaned symbol=PlaylistModeCount_1402793A0
extern "C" DECOMP_NOINLINE u8 PlaylistModeCount_1402793A0(KeyValues* playlist)
{
    auto* modes = FindKey_1404744E0(playlist, "gamemodesWithAncestor", false);
    if (!modes)
        modes = FindKey_1404744E0(playlist, "gamemodes", false);
    if (!modes)
        return 0;
    u8 count = 0;
    for (auto* p = KeyValues::first(modes); p; p = KeyValues::after(p))
        ++count;
    return count;
}

// @decomp va=0x1402009d0 size=84 status=cleaned symbol=ResetHttpSlots_1402009D0
extern "C" DECOMP_NOINLINE void ResetHttpSlots_1402009D0()
{
    HttpSlot* s = g_HttpSlots_141846CC8;
    for (int i = 0; i < 2; ++i, ++s)
    {
        if (s->flag00)
        {
            CloseHandle_14032A670(s->handleA8);
            CopyStr_14047CBE0(s->date, 0x40, "Thu, 01 Jan 1970 00:00:00 GMT");
            s->empty88 = 0;
        }
    }
}
} // namespace ag_u1

// --- Merged from engine_ops_27.cpp ---
namespace ag_u2 {
// Engine script menu deleting destructor.

namespace AgW2jEngTwinsB
{

struct Allocator
{
    virtual void Slot0() = 0;
    virtual void* Alloc(size_t) = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void*) = 0;
};

static Allocator* g_pMemAlloc;
extern "C" Allocator* CreateAllocator_140462930();

static FORCEINLINE Allocator* GetAllocator()
{
    if (!g_pMemAlloc)
        g_pMemAlloc = CreateAllocator_140462930();
    return g_pMemAlloc;
}

struct MenuBuf
{
    void* owner;
    void* memory;
    s64 capacity;
    s64 growth;
};

struct EngMenu
{
    void* vtbl;
    u64 pad08;
    MenuBuf buf;
};

extern "C" void* g_VtblMenuA_14132BBE8;
extern "C" void* g_VtblMenuB_14132B0D8;
extern "C" void ClearMenu_14026A100(MenuBuf*);
extern "C" void DeleteMem_14117FCF0(void*, size_t);

} // namespace AgW2jEngTwinsB

using namespace AgW2jEngTwinsB;

// @decomp va=0x14025c140 symbol=ScriptMenu_Destroy_14025C140 status=cleaned name=ScriptMenu_Destroy_14025C140 subsys=engine_core
extern "C" DECOMP_NOINLINE EngMenu* ScriptMenu_Destroy_14025C140(EngMenu* __restrict self, s32 flags)
{
    self->vtbl = &g_VtblMenuA_14132BBE8;
    auto& buf = self->buf;
    ClearMenu_14026A100(&buf);
    ClearMenu_14026A100(&buf);
    if (buf.growth >= 0)
    {
        if (buf.memory)
        {
            GetAllocator()->Free(buf.memory);
            buf.memory = nullptr;
        }
        buf.capacity = 0;
    }
    self->vtbl = &g_VtblMenuB_14132B0D8;
    if (flags & 1)
        DeleteMem_14117FCF0(self, 0x40);
    return self;
}
} // namespace ag_u2
