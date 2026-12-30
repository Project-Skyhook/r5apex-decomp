#include "game/server/entity_output_variant.h"
#include "game/server/entity_slot_handle.h"

namespace
{
struct Squad
{
    byte pad[0x10];
    ServerHandles::SlotHandle members[16];
    s64 count;
    byte gap[0xc4 - 0x58];
    ServerHandles::SlotHandle target;
};
struct Entry { byte pad[16]; byte* memory; };
struct List { byte pad[0x18]; void* table; Entry* entries; };
extern "C" byte Lookup_140F35900(void*, byte**);
extern "C" void Fire_140D0D140(void*, EntityOutput::Variant, byte*, byte*, float);
template<class T>
static FORCEINLINE T& Field(byte* self, int offset)
{
    return *reinterpret_cast<T*>(self + offset);
}
using GetTarget = byte* (*)(byte*);
}

// @decomp va=0x140ca46b0 size=518 symbol=ClearSquadTarget_140CA46B0 status=cleaned subsys=server_and_world
extern "C" DECOMP_NOINLINE void ClearSquadTarget_140CA46B0(Squad* squad, byte* source)
{
    for (int i = 0; i < squad->count; ++i)
    {
        byte* npc = squad->members[i].Resolve<false>();
        if (Field<u32>(npc, 0x5bfc) & 0x200000)
            continue;
        byte* target = Field<GetTarget*>(npc, 0)[0x3f8 / 8](npc);
        if (target != squad->target.Resolve<false>() && target)
            continue;
        List* list = Field<List*>(npc, 0x5cd0);
        byte* key = Field<GetTarget*>(npc, 0)[0x3f8 / 8](npc);
        if (key == reinterpret_cast<byte*>(1))
            key = nullptr;
        byte index = Lookup_140F35900(&list->table, &key);
        if (index != 0xff)
        {
            if (auto* memory = list->entries[index].memory)
                memory[0x51] = 1;
        }
        if (npc != source)
            Field<u32>(npc, 0x5a38) |= 0x40000000;
        int state = Field<int>(npc, 0x5a6c);
        if (state == 1)
        {
            int& next = Field<int>(npc, 0x5a84);
            if (npc[0xdc0] && next == 6)
                continue;
            if (next != 2 && next != 7)
                next = 2;
        }
        else if (state == 6)
        {
            EntityOutput::Variant value;
            Fire_140D0D140(npc + 0x61c0, value, source, npc, 0.f);
        }
    }
    squad->target.index = ~0u;
}
