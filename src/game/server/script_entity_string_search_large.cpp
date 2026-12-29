// Server script entity searches by model and target name.
// @decomp-flags /fp:precise
#include "vscript/script_instance.h"
#include <intrin.h>

using namespace ScriptBinding;

namespace ScriptFindEntities
{
static DECOMP_NOINLINE int Compare_140466D30(const char* left, const char* right)
{
    auto* a = reinterpret_cast<const byte*>(left);
    auto* b = reinterpret_cast<const byte*>(right);
    for (;;)
    {
        int x = *a++;
        int y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }

        x = *a++;
        y = *b++;
        if (x == y)
        {
            if (!x) return 0;
        }
        else
        {
            if (!y) return x - y;
            if (x >= 'A' && x <= 'Z') x += 32;
            if (y >= 'A' && y <= 'Z') y += 32;
            if (x != y) return x - y;
        }
    }
}

struct Entry
{
    u8* entity;
    u8 pad[16];
    Entry* next;
    const char* name;
    const char* className;
};

extern "C" Entry g_entities_14241F1A8[65536];
extern "C" Entry* g_first_14271F1A8;
extern "C" SQTypeTag g_entityTag_1423A29D0;
extern "C" void PushEntity_140B38440(VM*, u8*);

static FORCEINLINE Entry* Next(u8* previous)
{
    if (previous)
    {
        int handle = *reinterpret_cast<int*>(previous + 8);
        return g_entities_14241F1A8[handle == -1 ? 0xffff : handle & 0xffff].next;
    }
    return g_first_14271F1A8;
}

template<size_t Offset>
static FORCEINLINE u8* Find(u8* previous, const char* name)
{
    for (Entry* entry = Next(previous); entry; entry = entry->next)
    {
        u8* entity = entry->entity;
        if (!entity)
            continue;
        if (Offset == 0x68 && *reinterpret_cast<short*>(entity + 0x58) == -1)
            continue;
        auto* text = *reinterpret_cast<const char**>(entity + Offset);
        if (text && !Compare_140466D30(text, name))
        {
            return entity;
        }
    }
    return nullptr;
}
}
using namespace ScriptFindEntities;

// @decomp va=0x140e648e0 symbol=SQ_Entities_FindByModel_140E648E0 status=cleaned name=SQ_Entities_FindByModel subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_Entities_FindByModel_140E648E0(VM* vm)
{
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject + 0x40;
    auto* previous = static_cast<u8*>(CastType(vm, &arg, &g_entityTag_1423A29D0));
    auto* found = Find<0x68>(previous, name);
    PushEntity_140B38440(vm, found);
    return Finish(vm, 1);
}

// @decomp va=0x140e649e0 symbol=SQ_Entities_FindByTarget_140E649E0 status=cleaned name=SQ_Entities_FindByTarget subsys=server_and_world
extern "C" DECOMP_NOINLINE int SQ_Entities_FindByTarget_140E649E0(VM* vm)
{
    Value arg = vm->args[1];
    const char* name = vm->args[2].stringObject + 0x40;
    auto* previous = static_cast<u8*>(CastType(vm, &arg, &g_entityTag_1423A29D0));
    auto* found = Find<0xd0>(previous, name);
    PushEntity_140B38440(vm, found);
    return Finish(vm, 1);
}
