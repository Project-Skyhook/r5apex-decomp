// @decomp-flags /d2SSAOptimizer- /fp:precise
// Consolidated Source Engine decompilation unit.
#include "tier0/platform.h"
#include <intrin.h>

// --- Merged from c99d_script_event.cpp ---
namespace src_m0 {
namespace
{
struct Entity { void* table; int handle; };
struct Parameter
{
    int type;
    byte pad[12];
    int handle;
    int flags;
};
union Value { struct { unsigned type; unsigned padding; u64 data; }; __m128 packed; };
struct Event
{
    int kind;
    float time;
    const char* target;
    const char* input;
    int activator;
    int caller;
    int output;
    int targetHandle;
    struct { unsigned type; unsigned padding; u64 data; } script;
    Parameter argument;
    Parameter extra;
    Event* next;
    Event* prev;
};
static_assert(sizeof(Event) == 120, "Event size");
struct Pool
{
    int size, capacity, growth, count, peak;
    u16 alignment, blocks;
    void* reserved;
    Event* first;
};
struct Globals { byte pad[16]; float time; };
extern "C" Pool g_Pool_1423A32F0;
extern "C" Globals* g_Globals_14D4EC368;
extern "C" Event g_Head_1423A55F0;
extern "C" void GrowPool_1404795B0(Pool*);

struct VM { byte pad[0x60]; byte* shared; };
struct Script { void* methods; VM* vm; };
struct Entry { byte pad[0x10]; unsigned refs; };
extern "C" Script* g_script_14D4EA680;
extern "C" Entry* Lookup_140B34650(void*, Value*, void**, void**, bool);

static FORCEINLINE Event* Allocate()
{
    Event* event;
    auto& pool = g_Pool_1423A32F0;
    if (sizeof(Event) > size_t(pool.size))
        goto failed;
    if (!pool.first)
    {
        if (!pool.growth && pool.blocks > 0)
            goto failed;
        GrowPool_1404795B0(&pool);
        if (!pool.first)
            goto failed;
    }
    ++pool.count;
    pool.peak = pool.peak <= pool.count ? pool.count : pool.peak;
    event = pool.first;
    pool.first = *reinterpret_cast<Event**>(event);
    event->activator = -1;
    event->caller = -1;
    event->targetHandle = -1;
    event->argument.type = 0;
    event->argument.handle = -1;
    event->argument.flags = 0;
    event->extra.type = 0;
    event->extra.handle = -1;
    event->extra.flags = 0;
    event->script.type = 0x1000001;
    return event;
failed:
    return nullptr;
}

static FORCEINLINE void Insert_140D0E240(void*, Event* event)
{
    Event* prev = &g_Head_1423A55F0;
    Event* current = prev->next;
    while (current)
    {
        if (current->time > event->time)
            break;
        prev = current;
        current = current->next;
    }
    event->next = prev->next;
    event->prev = prev;
    prev->next = event;
    if (event->next)
        event->next->prev = event;
}
}

// @decomp va=0x140d0e060 symbol=AddScriptEvent_140D0E060 status=matched name=sub_140d0e060 subsys=server_and_world
extern "C" DECOMP_NOINLINE void AddScriptEvent_140D0E060(void* self, Entity* target, Value value,
    const Parameter& argument, float delay, Entity* activator, Entity* caller, int output)
{
    Event* event = Allocate();
    Globals* globals = g_Globals_14D4EC368;
    event->kind = 1;
    event->time = delay + globals->time;
    event->target = nullptr;
    event->input = nullptr;
    event->activator = activator ? activator->handle : -1;
    event->caller = caller ? caller->handle : -1;
    event->output = output;
    event->targetHandle = target ? target->handle : -1;
    if (value.type & 0x08000000u)
    {
        void* slot;
        ++Lookup_140B34650(g_script_14D4EA680->vm->shared + 0x4050, &value, &slot, &self, true)->refs;
    }
    *reinterpret_cast<__unaligned Value*>(&event->script) = value;
    event->argument = argument;
    Insert_140D0E240(self, event);
}
} // namespace src_m0

// --- Merged from sr1_physbox_draw_debug_overlays.cpp ---
namespace src_m1 {
// CPhysBox::DrawDebugTextOverlays implementation.

extern "C" void sub_14047CBE0(char* buf, int maxLen, const char* fmt, ...);
extern "C" void sub_140CE53E0(void* ent, int line, const char* text, float duration, int r, int g, int b, int a);
extern "C" int sub_140CE5C70(void* ent);

struct IPhysicsObjectVtbl
{
    u8 _pad[208];
    float (*GetMass)(void* self);
};

struct CMassEntry
{
    float threshold;
    u32 pad;
    const char* name;
};

extern "C" u8 g_Global_1427DC120[];
extern "C" u8 g_Global_1427DC288[];

struct CPhysBox_Debug
{
    u8 _pad0[0x3B8];
    void* m_pPhysicsObject;      // 0x3B8
    u8 _pad3C0[0xC8];
    int m_iMaxHealth;            // 0x488
    int m_iHealth;               // 0x48C
    u8 _pad490[0x150];
    u32 m_debugOverlays;         // 0x5E0
    u8 _pad5E4[0x614];
    const char* m_iszBasePropData; // 0xBF8
};

static FORCEINLINE int Base_DrawDebugTextOverlays(CPhysBox_Debug* self)
{
    int line = sub_140CE5C70(self);
    if (self->m_debugOverlays & 1)
    {
        if (self->m_iMaxHealth)
        {
            char buffer[512];
            sub_14047CBE0(buffer, 512, "Health: %i", self->m_iHealth);
            sub_140CE53E0(self, line++, buffer, 0.0f, 255, 255, 255, 255);
        }
        if (self->m_iszBasePropData)
        {
            char buffer[512];
            sub_14047CBE0(buffer, 512, "Base PropData: %s", self->m_iszBasePropData);
            sub_140CE53E0(self, line++, buffer, 0.0f, 255, 255, 255, 255);
        }
    }
    return line;
}

static FORCEINLINE const char* GetMassCategoryName(float mass)
{
    CMassEntry* table = reinterpret_cast<CMassEntry*>(g_Global_1427DC120);
    for (u32 i = 0; i < 0x16; ++i)
    {
        if (table[i].threshold > mass)
            return table[i].name;
    }
    return *reinterpret_cast<const char**>(g_Global_1427DC288);
}

// @decomp va=0x140d8b790 symbol=CPhysBox_DrawDebugTextOverlays status=cleaned name=CPhysBox::vfunc_35 subsys=server_and_world
extern "C" DECOMP_NOINLINE int CPhysBox_DrawDebugTextOverlays(CPhysBox_Debug* self)
{
    int line = Base_DrawDebugTextOverlays(self);
    if (self->m_debugOverlays & 1)
    {
        void* physObj = self->m_pPhysicsObject;
        if (physObj)
        {
            char buffer[512];
            const char* massName = GetMassCategoryName((*reinterpret_cast<IPhysicsObjectVtbl**>(physObj))->GetMass(physObj));
            sub_14047CBE0(
                buffer,
                512,
                "Mass: %.2f kg / %.2f lb (%s)",
                (*reinterpret_cast<IPhysicsObjectVtbl**>(physObj))->GetMass(physObj),
                (*reinterpret_cast<IPhysicsObjectVtbl**>(physObj))->GetMass(physObj) * 2.2f,
                massName);
            sub_140CE53E0(self, line++, buffer, 0.0f, 255, 255, 255, 255);
        }
    }
    return line;
}
} // namespace src_m1
